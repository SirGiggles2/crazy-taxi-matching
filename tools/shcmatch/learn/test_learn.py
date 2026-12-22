#!/usr/bin/env python3
"""Run: python3 tools/shcmatch/learn/test_learn.py   (WSL, repo root)"""
import json, unittest
import baseline, core, rules, runner, survey

HEAD = 'int g(int);\nint h(void);\nextern int k();\nint v(int, ...);\n'


def tries(rule, body, near=(), orig=()):
    return dict(rules.RULES[rule]['fn'](rules.Ctx(HEAD + body, 'f', near, orig)))


class Rules(unittest.TestCase):
    def test_returned_temp_drops_the_temp(self):
        r = tries('returned-temp', 'int f(int a4)\n{\n    register int t0;\n\n    t0 = (g(a4));\n    *(int *)a4 = 0x1;\n    return t0;\n}\n')
        self.assertIn('\n    g(a4);\n', r['no-temp-no-return'])
        self.assertNotIn('t0', r['no-temp-no-return'])
        self.assertNotIn('return-the-call', r)

    def test_returned_temp_keeps_a_temp_that_is_read(self):
        r = tries('returned-temp', 'int f(int a4)\n{\n    register int t0;\n\n    t0 = g(a4);\n    if (t0 == 0) {\n        h();\n    }\n    return t0;\n}\n')
        self.assertIn('t0 = g(a4);', r['no-return'])
        self.assertNotIn('return', r['no-return'])

    def test_return_the_call_in_both_arms(self):
        r = tries('returned-temp', 'int f(int a4)\n{\n    register int t0;\n\n    if (a4) {\n        t0 = g(a4);\n    } else {\n        t0 = h();\n    }\n    return t0;\n}\n')
        self.assertIn('return g(a4);', r['return-the-call'])
        self.assertIn('return h();', r['return-the-call'])
        self.assertNotIn('t0', r['return-the-call'])

    def test_stub_uses_the_prototype_and_skips_varargs_and_defined(self):
        b = 'int f(int a4)\n{\n    return g(a4) + k(1) + v(1) + h();\n}\n'
        t = tries('same-file-callee', b, ['g', 'k', 'v'])['stub-after']
        self.assertIn('int g(int a0)\n{', t)
        self.assertIn('int k()\n{', t)
        self.assertNotIn('int v(int a0', t)
        self.assertEqual(tries('same-file-callee', b + 'int g(int a4)\n{\n    return 0;\n}\n', ['g']), {})
        self.assertEqual(tries('same-file-callee', b, []), {})

    def test_assign_in_test(self):
        r = tries('assign-in-test', 'int f(int a4)\n{\n    register int t0;\n\n    t0 = g(a4);\n    if (t0 == 0) {\n        h();\n    }\n    return 0;\n}\n')
        self.assertIn('if ((t0 = g(a4)) == 0) {', r['assign'])
        self.assertIn('if ((g(a4)) == 0) {', r['call'])
        self.assertNotIn('t0', r['call'])

    def test_load_in_test(self):
        f = 'int f(int a4)\n{\n    register int t0;\n\n    t0 = %s;\n    ;\n    if (t0 != 5) {\n        h();\n    }\n    return 0;\n}\n'
        r = tries('load-in-test', f % '*(int *)0xC2708C8')
        self.assertIn('if ((*(int *)0xC2708C8) != 5) {', r['value'])
        self.assertNotIn('t0', r['value'])
        self.assertEqual(tries('load-in-test', f % 'g(*(int *)a4)'), {})

    def test_sets_result(self):
        self.assertTrue(rules.sets_result([0x4F26, 0x000B, 0x60E3]))              # rts, mov r14,r0 in the slot
        self.assertTrue(rules.sets_result([0xE001, 0x4F26, 0x000B, 0x6EF6]))      # mov #1,r0 before the restores
        self.assertFalse(rules.sets_result([0x430B, 0x0009, 0x4F26, 0x000B, 0x6EF6]))
        body = 'int f(int a4)\n{\n    register int t0;\n\n    t0 = g(a4);\n    return t0;\n}\n'
        got = lambda o: {v for v, _ in rules.returned_temp(rules.Ctx(body, 'f', (), o))}
        self.assertIn('no-temp-no-return', got([0x000B, 0x0009]))
        self.assertEqual(got([0x000B, 0x60E3]), {'return-the-call'})

    def test_near_calls_reads_bsr(self):
        self.assertEqual(rules.near_calls([0xB002, 0x0009], 0x100, 4, {0x108: 'x'}), ['x'])

    def test_no_credit_for_the_teacher(self):
        self.assertFalse(rules.credit('returned-temp', 'pedStand'))
        self.assertTrue(rules.credit('returned-temp', 'somethingElse'))


