#!/usr/bin/env python3
"""Tests for nestsweep.py. No compiler needed: python3 -I tools/shcmatch/test_nestsweep.py"""
import os, subprocess, sys, tempfile, unittest
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import nestsweep as n


class Nest(unittest.TestCase):
    def test_terms(self):
        self.assertEqual(n.terms('a && (b && c) && d'), ['a', '(b && c)', 'd'])
        self.assertIsNone(n.terms('a && b || c'))

    def test_split_copies_the_else(self):
        self.assertEqual(n.split(['a', 'b'], 'x = 1;', 'x = 2;', {0}),
                         '{ if (a) { if (b) x = 1; else x = 2; } else x = 2; }')

    def test_places(self):
        f = '{ if (a && b) { if (c) x(); } else y(); if (d) z(); }'
        p = n.places(f)
        self.assertEqual(len(p), 1)
        self.assertEqual(p[0][2:], (['a', 'b'], '{ if (c) x(); }', 'y();'))

    def test_every_split_is_tried(self):
        self.assertEqual(len(list(n.moves('{ if (a && b && c) x(); }'))), 3)

    def test_dangling_else_stays_with_its_if(self):
        f = '{ if (a && b) { if (c) x(); } else y(); }'
        for r, t, _ in n.moves(f):
            self.assertEqual(t, '{ if (a) { if (b) { if (c) x(); } else y(); } else y(); }')

    def test_ternary_test_is_left_alone(self):
        self.assertIsNone(n.terms('a && b ? c : d'))

    def test_comments_are_left_alone(self):
        self.assertEqual(n.places('{ /* if (a && b) x(); */ if (c) y(); }'), [])

    def test_bare_do_and_switch_are_left_alone(self):
        self.assertEqual(n.places('{ if (a && b) do { x(); } while (c); }'), [])
        self.assertEqual(n.places('{ if (a && b) switch (c) { case 1: x(); } }'), [])

    def test_failing_score_command_is_an_error(self):
        with tempfile.TemporaryDirectory() as d:
            with open(os.path.join(d, 't.c'), 'w') as h:
                h.write('void f(int a, int b)\n{\n    if (a && b) x();\n}\n')
            r = subprocess.run([sys.executable, '-I', os.path.abspath(n.__file__), 't.c', 'f', sys.executable.replace('\\', '/') + ' --version'],
                               cwd=d, capture_output=True, text=True)
            self.assertNotEqual(r.returncode, 0)
            self.assertIn('no score', r.stderr)
            self.assertEqual(os.listdir(os.path.join(d, 'build')), [])


if __name__ == '__main__':
    unittest.main()
