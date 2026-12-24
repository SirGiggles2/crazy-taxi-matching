import struct
import unittest

import holes

BASE = 0x1000
NOP, RTS = 0x0009, 0x000B


def run(words, rows):
    return holes.holes(struct.pack("<%dH" % len(words), *words), BASE, rows)


class Holes(unittest.TestCase):
    def test_pool_is_not_code(self):
        # mov.l @(4),r0 loads 1008; its low half looks like an rts
        words = [0xD001, RTS, NOP, NOP, RTS, 0x0C0D, RTS, NOP]
        self.assertEqual(run(words, [(0x1000, 6, "a"), (0x100C, 4, "b")]), [])

    def test_empty_function_behind_the_pool(self):
        words = [0xD001, RTS, NOP, NOP, 0x1234, 0x0C0D, RTS, NOP, RTS, NOP]
        self.assertEqual(run(words, [(0x1000, 6, "a"), (0x1010, 4, "b")]), [(0x100C, 4, "a", False)])

    def test_function_right_behind_the_code(self):
        words = [RTS, NOP, 0xE001, 0x7001, RTS, 0x6003, NOP, NOP, RTS, NOP]
        self.assertEqual(run(words, [(0x1000, 4, "a"), (0x1010, 4, "b")]), [(0x1004, 8, "a", False)])

    def test_end_of_the_function_in_front(self):
        words = [0x8901, RTS, NOP, 0xE001, RTS, NOP, RTS, NOP]   # bt to 1006
        self.assertEqual(run(words, [(0x1000, 6, "a"), (0x100C, 4, "b")]), [(0x1006, 6, "a", True)])

    def test_jump_table_is_left_out(self):
        words = [0xC701, RTS, NOP, NOP, RTS, NOP, RTS, NOP]
        self.assertEqual(run(words, [(0x1000, 6, "a"), (0x100C, 4, "b")]), [])

    def test_word_load(self):
        words = [0x9001, RTS, NOP, RTS, RTS, NOP]   # mov.w loads 1006
        self.assertEqual(run(words, [(0x1000, 6, "a"), (0x1008, 4, "b")]), [])

    def test_rows(self):
        self.assertEqual(holes.read_rows("D 0c02 4 x\nF 0c010010 6 b\nF 0c010000 8 a c\n"),
                         [(0x0C010000, 8, "a"), (0x0C010010, 6, "b")])


if __name__ == "__main__":
    unittest.main()
