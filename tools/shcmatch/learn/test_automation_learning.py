"""Disc-free checks for the two-game learner and bounded rewrite search."""
import contextlib
import io
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import reword
import core
import history
import runner
import survey


class Learning(unittest.TestCase):
    def setUp(self):
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        self.root = Path(scratch.name)
        self.log = self.root / 'attempts.jsonl'

    def test_similar_patterns(self):
        label = 'C[] S[mov.l @(n,pc),r]'
        self.assertTrue(history.related(label, 'C[] S[mov #n,r / mov.w @(n,pc),r]'))
        for other in ('C[mov r,r] S[]', 'C[] S[mov.l r,@r]', 'REG mov r,r',
                      'C[] S[bra n]', 'unknown'):
            self.assertFalse(history.related(label, other))

    def test_near_bonus_is_bounded_and_yields_to_direct_evidence(self):
        def change():
            pass
        def log(fn, pattern, game='ct1', compiler='shc'):
            return history.History(self.log, game, fn, 'source', compiler, 1, pattern)
        pattern = 'C[] S[mov #n,r]'
        other = 'C[] S[mov.l @(n,pc),r]'
        for row in (log('train', other, 'ct2'), log('train', other, compiler='other'),
                    log('target', other)):
            row.record('id', 'change', 4, 1)
        self.assertEqual(log('target', pattern).weighted([change]), [change])
        training = log('train', other)
        for i in range(10):
            training.record(str(i), 'change', 4, 1)
        self.assertEqual(log('target', pattern).weighted([change]), [change] * 3)
        log('train', pattern).record('direct', 'change', 4, 5)
        self.assertEqual(log('target', pattern).weighted([change]), [change])

    def test_context_isolation(self):
        # Same name, different table offsets, different instructions.
        for cached in (core.functions, core.image, core.sega, core.distance, core.context, core.releases):
            cached.cache_clear()
            self.addCleanup(cached.cache_clear)
        (self.root / 'wibo').write_bytes(b'fake')
        for i, game in enumerate(('ct1', 'ct2')):
            ws = self.root / ('ws-' + game)
            (ws / 'tools/1-2-baseline').mkdir(parents=True)
            for tool in ('fcmp.py', '1-2-baseline/sdk_masked.py'):
                (ws / 'tools' / tool).touch()
            (ws / 'BASE').write_text('1000')
            (ws / 'functions.txt').write_text(f'F {0x1000 + 2*i:X} 2 example\n')
            (ws / '1ST_READ.BIN').write_bytes(struct.pack('<2H', 0xE001, 0xE002))
        (self.root / 'ws-ct1/.env').write_text('SDK_R01_PATH="/example"\n')
        with patch.object(core, 'W', str(self.root)), patch.object(core, 'SDK', str(self.root)), \
                patch.object(core, 'REPO', str(self.root)), patch.dict('os.environ', {}, clear=True):
            self.assertEqual(core.releases('ct1'), [('SDK_R01_PATH', '/example')])
            self.assertFalse(core.releases('ct2'))
            self.assertNotEqual(core.key('same', 'ct1'), core.key('same'))
            r = dict(score={'example': 1}, fns={'example': [0xE001]})
            self.assertEqual([core.judge(r, g)['score']['example'] for g in ('ct1', 'ct2', 'ct1')], [0, 2, 0])
            with self.assertRaises(ValueError):
                core.judge(core.judge(r, 'ct1'), 'ct2')
            self.assertNotEqual(runner.best_dir('ct1', 'pilot'), runner.best_dir('ct2', 'pilot'))

    def test_ct1_only(self):
        game = self.root / 'ct1-us'
        game.mkdir()
        (game / 'BASE').write_text('1000')
        (game / '1ST_READ.BIN').write_bytes(b'ab')
        with patch.object(core, 'REPO', str(self.root)):
            self.assertEqual(core.ct1_image().data, b'ab')

    def test_retained_code_is_open_in_both_games(self):
        for game in ('ct1', 'ct2'):
            tree = self.root / (game + '-us')
            (tree / 'src').mkdir(parents=True)
            (tree / 'src/test.c').write_text('/* @unit 0C010000-0C010010 +asmfunc=kept */\n')
            (tree / 'functions.txt').write_text('F 0C010004 4 kept\nF 0C010008 8 solved\n')
            with patch.object(core, 'REPO', str(self.root)):
                self.assertEqual(survey.done_ranges(game), [(0x0C010000, 0x0C010004), (0x0C010008, 0x0C010010)])

    def test_both_guards(self):
        for game in ('ct1', 'ct2'):
            name = next(iter(core.locked()['functions'][game]))
            with patch.object(sys, 'argv', ['reword', game, 'missing.c', name]):
                with self.assertRaises(core.Locked):
                    reword.main()

    def test_learn_only_from_other_functions(self):
        args = (self.log, 'ct1', 'one', 'input', 'compiler', 1, 'shape')
        h = history.History(*args)
        h.record('a', 'M_swap', 4, 2)
        h.record('b', 'M_swap', 4, 9999)
        h.record('c', 'M_swap', 4, 9998)
        self.assertEqual([json.loads(s)['result'] for s in self.log.read_text().splitlines()],
                         ['better', 'nocompile', 'lost'])
        same = history.History(*args)
        self.assertEqual(same.seen, {'a', 'b', 'c'})
        self.assertFalse(same.wins)
        other = history.History(self.log, 'ct1', 'two', 'input', 'compiler', 1, 'shape')
        self.assertGreater(len(other.weighted([reword.M_swap])), 1)
        for index in (1, 3, 4):
            changed = list(args)
            changed[index] += '-new'
            self.assertFalse(history.History(*changed).seen)
        self.assertFalse(history.History(*args, baseline=True).seen)

    def test_budget_includes_initial_compile_and_retries_skip_duplicates(self):
        (self.root / 'ct1-us/src').mkdir(parents=True)
        source = self.root / 'input.c'
        source.write_text('int example(int a)\n{\n    return a + 1;\n}\n')
        args = ['reword', 'ct1', str(source), 'example', '--history', str(self.log), '--max-compiles', '3']
        def mutate(body, n, rules, trace):
            trace.append('M_swap')
            return body + str(reword.random.randrange(10000))
        with patch.object(reword, 'ROOT', str(self.root)), patch.object(sys, 'argv', args), \
                patch.object(history, 'compiler_key', return_value='test'), \
                patch.object(reword.wordsearch, 'run', return_value=('listing', '')) as run, \
                patch.object(reword.wordsearch, 'halfwords', return_value=([0xE001], [0xE002])), \
                patch.object(reword, 'rewrite', mutate), contextlib.redirect_stdout(io.StringIO()):
            for _ in range(2):
                reword.main()
                self.assertEqual(run.call_count, 3)
                run.reset_mock()
        self.assertEqual(len({json.loads(row)['candidate'] for row in self.log.read_text().splitlines()}), 4)


