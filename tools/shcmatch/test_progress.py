"""Offline fixtures for merged progress. No game images, git changes or GitHub calls."""
import sys
import tempfile
import unittest
import contextlib
import io
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import progress as p


class ProgressTest(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.values = {"ct1": 321, "ct2": 999}

    def test_conflicting_categories_missing_ranges_and_data(self):
        folder = self.root / "docs/findings"
        folder.mkdir(parents=True)
        (folder / "shared-code.tsv").write_text(
            "scope\tct1_addr\tct1_size\ngame\t10\t8\nsdk\t14\t8\nsdk\t14\t8\n", encoding="utf8")
        ranges = [("a", 16, 32, (40, 44))]
        self.assertEqual(p.categories(self.root, "ct1", ranges), dict(game=4, sdk=4, unknown=12))
        with self.assertRaises(ValueError):
            p.categories(self.root, "ct1", ranges + [("b", 17, 18, None)])

    def test_repeated_refresh_preserves_notes(self):
        path = self.root / "HANDOFF.md"
        original = b"# My notes\r\n## Live status (read this)\r\n\r\nPreserve me!\r\n"
        path.write_bytes(original)
        for sha in ("abc", "abc", "def"):
            p.save(path, p.edit(path, lambda text: p.handoff(text, sha, "2026-12-21", self.values)))
        data = path.read_bytes()
        self.assertTrue(data.endswith(b"\r\nPreserve me!\r\n"))
        self.assertEqual(data.count(b"Verified main"), 1)
        self.assertNotIn(b"abc", data)
        self.assertIn(b"def", data)
        self.assertNotIn(b"\n", data.replace(b"\r\n", b""))
        with self.assertRaises(ValueError):
            p.handoff("<!-- matching-progress -->", "a", "day", self.values)

    def test_readme_changes_one_table_only(self):
        before = "note\n" + p.totals_table(dict(ct1=1, ct2=3)) + "\nAlready taken CT1"
        after = p.readme(before, self.values)
        self.assertEqual(after, "note\n" + p.totals_table(self.values) + "\nAlready taken CT1")
        self.assertEqual(p.readme(after, self.values), after)
        with self.assertRaises(ValueError):
            p.readme(before + "\n" + before, self.values)

    def test_same_day_revisions_unknown_gaps_and_negative_delta(self):
        entries = {}

        def record(sha, day, n):
            return p.history_report(entries, sha, f"2026-12-{day}", {"ct1": {"sdk": n}, "ct2": {"game": 10}})

        record("a", 21, 10)
        record("b", 21, 20)
        record("b", 21, 20)
        with self.assertRaises(ValueError):
            record("b", 21, 19)
        report = record("c", 22, 18)
        self.assertIn("2026-12-22 | -2 | +0", report)
        self.assertIn("2026-12-25 | unknown | unknown", record("d", 25, 21))
        self.assertEqual(len(entries), 4)

    def test_claims_skip_expired_but_keep_submissions_and_pr_holds(self):
        base = dict(game="ct1", start=10, end=20, expires=0)
        leases = {"a": dict(base, worker="expired"), "b": dict(base, worker="submitted", pr=4)}
        items = [dict(number=4, pull_request={}), dict(number=5, title="claim CT1 0C010010-0C010020")]
        with patch.object(p.team, "queue", return_value={"leases": leases}), \
             patch.object(p.team, "live", return_value=items), \
             patch.object(p.team, "pull_holds", return_value=[(("ct1", 10, 20), "missing")]):
            self.assertEqual([who for _, who in p.active_claims()], ["submitted", "issue #5", "PR #4 unresolved"])

    def test_failed_build_cannot_publish(self):
        image = self.root / "dummy"
        image.touch()
        args = ["progress.py", str(image), str(image), "--write", "--history", str(self.root / "history.json")]
        with patch.object(sys, "argv", args), patch.object(p, "git", side_effect=["abcd", "0"]), \
             patch.object(p, "build", side_effect=ValueError("mismatch")), patch.object(p, "save") as save:
            with self.assertRaisesRegex(ValueError, "mismatch"):
                p.main()
            save.assert_not_called()

    def test_two_publishes_and_moving_main(self):
        image = self.root / "dummy"
        image.touch()
        readme = self.root / "README.md"
        readme.write_text(p.totals_table(self.values))
        history = self.root / "history.json"
        args = ["progress.py", str(image), str(image), "--write", "--history", str(history)]
        counts = {"ct1": {"sdk": 5}, "ct2": {"game": 7}}
        rows = [dict(game="ct1", start=16, end=24, priority="ready")]
        revisions = ["a", "0", "a", "", "", "a", "0", "", "a", "", "", "b", "1", "", "c",
                     "b", "1", "", "b", "ct1-us/src/new.c"]
        with patch.object(sys, "argv", args), patch.object(p, "ROOT", self.root), \
             patch.object(p, "git", side_effect=revisions), patch.object(p, "build", return_value=counts), \
             patch.object(p.team_ranges, "candidates", return_value=rows), contextlib.redirect_stdout(io.StringIO()):
            p.main()
            initial = history.read_bytes()
            p.main()
            with self.assertRaisesRegex(ValueError, "main changed"):
                p.main()
            with self.assertRaisesRegex(ValueError, "differ from verified main"):
                p.main()
        self.assertEqual(history.read_bytes(), initial)
        self.assertEqual(readme.read_text(), p.totals_table(dict(ct1=5, ct2=7)))
        view = (self.root / "docs/findings/open-queue.tsv").read_text()
        self.assertIn("ct1\t00000010\t00000018\tready", view)


if __name__ == "__main__":
    unittest.main()
