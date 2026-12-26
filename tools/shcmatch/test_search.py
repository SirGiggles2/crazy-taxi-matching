#!/usr/bin/env python3
"""Tests for wordsearch.py, nudge.py, floatpos.py, climb.py and symunion.py that need no compiler and no disc: python3 tools/shcmatch/test_search.py"""
import os, subprocess, sys, tempfile, time, unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import climb, floatpos, symunion, wordsearch


class Search(unittest.TestCase):
    def test_a_hanging_child_is_stopped(self):
        with tempfile.TemporaryDirectory() as d:
            began = time.time()
            self.assertIsNone(wordsearch.run(['sh', '-c', 'sleep 60 & echo $! > pid; wait'], 1, cwd=d))
            self.assertLess(time.time() - began, 10)
            pid = open(d + '/pid').read().strip()
        for _ in range(20):
            state = subprocess.run(['ps', '-o', 'stat=', '-p', pid], capture_output=True, text=True).stdout.strip()
            if not state or state[0] == 'Z': return
            time.sleep(.1)
        self.fail('the child still runs')

    def test_output_comes_back(self):
        self.assertEqual(wordsearch.run(['sh', '-c', 'echo a; echo b >&2']), ('a\n', 'b\n'))

    def test_climb_rewrites_only_the_named_function(self):
        text = 'extern int D_0c000000;\nvoid a(void)\n{\n    if (x && y) z = 1;\n}\n\nvoid f(int n)\n{\n    int i;\n\n    if (n && D_0c000000) i = 2;\n}\n'
        got = {why: new for new, why in climb.moves(text, 'f')}
        self.assertIn('nest &&', got); self.assertIn('volatile D_0c000000', got)
        self.assertIn('if (n) { if (D_0c000000) i = 2; }', got['nest &&'])
        self.assertTrue(all('if (x && y) z = 1;' in new for new in got.values()))

    def test_climbmoves(self):
        text = ('void Color(int color);\nvoid Put(float x, char *p);\n\nvoid f(int n)\n{\n    unsigned int c;\n    int i;\n\n    c = n;\n'
                '    for (i = 0; i < n; i++) {\n        Put(1.5f * i, 0);\n        Put(1.5f, 0);\n    }\n    Color(c);\n}\n')
        got = {why: new for new, why in climb.moves(text, 'f')}
        self.assertIn('k0 = 1.5f;\n    for', got['name 1.5f'] + ''.join(new for new, why in climb.moves(text, 'f') if why == 'name 1.5f'))
        self.assertIn('Put(char *p, float x);', got['swap args of Put']); self.assertIn('Put(0, 1.5f);', got['swap args of Put'])
        self.assertIn('void Color(unsigned int color);', got['param of Color to unsigned int'])
        text = 'extern int D_0c000001, D_0c000002;\n\nvoid f(void)\n{\n    D_0c000001++;\n    g(&D_0c000001, D_0c000002);\n}\n'
        got = {why: new for new, why in climb.moves(text, 'f')}
        self.assertIn('extern int D_0c000002;\nextern int D_0c000001[];', got['array D_0c000001'])
        self.assertIn('D_0c000001[0]++;\n    g(D_0c000001, D_0c000002);', got['array D_0c000001'])
        text = 'extern CAR car;\n\nvoid f(void)\n{\n    car.go = 0;\n    g(&car.pos, &car);\n}\n'
        got = {why: new for new, why in climb.moves(text, 'f')}
        self.assertIn('extern CAR car[];', got['array car']); self.assertIn('car[0].go = 0;\n    g(&car[0].pos, car);', got['array car'])

    def test_climb_strict_leaves_out_pool_distances(self):
        self.assertEqual(climb.strict_words([0xD201, 0xC7AB, 0x8B02, 0x6243], [0xD209, 0xC7A9, 0x8B05, 0x6243]), 0)
        self.assertEqual(climb.strict_words([0xD201, 0x6243], [0xD301, 0x6143]), 2)

    def test_symunion_keeps_both_sides(self):
        both = ['0C01 a\n', '<<<<<<< HEAD\n', '0C02 b\n', '=======\n', '0C02 b\n', '0C02 c\n', '>>>>>>> x\n']
        self.assertEqual(symunion.union(both), ['0C01 a\n', '0C02 b\n', '0C02 c\n'])
        self.assertEqual(symunion.union(['# x\n', 'D 0c09 0 d9\n', 'D 0c02 0 d2\n']), ['# x\n', 'D 0c02 0 d2\n', 'D 0c09 0 d9\n'])
        self.assertEqual(symunion.union(['F 0c02 4 b\n', 'F 0c01 4 a']), ['F 0c01 4 a\n', 'F 0c02 4 b\n'])
        diff3 = ['<<<<<<< a\n', 'F 0c01 4 a\n', '||||||| base\n', 'F 0c01 8 a\n', '=======\n', 'F 0c02 4 b\n', '>>>>>>> b\n']
        self.assertEqual(symunion.union(diff3), ['F 0c01 4 a\n', 'F 0c02 4 b\n'])
        with self.assertRaises(ValueError): symunion.union(['F 0c01 4 a\n', 'F 0c01 8 a\n'])

    def test_float_order_moves_prototype_and_call(self):
        text = 'extern void f(int a, VEC *p, float d);\nvoid g(void) { f(1, &q[h(2, 3)], x); }\n'
        self.assertEqual(floatpos.callees(text)['f'], [False, False, True])
        self.assertIn('f(int a, float d, VEC *p);', floatpos.reorder(text, 'f', (0, 2, 1)))
        self.assertIn('f(1, x, &q[h(2, 3)]);', floatpos.reorder(text, 'f', (0, 2, 1)))

    def nudge(self, body):
        with tempfile.TemporaryDirectory() as d:
            open(d + '/a.c', 'w').write('/* @unit 0C000000-0C000010 +r01 */\ntypedef struct { float x; } VEC;\n' + body)
            r = subprocess.run([sys.executable, '-W', 'ignore', HERE + '/nudge.py', d + '/a.c', 'f', '-o', d + '/t.c'], capture_output=True, text=True,
                               cwd=os.path.dirname(os.path.dirname(HERE)))
            self.assertEqual(r.returncode, 0, r.stderr)
            return open(d + '/t.c').read()

    def test_an_assignment_is_not_a_declaration(self):
        out = self.nudge('int f(VEC *a, int n)\n{\n    VEC *p;\n    int i;\n\n    p = &a[n - 1];\n    i = 4;\n    for (; i != 0; i--) {\n        g(p, a);\n        g(a, p);\n    }\n    return i;\n}\n')
        self.assertNotIn('register }}p =', out)
        self.assertLess(out.index('a_1;'), out.index('p = &'))        # declarations stay above the first statement
        self.assertIn('{{|||register }}int i;', out)

    def test_a_call_in_a_condition_is_not_the_definition(self):
        out = self.nudge('void h(void)\n{\n    if (k && f(1, 2)) {\n        g();\n    }\n}\nint f(int a, int b)\n{\n    int i;\n\n    i = a + b;\n    g(i, a, b);\n    return i;\n}\n')
        self.assertIn('{{|||register }}int i;', out)


