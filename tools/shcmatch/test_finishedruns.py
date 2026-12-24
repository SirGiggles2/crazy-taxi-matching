import struct, unittest

import finishedruns as f


class Runs(unittest.TestCase):
    funcs = [(0, 'a'), (8, 'b'), (16, 'c'), (24, 'd')]

    def names(self, done='abcd', refs=(), linked=(), locked=()):
        return [r[3] for r in f.runs(self.funcs, 32, set(done), list(refs), list(linked), set(locked))]

    def test_open_function_splits(self):
        self.assertEqual(self.names('acd'), [['c', 'd'], ['a']])

    def test_shared_pool_or_call_shuts_a_run(self):
        self.assertEqual(self.names('acd', refs=[(10, 28, False)]), [['c'], ['a']])  # open b keeps a constant in d's pool
        self.assertEqual(self.names('cd', refs=[(18, 2, True)]), [['d']])           # c calls a, which is open

    def test_call_from_outside_is_fine(self):
        self.assertEqual(self.names('acd', refs=[(10, 28, True)]), [['c', 'd'], ['a']])

    def test_linked_and_locked_left_out(self):
        self.assertEqual(self.names(linked=[(0, 8)]), [['b', 'c', 'd']])
        self.assertEqual(self.names(locked='c'), [['a', 'b'], ['d']])

    def test_references(self):
        code = struct.pack('<4H', 0xD301, 0xBFFE, 0x9001, 0xC700)
        self.assertEqual(list(f.references(code, 0, 0, 8)), [(0, 8, False), (2, 2, True), (4, 10, False), (6, 8, False)])

    def test_constant_is_not_a_call(self):
        code = struct.pack('<4H', 0xD300, 0x0009, 0xBE94, 0xAE94)      # a load of the long 0xAE94BE94
        self.assertEqual(list(f.references(code, 0, 0, 8)), [(0, 4, False)])


if __name__ == '__main__':
    unittest.main()
