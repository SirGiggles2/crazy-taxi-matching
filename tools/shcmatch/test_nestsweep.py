#!/usr/bin/env python3
"""Tests for nestsweep.py. No compiler needed: python3 -I tools/shcmatch/test_nestsweep.py"""
import os, sys, unittest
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


if __name__ == '__main__':
    unittest.main()
