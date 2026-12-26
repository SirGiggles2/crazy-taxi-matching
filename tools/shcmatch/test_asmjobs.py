"""Synthetic linked units. Neither a disc nor GitHub is needed."""
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import asmjobs
import auto_worker
import team_ranges


class Kept(unittest.TestCase):
    def setUp(self):
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        self.root = Path(scratch.name)
        self.tree = self.root / 'ct1-us'
        self.target = self.tree / 'src/demo.c'
        self.target.parent.mkdir(parents=True)
        self.header = '/* @unit 0C010000-0C010030 @data 0C011000-0C011004 +asmfunc=a:0C010010,b +r01 */'
        self.original = (self.header + '\nvoid a(void)\n{\n}\nvoid b(void)\n{\n}\n').encode()
        self.target.write_bytes(self.original)
        self.lock = self.root / 'tools/shcmatch/learn/benchmark.json'
        self.lock.parent.mkdir(parents=True)
        self.set_lock()
        (self.root / 'README.md').touch()
        findings = self.root / 'docs/findings'
        findings.mkdir(parents=True)
        (findings / 'ct1-queue.tsv').write_text('start\tend\tnames\n')
        (self.tree / 'functions.txt').write_text(
            'F 0c010000 8 a\nF 0c010010 8 b\nF 0c010020 8 invisible\nD 0c010030 0 end\n')
        self.addCleanup(team_ranges.clear_cache)

    def set_lock(self, *names):
        self.lock.write_text(json.dumps({'functions': {'ct1': list(names), 'ct2': []}}))
        team_ranges.clear_cache()

    def jobs(self):
        return list(asmjobs.discover(self.root, 'ct1'))

    def test_only_open_spans_and_keep_explicit_suffix(self):
        rows = self.jobs()
        self.assertEqual([(r['names'], r['start'], r['end']) for r in rows],
                         [('a', 0x0c010000, 0x0c010010), ('b', 0x0c010010, 0x0c010020)])
        self.assertIn(b'+asmfunc=a:0C010010 +r01', asmjobs.remove(self.original, 'b'))
        self.assertNotIn(b'+asmfunc', asmjobs.remove(asmjobs.remove(self.original, 'a'), 'b'))
        with self.assertRaises(ValueError):
            asmjobs.remove(self.original, 'invisible')

    def test_lock_anywhere_vetoes_file_even_when_not_in_source(self):
        self.set_lock('invisible')
        self.assertEqual(self.jobs(), [])
        self.set_lock('a')
        self.assertEqual(self.jobs(), [])

    def test_recheck_after_claim(self):
        row = self.jobs()[0]
        self.set_lock('invisible')
        with patch.object(auto_worker, 'command', side_effect=AssertionError('compiled locked file')):
            status = auto_worker.attempt(self.root, self.root, row, lambda: None, 25, False, True)
        self.assertNotEqual(status, 'review')
        self.assertEqual(self.target.read_bytes(), self.original)

    def test_promotion_requires_link_and_checker_in_a_private_tree(self):
        row = self.jobs()[0]
        for failure in ('header', 'range', 'fallback', 'diff', 'no-marker', 'false-match', 'proof', 'lost', None):
            self.target.write_bytes(self.original)
            def command(args, cwd, log, check, *extra):
                self.assertEqual(self.target.read_bytes(), self.original)
                if 'sortfirst.py' in str(args):
                    self.assertEqual(args[args.index('--only') + 1], 'a')
                    draft = self.original
                    if failure == 'header':
                        draft = asmjobs.remove(draft, 'b')
                    if failure == 'range':
                        draft = draft.replace(b'@unit', b'UNKNOWN')
                    Path(args[args.index('-o') + 1]).write_bytes(draft)
                if 'build.sh' in args:
                    self.assertNotIn(failure, ('header', 'range'))
                    self.assertNotEqual(cwd, self.tree)
                    self.assertIn(b'+asmfunc=b ', (cwd / 'src/demo.c').read_bytes())
                    marker = 'DIFFERS' if failure == 'no-marker' else 'MATCH: build/out.bin is byte-identical to 1ST_READ.BIN'
                    log.write_text(marker if failure == 'fallback' else '  compiled C unit demo\n' + marker)
                    (cwd / 'build').mkdir(exist_ok=True)
                    (cwd / 'build/out.bin').write_bytes(b'bad' if failure == 'false-match' else b'test')
                    if failure == 'lost':
                        raise RuntimeError('lease')
                    return int(failure == 'diff')
                if 'ct2exact.py' in str(args):
                    return int(failure == 'proof')
                return 0
            (self.tree / '1ST_READ.BIN').write_bytes(b'test')
            (self.tree / 'BASE').write_text('0C010000')
            with patch.object(auto_worker, 'command', command):
                if failure == 'lost':
                    with self.assertRaises(RuntimeError):
                        auto_worker.attempt(self.root, self.root, row, lambda: None, 25, False, True)
                else:
                    status = auto_worker.attempt(self.root, self.root, row, lambda: None, 25, False, True)
                    self.assertEqual(status == 'review', failure is None)
            self.assertEqual(self.target.read_bytes(), self.original if failure else asmjobs.remove(self.original, 'a'))

    def test_mapped_external_call_is_outside_unit(self):
        self.set_lock('outside')
        self.target.write_bytes(self.original + b'extern void outside(void);\n')
        self.assertFalse(self.jobs())
        with (self.tree / 'functions.txt').open('a') as f:
            f.write('F 0c012000 12 outside\n')
        self.assertEqual(len(self.jobs()), 2)

    def test_search_claimed_function_only(self):
        import sortfirst
        out = self.root / 'best.c'
        rows = {'a': ('order', 4), 'b': ('order', 1)}
        args = ['sortfirst', 'ct1', str(self.target), '--only', 'a', '-o', str(out)]
        with patch.object(sys, 'argv', args), patch.object(sortfirst, 'Trial') as trial, \
                patch.object(sortfirst, 'file_setup', side_effect=lambda t,r,*args: (t,r)), \
                patch.object(sortfirst, 'search', return_value=(self.original.decode(), 5)) as search:
            for score in (2, 0):
                trial.return_value.left = 12
                trial.return_value.side_effect = [rows, dict(rows, a=('order', score))]
                self.assertEqual(sortfirst.main(), int(score != 0))
                self.assertEqual(search.call_args.args[1], 'a')
                self.assertEqual(out.exists(), score == 0)
            self.assertEqual(search.call_count, 2)

    def test_skip_missing_body(self):
        self.target.write_bytes(self.original.replace(b'void a(void)\n{\n}', b'void a(void);'))
        self.assertEqual([row['names'] for row in self.jobs()], ['b'])

    def test_one_job_per_file_per_batch(self):
        a, b = self.jobs()
        other = dict(b, target='ct1-us/src/other.c')
        self.assertEqual(list(auto_worker.pending_jobs([a, b, other], lambda row: self.root)),
                         [(a, self.root), (other, self.root)])
        (self.root / 'result.json').touch()
        self.assertEqual(list(auto_worker.pending_jobs([a, b], lambda row: self.root if row == a else self.tree)),
                         [(b, self.tree)])

    def test_no_locked_stand_ins(self):
        import sortfirst
        text = self.original.decode() + 'extern void outside(void);\n    outside();\n'
        with patch.object(sortfirst.core, 'locked', return_value={'functions': {'ct1': ['outside']}}):
            self.assertEqual(sortfirst.callees(text, {'outside': 0x0c010040}, 0x0c010000, 0x0c010030), [])

    def test_count_actual_attempts_instead_of_budget(self):
        import sortfirst
        with patch.object(sortfirst.subprocess, 'run') as run:
            run.return_value.stdout = b'best 6 after 75 tries, 1s'
            run.return_value.returncode = 0
            self.assertEqual(sortfirst.search('draft', 'a', 'ct1', 98, 1, None), (None, 75))