F = 'int f(int a4)\n{\n    register int t0;\n    register int t1;\n\n%s}\n'


class Step2Rules(unittest.TestCase):
    def test_inline_temp(self):
        r = tries('inline-temp', F % '    t0 = *(int *)0xC001000;\n    return ((int (*)(int))(t0))(a4);\n')
        self.assertIn('return ((int (*)(int))((*(int *)0xC001000)))(a4);', r['all'])
        self.assertNotIn('t0', r['all'])
        # read twice, read later, two calls whose order could change, a loop test: all stay
        for b in ('    t0 = g(a4);\n    g(t0 + t0);\n', '    t0 = g(a4);\n    h();\n    g(t0);\n',
                  '    t0 = *(int *)a4;\n    k(h(), t0);\n', '    t0 = h();\n    while (t0) {\n        k();\n    }\n',
                  '    t0 = h();\n    if (a4 && t0) {\n        k();\n    }\n'):
            self.assertEqual(tries('inline-temp', F % b), {}, b)

    def test_calls_are_counted_without_casts(self):
        for n, e in ((1, 'g(a4)'), (1, 'return ((int (*)(int, int))(t0))(a4, 0x1)'), (0, '*(int *)(a4 + 4)'), (2, 'k(h(), (unsigned char)(a4))'), (0, 'if (a4)')):
            self.assertEqual(rules._calls(e), n, e)

    def test_inline_temp_keeps_the_sign(self):
        r = tries('inline-temp', F % '    t0 = *(unsigned int *)a4;\n    if (t0 < 5) {\n        h();\n    }\n')
        self.assertIn('if (((int)(*(unsigned int *)a4)) < 5) {', r['all'])

    def test_merge_assign(self):
        r = tries('merge-assign', F % '    t0 = a4;\n    t0 = t0 + 5;\n    g(t0);\n')
        self.assertIn('    t0 = (a4) + 5;\n    g(t0);', r['all'])
        self.assertEqual(tries('merge-assign', F % '    t0 = a4;\n    t0 = t0 + t0;\n    g(t0);\n'), {})

    def test_tail_void(self):
        self.assertIn('\n    g(a4);\n}', tries('tail-void', F % '    return g(a4);\n')['drop'])
        self.assertEqual(tries('tail-void', F % '    return g(a4) + 1;\n'), {})
        self.assertEqual(tries('tail-void', F % '    return g(a4);\n', orig=[0x000B, 0x60E3]), {})      # Sega returns a value

    def test_rmw_global(self):
        b = '    t0 = *(int *)0xC001000;\n    *(unsigned int *)0xC001000 = (t0 | 0x1);\n'
        self.assertIn('\n    *(unsigned int *)0xC001000 |= 0x1;\n', tries('rmw-global', F % b)['compound'])
        self.assertIn('return *(unsigned int *)0xC001000 |= 0x1;', tries('rmw-global', F % (b + '    return (t0 | 0x1);\n'))['compound'])
        self.assertEqual(tries('rmw-global', F % (b + '    g(t0);\n')), {})                       # the old value is still needed
        self.assertEqual(tries('rmw-global', F % b.replace('0xC001000 =', '0xC001004 =')), {})     # another address
        p = '    t0 = *(int *)0xC001000;\n    *(unsigned int *)0xC001000 = (t0 + 0x1);\n    *(unsigned char *)((((t0 + 0x1) - 0x1) + 0x0)) = a4;\n'
        self.assertIn('\n    *(*(unsigned char **)0xC001000)++ = a4;\n', tries('rmw-global', F % p)['postinc'])

    def test_split_globals(self):
        t = 'struct oC_float { char p[12]; float v; };\n' + F % '    (((struct oC_float *)0xC001000)->v) = 1.0f;\n    *(int *)0xC001000 = 0;\n'
        r = tries('split-globals', t)['extern']
        self.assertIn('extern float X_0c00100c;\n', r)
        self.assertIn('    X_0c00100c = 1.0f;\n    X_0c001000 = 0;\n', r)

    def test_base_shift_uses_segas_offset(self):
        b = F % '    *(int *)0xC001020 = a4;\n'
        r = tries('base-shift', b, orig=[0xD301, 0x000B, 0x1348])                                     # mov.l r4,@(32,r3)
        self.assertIn('((struct { char p[32]; int v; } *)0xc001000)->v = a4;', r['32'])
        self.assertEqual(tries('base-shift', b, orig=[0xD301, 0x000B, 0x2342]), {})

    def test_drop_register(self):
        self.assertNotIn('register', tries('drop-register', F % '    t0 = g(a4);\n    g(t0);\n')['all'].split('v(int, ...)')[1])

    def test_split_or(self):
        f = 'int f(int a4)\n{\n    if ((a4 == 0) || (a4 > (g(3)))) {\n        return 1;\n    }\n    return 0;\n}\n'
        r = tries('split-or', f)['all']
        self.assertIn('    if ((a4 == 0)) {\n        return 1;\n    }\n    if ((a4 > (g(3)))) {\n        return 1;\n    }\n    return 0;', r)
        self.assertEqual(tries('split-or', f.replace('||', '&&')), {})
        self.assertEqual(tries('split-or', f.replace('(a4 == 0) ||', '(a4 == 0) && a4 ||')), {})
        self.assertEqual(tries('split-or', f.replace('    return 0;', '    else {\n        h();\n    }\n    return 0;')), {})

    def test_else_return(self):
        f = 'int f(int a4)\n{\n    if (a4) {\n        return 1;\n    }%s\n}\n'
        r = tries('else-return', f % '\n    return 2;')
        self.assertIn('    } else {\n    return 2;\n    }\n}', r['add all'])
        r = tries('else-return', f % ' else {\n        h();\n        return 2;\n    }')
        self.assertIn('    }\n        h();\n        return 2;\n}', r['drop all'])
        self.assertEqual(tries('else-return', (f % ' else {\n        h();\n    }').replace('return 1', 'h()')), {})

    def test_swap_returns(self):
        r = tries('swap-returns', 'int f(int a4)\n{\n    if (a4 & 1) {\n        h();\n        return 1;\n    }\n    return 2;\n}\n')
        self.assertIn('    if (!(a4 & 1)) {\n    return 2;\n    }\n        h();\n        return 1;\n}', r['all'])
        self.assertEqual(tries('swap-returns', 'int f(int a4)\n{\n    if (a4) {\n        h();\n    }\n    return 2;\n}\n'), {})

    def test_split_sum(self):
        f = 'float f(float x, float y)\n{\n    x = ((x - (y * 2.0f)) + %s);\n    return x;\n}\n'
        self.assertIn('    x = (x - (y * 2.0f));\n    x = (x + (y * 3.0f));', tries('split-sum', f % '(y * 3.0f)')['all'])
        self.assertEqual(tries('split-sum', f % '(x * 3.0f)'), {})
        self.assertEqual(tries('split-sum', f % 'g(1)'), {})

    def test_an_indirect_call_is_not_dropped(self):
        r = tries('returned-temp', F % '    t0 = ((int (*)(int))(*(int *)a4))(a4);\n    return t0;\n')
        self.assertIn('(int (*)(int))(*(int *)a4))(a4);', r['no-temp-no-return'])


