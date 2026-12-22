#!/usr/bin/env python3
"""Run: python3 tools/shcmatch/learn/test_learn.py   (WSL, repo root)"""
import json, unittest
import core, rules, runner, survey

HEAD = 'int g(int);\nint h(void);\nextern int k();\nint v(int, ...);\n'


def tries(rule, body, near=()):
    return dict(rules.RULES[rule]['fn'](rules.Ctx(HEAD + body, 'f', near)))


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


if __name__ == '__main__':
    unittest.main()
