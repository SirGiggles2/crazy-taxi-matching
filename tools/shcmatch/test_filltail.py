#!/usr/bin/env python3
"""fill.py --tail: the functions behind the unit's end go, and what the unit still calls there becomes an import."""
import os, re, sys, unittest

HERE = os.path.dirname(os.path.abspath(__file__))


def cut_tail(game):
    """only the function under test: fill.py itself wants a game folder around it"""
    s = open(os.path.join(HERE, '..', '..', game, 'tools', '1-2-baseline', 'fill.py'), encoding='utf-8').read()
    env = {'re': re, 'sys': sys}
    for pat in (r'^LABEL = .*$', r'^IDENT = .*$', r'^FN_MARK = .*$', r'^def cut_tail\(.*?(?=^def )'):
        exec(re.search(pat, s, re.M | re.S if 'def' in pat else re.M).group(0), env)
    return env['cut_tail']


SRC = '''          .EXPORT     _one
          .EXPORT     _rest
          .EXPORT     _far
          .SECTION    P,CODE,ALIGN=4
_one:                            ; function: one
          MOV.L       L1,R3   ; _far
          RTS
          NOP
L1:
          .DATA.L     _far
          .ALIGN      4
_rest:                           ; function: rest
          RTS
          NOP
_far:                            ; function: far
          RTS
L2:
          NOP
          .END
'''.splitlines(True)


class Tail(unittest.TestCase):
    def test_both_games(self):
        for g in ('ct1-us', 'ct2-us'):
            out = ''.join(cut_tail(g)(list(SRC), 'rest'))
            self.assertIn('.IMPORT     _far', out)
            self.assertNotIn('.EXPORT     _far', out)
            self.assertNotIn('_rest', out)
            self.assertIn('.EXPORT     _one', out)
            self.assertTrue(out.rstrip().endswith('.END'))

    def test_refuses(self):
        for g in ('ct1-us', 'ct2-us'):
            with self.assertRaises(SystemExit):
                cut_tail(g)(list(SRC), 'missing')
            with self.assertRaises(SystemExit):      # the unit loads from a pool behind the cut
                cut_tail(g)([l.replace('L1,R3', 'L2,R3') for l in SRC], 'rest')


if __name__ == '__main__':
    unittest.main()