class Flow(unittest.TestCase):
    # mov.l @(pc),r3 / bra over the pool / nop / 4 pool words / mov #1,r0 / rts / nop
    W = [0xD301, 0xA005, 0x0009, 0x0009, 0x1234, 0x0C12, 0x5678, 0x0C12, 0xE001, 0x000B, 0x0009]

    def test_code_after_a_pool_is_read_and_the_pool_is_not(self):
        self.assertEqual(core.flow(self.W), [0xD301, 0xA005, 0x0009, 0xE001, 0x000B, 0x0009])

    def test_both_arms_and_the_delay_slot(self):
        w = [0x8901, 0xE001, 0xE002, 0x000B, 0xE003, 0xFFFF]                # bt +1 over an instruction, rts with its slot, then data
        self.assertEqual(core.flow(w), w[:5])

    def test_a_jump_table_cannot_be_followed(self):
        self.assertIsNone(core.flow([0x0323, 0x0009, 0x0004, 0x0008]))      # braf r3

    def test_every_proven_function_judges_as_zero(self):
        """Files the build proves with MATCH are the ground truth. fcmp.py gives 35 of these 150 functions a score above 0."""
        done, table, lk = survey.done_ranges(), core.ct2_functions(), core.locked()['functions']['ct2']
        fs, res = baseline.all_units()
        n, bad = 0, []
        for u, r in res.items():
            for fn, s in r['score'].items():
                a, size = table[fn]
                if fs[u].startswith('/* @unit') and size and fn not in lk and any(x <= a < y for x, y in done):
                    n += 1
                    bad += [(fn, s)] * (s != 0)
        self.assertGreater(n, 100)
        self.assertEqual(bad, [])

    def test_lost_calls_and_stores(self):
        self.assertEqual(core.effects([0x430B, 0x0009, 0xB002, 0x0009, 0x2342, 0x2FE6, 0x1F43, 0x1343]), (2, 2))   # stack writes do not count
        self.assertTrue(core.lost([0x430B, 0x2342], [0x2342], [0x430B, 0x2342]))
        self.assertFalse(core.lost([0x430B, 0x430B], [0x430B], [0x430B]))   # Sega has only one too


