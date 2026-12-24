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


if __name__ == '__main__':
    unittest.main()
