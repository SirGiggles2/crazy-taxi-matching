import os, shutil, subprocess, sys, tempfile, unittest
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ct2exact


def tree(files):
    d = tempfile.mkdtemp()
    for rel, head in files.items():
        p = os.path.join(d, 'src', rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w').write(head + '\nint x;\n')
    os.makedirs(os.path.join(d, 'build'))
    for f in ('1ST_READ.BIN', 'build/out.bin'):
        open(os.path.join(d, f), 'wb').write(b'game')
    return d


def run(d, game):
    return subprocess.run([sys.executable, '-I', ct2exact.__file__, '--game', game, d], capture_output=True, text=True)


class T(unittest.TestCase):
    def test_ct1_size(self):
        d = tree({'one.c': '/* @unit 0C010000-0C010010 */',
                  'two.c': '/* @unit 0C010010-0C010018 */'})
        self.addCleanup(shutil.rmtree, d)
        result = subprocess.check_output(
            [sys.executable, '-I', ct2exact.__file__, '--game', 'ct1', d], text=True)
        self.assertIn('exact code 24 data 0 of 1468208', result)

    def test_no_count_without_a_match(self):
        for game in ('ct1', 'ct2'):
            d = tree({'one.c': '/* @unit 0C010000-0C010010 */'})
            self.addCleanup(shutil.rmtree, d)
            open(os.path.join(d, 'build', 'out.bin'), 'wb').write(b'gamf')
            self.assertEqual(run(d, game).returncode, 1)

    def test_no_count_from_a_stale_build(self):
        for game in ('ct1', 'ct2'):
            d = tree({'one.c': '/* @unit 0C010000-0C010010 */'})
            self.addCleanup(shutil.rmtree, d)
            os.utime(os.path.join(d, 'build', 'out.bin'), (1, 1))
            self.assertEqual(run(d, game).returncode, 1)

    def test_sums_code_and_data(self):
        d = tree({'a.c': '/* @unit 0C010000-0C010010 -size */',
                  'sdk/b.c': '/* @unit 0C020000-0C020008 @data 0C030000-0C030004 */'})
        self.assertEqual(ct2exact.count(ct2exact.units(d)), (24, 4))

    def test_counts_assembly_units(self):
        d = tree({'a.c': '/* @unit 0C010000-0C010010 */', 'sdk/b.src': '; @unit 0C010010-0C010018', 'c.src': '; no unit'})
        self.addCleanup(shutil.rmtree, d)
        self.assertEqual(ct2exact.count(ct2exact.units(d)), (24, 0))
        self.assertIn('assembly units: 8 bytes', run(d, 'ct1').stdout)

    def test_kept_instructions_do_not_count(self):
        d = tree({'a.c': '/* @unit 0C010000-0C010020 +asmfunc=two -size */'})
        self.addCleanup(shutil.rmtree, d)
        open(os.path.join(d, 'functions.txt'), 'w').write('F 0c010000 8 one\nF 0c010008 4 two\nF 0c01000c 4 three\n')
        image = bytearray(0x20)
        image[8:10] = b'\x03\xD3'         # mov.l @(12,pc),r3 at 0C010008: the word at 0C010018
        for f in ('1ST_READ.BIN', 'build/out.bin'):
            open(os.path.join(d, f), 'wb').write(image)
        self.assertEqual([u[1:3] for u in ct2exact.units(d)],
                         [(0x0C010000, 0x0C010008), (0x0C01000C, 0x0C010018), (0x0C01001C, 0x0C010020)])
        self.assertEqual(ct2exact.count(ct2exact.units(d)), (24, 0))

    def test_kept_mova_constant_does_not_count(self):
        d = tree({'a.c': '/* @unit 0C010000-0C010020 +asmfunc=two -size */'})
        self.addCleanup(shutil.rmtree, d)
        open(os.path.join(d, 'functions.txt'), 'w').write('F 0c010000 8 one\nF 0c010008 4 two\nF 0c01000c 4 three\n')
        image = bytearray(0x20)
        image[8:10] = b'\x03\xC7'         # mova @(12,pc),r0 at 0C010008: the float at 0C010018
        for f in ('1ST_READ.BIN', 'build/out.bin'):
            open(os.path.join(d, f), 'wb').write(image)
        self.assertEqual(ct2exact.count(ct2exact.units(d)), (24, 0))

    def kept_words(self, words, size):
        """Addresses that one kept function at 0C010000 takes out of a 0x40 byte unit."""
        d = tree({'a.c': '/* @unit 0C010000-0C010040 +asmfunc=one -size */'})
        self.addCleanup(shutil.rmtree, d)
        open(os.path.join(d, 'functions.txt'), 'w').write(f'F 0c010000 {size} one\nF 0c010020 32 two\n')
        image = bytearray(b'\x09\x00' * 0x20)
        for at, word in words.items():
            image[at:at + 2] = word.to_bytes(2, 'little')
        open(os.path.join(d, '1ST_READ.BIN'), 'wb').write(image)
        return {a - 0x0C010000 for s, e in ct2exact.kept(os.path.join(d, 'src', 'a.c'), d, 0x0C010000, 0x0C010040)
                for a in range(s, e, 2)} - set(range(0, 0x20, 2))

    def test_case_behind_the_size_of_the_row(self):
        # mova table,r0; mov.w @(r0,r1),r0; braf r0; nop; table: 4, 8; case 1: rts; nop; case 2: mov.l @(0C010030),r3; rts
        words = {0: 0xC701, 2: 0x001D, 4: 0x0023, 8: 4, 10: 8, 12: 0x000B, 16: 0xD307, 18: 0x000B}
        self.assertEqual(self.kept_words(words, 8), {0x30, 0x32})

    def test_case_before_its_table(self):
        # bra 8; nop; case 1: mov.l @(0C010030),r3; rts; 8: the switch, table at 14: case 1, case 2: mov.l @(0C010034),r3; rts
        words = {0: 0xA002, 4: 0xD30A, 6: 0x000B, 8: 0xC702, 10: 0x001D, 12: 0x0023, 20: 0xFFF4, 22: 0x0008, 24: 0xD306, 26: 0x000B}
        self.assertEqual(self.kept_words(words, 28), {0x30, 0x32, 0x34, 0x36})

    def test_call_into_the_function(self):
        # bsr 8; nop; rts; nop; 8: mov.l @(0C010030),r3; rts
        self.assertEqual(self.kept_words({0: 0xB002, 4: 0x000B, 8: 0xD309, 10: 0x000B}, 12), {0x30, 0x32})

    def test_table_of_addresses(self):
        # mova table,r0; mov.l @(r0,r1),r0; jmp @r0; a case reached only through the table loads 0C010030
        self.assertEqual(self.kept_words({0: 0xC701, 2: 0x001E, 4: 0x402B, 16: 0xD307, 18: 0x000B}, 20), {0x30, 0x32})

    def test_constant_is_not_an_instruction(self):
        # mov.l @(0C010008),r3; rts; the constant 0000D309 reads as a load of 0C010030
        self.assertEqual(self.kept_words({0: 0xD301, 2: 0x000B, 8: 0xD309}, 12), set())

    def test_unreadable_switch_names_every_load(self):
        self.assertEqual(self.kept_words({0: 0x0023, 8: 0xD309}, 4), {0x30, 0x32})

    def test_overlap_is_an_error(self):
        d = tree({'a.c': '/* @unit 0C010000-0C010010 */', 'b.c': '/* @unit 0C01000C-0C010020 */'})
        with self.assertRaises(ValueError):
            ct2exact.count(ct2exact.units(d))

    def test_no_header_is_not_counted(self):
        d = tree({'gen_a.c': '/* generated */'})
        self.assertEqual(ct2exact.count(ct2exact.units(d)), (0, 0))


if __name__ == '__main__':
    unittest.main()