class Lock(unittest.TestCase):
    def test_every_kind_is_refused(self):
        lk = json.load(open(core.LOCK))['functions']
        for game in ('ct2', 'ct1'):
            for why in ('file ', 'near-copy ') if game == 'ct2' else ('twin ', 'near-copy '):
                fn = next(n for n, r in lk[game].items() if r['why'].startswith(why))
                with self.assertRaises(core.Locked):
                    core.guard(fn, game)

    def test_sets_and_allow(self):
        lk = json.load(open(core.LOCK))['functions']['ct2']
        ex = next(n for n, r in lk.items() if r['set'] == 'exam')
        with self.assertRaises(core.Locked):
            core.guard(ex, allow=('solved_test', 'open_test'))

    def test_runner_never_sees_a_locked_function(self):
        lk = set(json.load(open(core.LOCK))['functions']['ct2'])
        self.assertFalse(lk & {s['fn'] for s in runner.states()})
        self.assertFalse(lk & {x[1] for x in survey.open_functions()[1]})


class Key(unittest.TestCase):
    def test_surroundings_and_options_change_the_key(self):
        a = 'int f(void)\n{\n    return 1;\n}\n'
        self.assertNotEqual(core.key(a), core.key('int e(void)\n{\n    return 1;\n}\n' + a))
        self.assertNotEqual(core.key(a), core.key('/* @unit 0C000000-0C000000 -extra=a=400 */\n' + a))
        self.assertEqual(core.key(a), core.key(a))
        with self.assertRaises(ValueError):
            core.key('#include "x.h"\n' + a)

class Files(unittest.TestCase):
    def test_only_solved_units_may_be_skipped_for_an_include(self):
        inc = '#include "sofdec/x.c"\n'
        unit = '/* @unit 0C161368-0C161674 +r13 */\n'
        self.assertFalse(baseline.scorable(unit + inc))
        self.assertTrue(baseline.scorable(inc))                               # open code: the key refuses it loudly
        self.assertTrue(baseline.scorable(unit + 'int f(void)\n{\n    return 1;\n}\n'))


if __name__ == '__main__':
    unittest.main()