class FunctionBoundaries(unittest.TestCase):
    def test_real_entry_ends_overlapping_size(self):
        with tempfile.TemporaryDirectory() as tmp, patch.object(core, 'workspace', return_value=tmp):
            Path(tmp, 'functions.txt').write_text('F 1000 12 first\nF 1006 6 second\n')
            core.functions.cache_clear()
            self.addCleanup(core.functions.cache_clear)
            self.assertEqual(core.functions('ct2')['first'], (0x1000, 6))

    def test_word_switch_tracks_case_body_and_rejects_invalid_offsets(self):
        # Two entries, no literals. The default and both cases have distinct returns.
        words = [0xE102, 0x3012, 0x890C, 0x4000, 0x6103, 0xC702, 0x001D, 0x0023,
                 0x0009, 0xFFFF, 6, 10, 0x000B, 0xE001, 0x000B, 0xE002, 0x000B, 0xE003]
        # MOVA at byte 10 uses aligned PC+4. Table starts at byte 20.
        self.assertEqual(core.flow(words), words[:9] + words[12:])
        wrong = words.copy()
        wrong[15] ^= 1
        self.assertNotEqual(core.flow(words), core.flow(wrong))
        for offset in [1, 2, 0xFFFE, 50]:
            wrong[10] = offset
            self.assertIsNone(core.flow(wrong))

    def test_partial_remains_a_draft_even_with_valid_options(self):
        import baseline
        with tempfile.TemporaryDirectory() as tmp, patch.object(core, 'workspace', return_value=tmp):
            src = Path(tmp, 'src')
            src.mkdir()
            draft = '/* Partial, not a build unit yet: 0C010000-0C010010, options +res00. */\n'
            (src / 'draft.c').write_text(draft)
            self.assertEqual(baseline.files()['draft'], draft)


if __name__ == '__main__':
    unittest.main()