class Reading(unittest.TestCase):
    def test_an_empty_alternative_is_not_read_as_a_separator(self):
        self.assertEqual(wordsearch.parse('{{;|||x;}}')[2], {'#0': [[';', 'x;']]})
        for bad in ('{{||||x}}', '{{A:a||||b}}'):
            with self.assertRaises(SystemExit): wordsearch.parse(bad)

    def test_a_note_after_the_options_is_left_out(self):
        head = '/* Partial, not a build unit yet: 0C010000-0C010040, options -extra=a=400 +r01%s\nint a;\n'
        for end in (' */', '. */', ', two functions open. */', '. All but -one agree. */'):
            self.assertEqual(wordsearch.codediff.with_options(head % end).split('\n')[0].split(), '/* @unit 0C010000-0C010040 -extra=a=400 +r01 */'.split())
        with self.assertRaises(SystemExit): wordsearch.codediff.with_options('/* Partial: 0C010000-0C010040 */\nint a;\n')


class Externs(unittest.TestCase):
    def test_every_version_is_whole(self):
        """Externs behind && are found, &x is left alone, and no version loses a brace."""
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import externs, wordsearch
        text = 'extern int A;\nextern int B;\nextern int C;\nextern int D[];\nvoid f(int *p)\n{\n    if (A == 0 && B == 0) { g(&C); C = *D; }\n}\nint h(void) { return A; }\n'
        out, used, count = externs.template(text, 'f')
        self.assertEqual(used, ['A', 'B', 'D'])
        parts, names, alts = wordsearch.parse(out)
        versions = [wordsearch.fill(parts, names, alts, {k: i for k in alts}) for i in range(count)]
        self.assertTrue(all(v.count('{') == v.count('}') for v in versions))
        self.assertTrue(any('A__a[0] == 0 && B__a[0] == 0' in v and 'return A;' in v for v in versions))



class Reword(unittest.TestCase):
    TEXT = 'static int g(int);\nstatic int g(int a)\n{\n    return a;\n}\n\nint f(int *p, int n)\n{\n    int i;\n    int s = 0;\n\n    for (i = 0; i < n; i++) {\n        s = s + p[i];\n    }\n    return g(s);\n}\n\nint h(void)\n{\n    return 1;\n}\n'

    def test_the_file_is_cut_at_the_function(self):
        import reword
        before, body, after = reword.split(self.TEXT, 'f')
        self.assertEqual(before + body + after, self.TEXT)
        self.assertTrue(body.startswith('int f(') and body.endswith('}\n'))
        self.assertEqual(reword.prototypes(after, set()), '\nint h(void);\n')
        self.assertIn('return a;', reword.prototypes(before, {'g'}))

    def test_rewrites_keep_the_braces(self):
        import random, reword
        random.seed(1)
        body = reword.split(self.TEXT, 'f')[1]
        new = {reword.rewrite(body, 3) for _ in range(300)}
        self.assertGreater(len(new), 50)
        self.assertTrue(all(x.count('{') == x.count('}') and x.startswith('int f(') for x in new))

    def test_reduce_takes_back_what_is_not_needed(self):
        import reword
        start, best = 'a\nb\nc\nd', 'a\nB\nc\nD'
        self.assertEqual(reword.reduce(start, best, lambda t: 0 if 'B' in t else 5, float('inf')), 'a\nB\nc\nd')


if __name__ == '__main__':
    unittest.main()
