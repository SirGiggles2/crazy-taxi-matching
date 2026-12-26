"""Tests for sortfirst.py: file setup before search, and the search only where it can help."""
import os
import sys
import time
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import codediff
import sortfirst


class StandIn(unittest.TestCase):
    def test_a_void_function_gets_an_empty_body(self):
        self.assertEqual(sortfirst.stand_in('extern void replay(int n);', 'replay'), 'void replay(int n)\n{\n}\n')

    def test_a_value_is_returned(self):
        self.assertEqual(sortfirst.stand_in('int abs(int n);', 'abs'), 'int abs(int n)\n{\n    return 0;\n}\n')

    def test_parameters_without_names_get_one(self):
        self.assertEqual(sortfirst.stand_in('extern void f(float, VEC *, unsigned int, int *p);', 'f'),
                         'void f(float a0, VEC *a1, unsigned int a2, int *p)\n{\n}\n')

    def test_a_comment_behind_the_prototype_is_no_problem(self):
        self.assertEqual(sortfirst.stand_in('void f(void);    /* draws */', 'f'), 'void f(void)\n{\n}\n')

    def test_no_prototype_no_stand_in(self):
        self.assertIsNone(sortfirst.stand_in('void g(void);', 'f'))


class Callees(unittest.TestCase):
    AT = {'f': 0x0C011000, 'near': 0x0C012000, 'far': 0x0C050000, 'other': 0x0C012100}

    def test_only_functions_close_by_that_the_file_calls_and_does_not_hold(self):
        text = '/* @unit */\nvoid near(void);\nvoid far(void);\nvoid f(void)\n{\n    near();\n    far();\n}\n'
        self.assertEqual(sortfirst.callees(text, self.AT, 0x0C011000, 0x0C011100), ['near'])


class Setup(unittest.TestCase):
    TEXT = '/* @unit 0C011000-0C011100 +r01 */\nvoid near(void);\nvoid before(void);\nvoid f(void)\n{\n    near();\n    before();\n}\n'
    AT = {'near': 0x0C011200, 'before': 0x0C010000}

    def test_the_stand_ins_lie_behind_the_unit(self):
        out = sortfirst.setup(self.TEXT, ['near', 'before'], self.AT, 0x0C011100)
        self.assertTrue(out.startswith('/* @unit 0C011000-0C011100 +r01 +tail=sortFirstRest */\n'))
        self.assertLess(out.index('void f(void)\n{'), out.index('void sortFirstRest(void)'))
        self.assertLess(out.index('void sortFirstRest(void)'), out.index('void near(void)\n{'))

    def test_a_function_in_front_of_the_unit_stays_out_of_reach_of_bsr(self):
        out = sortfirst.setup(self.TEXT, ['before'], self.AT, 0x0C011100)
        between = out[out.index('void sortFirstRest(void)'):out.index('void before(void)\n{')]
        self.assertGreater(sortfirst.length(between), 4096)

    def test_the_first_one_is_long_so_the_constants_of_the_unit_come_before_it(self):
        at = {'near': 0x0C011100, 'before': 0x0C010000}             # near begins where the unit ends
        out = sortfirst.setup(self.TEXT, ['near', 'before'], at, 0x0C011100)
        self.assertIn('+tail=near */', out.split('\n', 1)[0])        # nothing in front of it: bsr has to reach it
        body = out[out.index('void near(void)\n{'):out.index('void before(void)\n{')]
        self.assertGreater(sortfirst.length(body.split('}')[0]), 1020)

    def test_a_short_gap_is_long_enough_too(self):
        out = sortfirst.setup(self.TEXT, ['near'], self.AT, 0x0C011100)
        self.assertGreater(sortfirst.length(out[out.index('void sortFirstRest'):out.index('void near(void)\n{')]), 1020)

    def test_a_file_that_has_stand_ins_is_left_alone(self):
        self.assertIsNone(sortfirst.setup(self.TEXT.replace('+r01', '+r01 +tail=x'), ['near'], self.AT, 0x0C011100))


class Stretches(unittest.TestCase):
    AT = {'a': 0x1000, 'b': 0x2000, 'c': 0x5000, 'd': 0x6000}

    def test_a_source_file_is_one_stretch_so_it_grows_outwards_from_the_unit(self):
        front, behind = sortfirst.stretches(['a', 'b', 'c', 'd'], self.AT, 0x4000)
        self.assertEqual(front, [['b'], ['b', 'a']])
        self.assertEqual(behind, [['c'], ['c', 'd']])


class Better(unittest.TestCase):
    def test_a_lower_sum_is_better(self):
        self.assertTrue(sortfirst.better({'a': 0, 'b': 3}, {'a': 0, 'b': 9}))

    def test_not_at_the_cost_of_a_function_that_was_exact(self):
        self.assertFalse(sortfirst.better({'a': 1, 'b': 0}, {'a': 0, 'b': 9}))

    def test_not_when_a_function_is_gone(self):
        self.assertFalse(sortfirst.better({'b': 0}, {'a': 0, 'b': 9}))


class Queue(unittest.TestCase):
    def test_the_nearest_first_and_the_far_ones_too(self):         # Exec_Check_Point went from 105 to 0
        rows = {'done': ('exact', 0), 'far': ('draft', 300), 'b': ('order', 12), 'a': ('scratch', 4), 'jump': ('table', 9), 'big': ('code', 150)}
        self.assertEqual(sortfirst.queue(rows), ['a', 'jump', 'b', 'big', 'far'])

    def test_in_a_linked_unit_only_the_kept_functions_are_open(self):
        rows = {'kept': ('order', 12), 'proved': ('order', 2)}
        self.assertEqual(sortfirst.queue(rows, ['kept']), ['kept'])


class Hang(unittest.TestCase):
    def test_a_compiler_that_hangs_is_stopped(self):
        began = time.monotonic()
        with self.assertRaises(SystemExit):
            codediff.start([sys.executable, '-c', 'import subprocess, sys; subprocess.run([sys.executable, "-c", "import time; time.sleep(60)"])'], '.', dict(os.environ), 1)
        self.assertLess(time.monotonic() - began, 20)


if __name__ == '__main__':
    unittest.main()
