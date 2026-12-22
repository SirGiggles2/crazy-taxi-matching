import os, shutil, subprocess, sys, tempfile, unittest
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ct2exact


def tree(files):
    d = tempfile.mkdtemp()
    for rel, head in files.items():
        p = os.path.join(d, 'src', rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w').write(head + '\nint x;\n')
    return d


class T(unittest.TestCase):
    def test_ct1_size(self):
        d = tree({'one.c': '/* @unit 0C010000-0C010010 */',
                  'two.c': '/* @unit 0C010010-0C010018 */'})
        self.addCleanup(shutil.rmtree, d)
        result = subprocess.check_output(
            [sys.executable, '-I', ct2exact.__file__, '--game', 'ct1', d], text=True)
        self.assertIn('exact code 24 data 0 of 1468208', result)

    def test_sums_code_and_data(self):
        d = tree({'a.c': '/* @unit 0C010000-0C010010 -size */',
                  'sdk/b.c': '/* @unit 0C020000-0C020008 @data 0C030000-0C030004 */'})
        self.assertEqual(ct2exact.count(ct2exact.units(d)), (24, 4))

    def test_overlap_is_an_error(self):
        d = tree({'a.c': '/* @unit 0C010000-0C010010 */', 'b.c': '/* @unit 0C01000C-0C010020 */'})
        with self.assertRaises(ValueError):
            ct2exact.count(ct2exact.units(d))

    def test_no_header_is_not_counted(self):
        d = tree({'gen_a.c': '/* generated */'})
        self.assertEqual(ct2exact.count(ct2exact.units(d)), (0, 0))


if __name__ == '__main__':
    unittest.main()
