#!/usr/bin/env python3
"""fill.py +asmfunc: a word the C loads out of a kept function's bytes must be the value the C meant."""
import os, re, unittest

HERE = os.path.dirname(os.path.abspath(__file__))


def kept_word(game):
    s = open(os.path.join(HERE, '..', '..', game, 'tools', '1-2-baseline', 'fill.py'), encoding='utf-8').read()
    env = {'re': re}
    exec(re.search(r'^def kept_word\(.*?(?=^def )', s, re.M | re.S).group(0), env)
    return env['kept_word']


class KeptWord(unittest.TestCase):
    def test_both_games(self):
        for g in ('ct1-us', 'ct2-us'):
            f, names = kept_word(g), {'replay': 0x0C04AE88}
            for opnd, size, word in (("H'44960000", 4, 0x44960000), ('-18', 2, 0xFFEE), ('150', 2, 150), ('_D_0c1ec4a8', 4, 0x0C1EC4A8),
                                     ("_D_0c1ec4a8+H'00000010", 4, 0x0C1EC4B8), ('_D_0c1ec4a8+4', 4, 0x0C1EC4AC), ("H'0000000C+_D_0c1ec4a8", 4, 0x0C1EC4B4), ('_replay', 4, 0x0C04AE88)):
                self.assertIsNone(f(opnd, size, word, names), opnd)
                self.assertIsNotNone(f(opnd, size, word + 1, names), opnd)
            self.assertIn('no known address', f('_other', 4, 0, names))
            self.assertIn('cannot read', f('L12', 4, 0, names))


if __name__ == '__main__':
    unittest.main()
