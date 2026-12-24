#!/usr/bin/env python3
"""python3 tools/shcmatch/test_blocks.py   (made-up code, no game file needed)"""
import os, sys, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from blocks import count

NOP, RTS = 0x0009, 0x000B


class Count(unittest.TestCase):
    def test_straight(self):
        self.assertEqual(count([NOP, RTS, NOP]), (1, False))

    def test_if(self):                      # bf over one instruction: head, body, join
        self.assertEqual(count([0x8B00, NOP, RTS, NOP]), (3, False))

    def test_slot_is_no_block(self):        # bf/s: the delay slot belongs to the head
        self.assertEqual(count([0x8F01, NOP, NOP, RTS, NOP]), (3, False))

    def test_loop(self):                    # bf back to the start
        self.assertEqual(count([NOP, 0x8BFD, RTS, NOP]), (2, False))

    def test_pool_is_skipped(self):         # bra over two pool words that look like branches
        self.assertEqual(count([0xA002, NOP, 0x8B00, 0x8B00, RTS, NOP]), (2, False))

    def test_table(self):
        self.assertEqual(count([0x0023, NOP, NOP]), (1, True))


if __name__ == '__main__':
    unittest.main()
