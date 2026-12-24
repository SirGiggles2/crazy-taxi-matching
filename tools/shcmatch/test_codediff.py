import unittest

import codediff


class Compare(unittest.TestCase):
    def test_instruction_after_a_pool_is_seen(self):
        # mov.l of the pool at 4; bra over it to 6; nop; pad; pool; two moves; rts; nop. Without the pool the second move is number 4.
        ours = [0xD201, 0xA003, 0x0009, 0, 0x1234, 0x5678, 0x66C3, 0xE901, 0x000B, 0x0009]
        sega = ours[:7] + [0xE902] + ours[8:]
        self.assertEqual(codediff.compare(ours, sega)[0], 2)

    def test_pool_and_displacement_do_not_count(self):
        self.assertEqual(codediff.compare([0xD201, 0x000B, 0x0009, 0, 1, 2], [0xD202, 0x000B, 0x0009, 0, 3, 4])[0], 0)


class PoolOrder(unittest.TestCase):
    # mov.l @(..),r1; mov.l @(..),r2; rts; nop; two pool words at 8 and 12
    SEGA = [0xD101, 0xD202, 0x000B, 0x0009, 1, 0, 2, 0]

    def test_same_order(self):
        self.assertIsNone(codediff.pool_order(self.SEGA, self.SEGA, 0))

    def test_swapped_places(self):
        ours = [0xD102, 0xD201] + self.SEGA[2:]
        self.assertEqual(codediff.compare(ours, self.SEGA)[0], 0)
        self.assertEqual(codediff.pool_order(ours, self.SEGA, 0), (1, 2, 1))

    def test_pool_further_away_is_the_same_order(self):
        ours = [0xD102, 0xD203] + self.SEGA[2:4] + [0x0009, 0x0009] + self.SEGA[4:]
        self.assertIsNone(codediff.pool_order(ours, self.SEGA, 0))

    def test_one_word_shared_by_two_loads(self):
        ours = [0xD101, 0xD201] + self.SEGA[2:]
        self.assertEqual(codediff.pool_order(ours, self.SEGA, 0), (2, 1, 2))

    def test_the_other_alignment(self):
        # the same function at 2 mod 4: a nop in front of the pool moves with it
        ours = [0xD102, 0xD202, 0x000B, 0x0009, 0x0009, 1, 0, 2, 0]
        self.assertIsNone(codediff.pool_order(ours, self.SEGA, 0))

    def test_jump_table_is_left_alone(self):
        self.assertIsNone(codediff.pool_order([0x0123, 0x0009], [0x0123, 0x0009], 0))


if __name__ == '__main__':
    unittest.main()
