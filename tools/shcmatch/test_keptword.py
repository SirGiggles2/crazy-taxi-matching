#!/usr/bin/env python3
"""fill.py +asmfunc: a word the C loads out of a kept function's bytes must be the value the C meant."""
import os, re, struct, subprocess, sys, tempfile, unittest

HERE = os.path.dirname(os.path.abspath(__file__))


def kept_word(game):
    with open(os.path.join(HERE, '..', '..', game, 'tools', '1-2-baseline', 'fill.py'), encoding='utf-8') as f:
        s = f.read()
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
            self.assertIsNone(f("L12+H'00000004", 4, 0x0C010014, names, {'L12': 0x0C010010}))
            self.assertIn('no known address', f('_other', 4, 0, names))
            self.assertIn('no known address', f('L12', 4, 0, names))
            self.assertIn('no known address', f('_a-_b', 4, 0, names))
            self.assertIsNone(f('_replay-L12', 4, 0x3AE78, names, {'L12': 0x0C010010}))      # -pic=1: a distance, forwards and backwards
            self.assertIsNotNone(f('_replay-L12', 4, 0x3AE79, names, {'L12': 0x0C010010}))
            self.assertIsNone(f('_replay-L12', 4, 0xFFFFFFF8, names, {'L12': 0x0C04AE90}))
            self.assertIn('cannot read', f('_a*2', 4, 0, names))


# A unit of three functions: reader loads a word that lies in the bytes of kept (its pool there, the compiler's own one behind last), as in the image made up below.
UNIT = """          .IMPORT     _known
          .IMPORT     _other
          .IMPORT     _near
          .SECTION    P,CODE,ALIGN=4
_reader:                         ; function: reader
          MOV.L       L5,R0
          RTS
          NOP
          NOP
_kept:                           ; function: kept
          RTS
          NOP
_last:                           ; function: last
          RTS
          NOP
L5:
          .DATA.L     %s
          .SECTION    B,DATA,ALIGN=4
L90:
          .RES.L      1
L91:
          .RES.L      1
          .END
"""


class WholeUnit(unittest.TestCase):
    """fill.py on that unit: every kind of name must be looked at, and one with no address must stop it."""

    def fill(self, game, operand, word):
        tool = os.path.abspath(os.path.join(HERE, '..', '..', game, 'tools', '1-2-baseline', 'fill.py'))
        with tempfile.TemporaryDirectory() as d:
            def w(name, text):
                with open(os.path.join(d, name), 'w') as f:
                    f.write(text)
            w('functions.txt', 'F 0c010000 6 reader\nF 0c010008 4 kept\nF 0c010010 4 last\nD 0c010014 4 end\n')
            w('symbols.txt', '0c200000 known\n')
            w('BASE', '0c010000')
            w('in.s', UNIT % operand)
            with open(os.path.join(d, '1ST_READ.BIN'), 'wb') as f:
                f.write(struct.pack('<6HI2H', 0xD002, 0x000B, 9, 9, 0x000B, 9, word, 0x000B, 9))
            r = subprocess.run([sys.executable, tool, 'in.s', 'out.s', '0C010000', '0C010014', '--asmfunc=kept', '--bsym=0C300000',
                                '--abs=_near=0C400000'], cwd=d, capture_output=True, text=True)
            return r.returncode, r.stderr

    def test_both_games(self):
        for g in ('ct1-us', 'ct2-us'):
            for operand, word in (("H'44960000", 0x44960000), ('_known', 0x0C200000), ('_near', 0x0C400000), ('L91', 0x0C300004), ('_last', 0x0C010010),
                                  ("_last+H'00000002", 0x0C010012), ('_D_0c500000', 0x0C500000)):
                self.assertEqual(self.fill(g, operand, word), (0, ''), operand)
                code, err = self.fill(g, operand, word + 4)
                self.assertNotEqual(code, 0, operand)
                self.assertIn('the original has', err, operand)
            code, err = self.fill(g, '_other', 0)
            self.assertNotEqual(code, 0)
            self.assertIn('no known address', err)


if __name__ == '__main__':
    unittest.main()
