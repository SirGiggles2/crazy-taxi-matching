"""Offline claim tests. Never create issues during a test."""
import base64
import contextlib
import io
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import team


class GitHubStub:
    """Answers the calls a PR check makes. Any other call fails the test."""

    def __init__(self, files, text=None, count=None, heads=("aa", "aa"), live=None):
        self.live, self.tree = live, []
        self.files, self.text, self.heads = files, text, list(heads)
        self.count = len(files) if count is None else count
        self.read = []

    def __call__(self, path, *args):
        if path.startswith("contents/"):
            self.read.append(path)
            if self.text is None:
                raise ValueError("Not found")
            return {"encoding": "base64", "content": base64.b64encode(self.text.encode()).decode()}
        if path.startswith("compare/main..."):
            if self.live is None:
                raise ValueError("Not found")
            return {"files": self.live}
        if path.startswith("git/trees/main"):
            return {"tree": self.tree}
        if "/files" in path:
            return [self.files]
        if path.startswith("pulls/"):
            return {"head": {"sha": self.heads.pop(0)}, "changed_files": self.count}
        raise AssertionError(path)


class Claims(unittest.TestCase):
    def setUp(self):
        off = patch.object(team, "queue", return_value=None)
        off.start()
        self.addCleanup(off.stop)
        self.task = team.parse("claim ct1 0c03165c-0c0316a6")
        self.other = team.parse("claim CT1 0C030CC4-0C031BEC")

    def test_race(self):
        items = [{"number": 21, "title": "claim CT1 0C03165C-0C0316A6"},
                 {"number": 20, "title": "claim CT1 0C030CC4-0C031BEC"}]
        board = list(team.claims(items))
        team.check(self.other, board, 20)
        with self.assertRaisesRegex(ValueError, "#20"):
            team.check(self.task, board, 21)

    def test_different_games_and_adjacent(self):
        for label in ("CT2 0C03165C-0C0316A6", "CT1 0C0316A6-0C0316AA"):
            self.assertFalse(team.overlaps(self.task, team.parse("claim " + label)))

    def test_missing_or_modified(self):
        for board in ([], [(5, self.other)]):
            with self.assertRaisesRegex(ValueError, "not open"):
                team.check(self.task, board, 5)

    def test_bad_ranges(self):
        for text in ("0C010003-0C010006", "0C010006-0C010004", "0C010004-0C010004"):
            with self.assertRaises(ValueError):
                team.parse("claim CT1 " + text)

    def test_legacy(self):
        with patch.object(team, "spans", return_value={self.other[1]: self.other[2]}):
            self.assertEqual(team.parse("claim CT1 0C030CC4"), self.other)

    def test_ignore_pr(self):
        self.assertFalse(list(team.claims([{"title": "claim CT1 0C030CC4",
                                            "number": 2, "pull_request": {}}])))

    def test_already_built(self):
        with patch.object(team.team_ranges, "blocked", return_value="Already covered by a.c."):
            with self.assertRaisesRegex(ValueError, "covered"):
                team.local_check(self.task)

    def test_other_game_ambiguity(self):
        board = [{"number": 7, "title": "claim CT2 bad"}]
        self.assertEqual(list(team.claims(board, "ct1")), [])
        with self.assertRaisesRegex(ValueError, "ambiguous"):
            list(team.claims(board, "ct2"))

    def test_worker(self):
        rows = [{"number": 1, "body": "Worker `a`\n"}]
        team.verify_worker(rows, 1, "a")
        with self.assertRaisesRegex(ValueError, "Worker mismatch"):
            team.verify_worker(rows, 1, "b")
        team.verify_worker([{"number": 1, "body": "### Worker name\n\nform-a\n\n### Plan"}], 1, "form-a")

    def test_main_moved(self):
        with patch.object(team, "api", return_value={"sha": "new"}):
            with self.assertRaisesRegex(ValueError, "Upstream moved"):
                team.still_current("base")

    def test_pending_pr(self):
        file = {"filename": "ct1-us/src/ct1_0c030cc4.c", "status": "modified",
                "patch": "-/* @unit 0C030CC4-0C030CCA */\n+/* @unit 0C030CC4-0C031BEC +r13 */"}
        with patch.object(team, "api", GitHubStub([file])):
            with self.assertRaisesRegex(ValueError, "pending PR #10"):
                team.check_pulls(self.task, [{"number": 10, "pull_request": {}}])

    def test_stacked_pr_holds_only_its_own_files(self):
        old = {"filename": "ct1-us/src/a.c", "status": "added", "patch": "+/* @unit 0C030CC4-0C031BEC */"}
        own = {"filename": "ct1-us/src/b.c", "status": "added", "patch": "+/* @unit 0C020000-0C020010 */"}
        self.pull(GitHubStub([old, own], live=[own]))
        with self.assertRaisesRegex(ValueError, "Overlaps pending PR #10"):
            self.pull(GitHubStub([old, own], live=[own]), team.parse("claim CT1 0C020000-0C020010"))

    def test_file_that_is_the_same_in_main_is_free(self):
        own = {"filename": "ct1-us/src/a.c", "status": "added", "sha": "5", "patch": "+/* @unit 0C030CC4-0C031BEC */"}
        stub = GitHubStub([own], live=[own])
        stub.tree = [{"path": "ct1-us/src/a.c", "sha": "5"}]
        self.pull(stub)
        stub = GitHubStub([own], live=[own])
        stub.tree = [{"path": "ct1-us/src/a.c", "sha": "6"}]
        with self.assertRaisesRegex(ValueError, "Overlaps pending PR #10"):
            self.pull(stub)

    def test_long_live_list_uses_the_pr_list(self):
        own = {"filename": "ct1-us/src/a.c", "status": "added", "patch": "+/* @unit 0C030CC4-0C031BEC */"}
        with self.assertRaisesRegex(ValueError, "Overlaps pending PR #10"):
            self.pull(GitHubStub([own], live=[{"filename": "x", "status": "added"}] * 300))

    def test_removed_unit_is_free(self):
        file = {"filename": "ct1-us/src/ct1_0c030cc4.c", "status": "removed"}
        self.assertFalse(list(team.pending_ranges([file], None)))

    def pull(self, stub, scope=None, body="", number=None, issue_user=1, reviewed=(), issue=12):
        items = [{"number": issue, "title": "claim", "user": {"id": issue_user}},
                 {"number": 10, "pull_request": {}, "user": {"id": 1}, "body": body}]
        with patch.object(team, "api", stub):
            team.check_pulls(scope or self.task, items, number, reviewed)

    unit = "/* @unit 0C030CC4-0C031BEC */\n"

    def test_clipped_diff_reads_exact_revision(self):
        # PR 12 really did this. No patch and no blob id.
        stub = GitHubStub([{"filename": "ct1-us/src/a b.c", "status": "modified", "sha": None}], self.unit)
        with self.assertRaisesRegex(ValueError, "Overlaps pending PR #10"):
            self.pull(stub)
        self.assertEqual(stub.read, ["contents/ct1-us/src/a%20b.c?ref=aa"])

    def test_renamed_file(self):
        stub = GitHubStub([{"filename": "ct1-us/src/new.c", "status": "renamed",
                            "previous_filename": "ct1-us/src/old.c"}], self.unit)
        with self.assertRaisesRegex(ValueError, "Overlaps pending PR #10"):
            self.pull(stub)

    def test_shared_data_pool(self):
        file = {"filename": "ct1-us/src/a.c", "status": "added",
                "patch": "@@ -0,0 +1 @@\n+/* @unit 0C020000-0C020010 @data 0C031660-0C031664 */"}
        with self.assertRaisesRegex(ValueError, "Overlaps pending PR #10"):
            self.pull(GitHubStub([file]))
        self.pull(GitHubStub([file]), team.parse("claim CT2 0C03165C-0C0316A6"))
        self.pull(GitHubStub([file]), team.parse("claim CT1 0C031664-0C0316A6"))

    def test_unclear_file_holds_until_reviewed(self):
        def stub():
            return GitHubStub([{"filename": "ct1-us/src/mystery.c", "status": "added"}], "void f(void) {}")
        with self.assertRaisesRegex(ValueError, "--reviewed 10"):
            self.pull(stub())
        self.pull(stub(), reviewed=[10])
        self.pull(stub(), team.parse("claim CT2 0C03165C-0C0316A6"))

    def test_review_cannot_hide_a_known_overlap(self):
        file = {"filename": "ct1-us/src/a.c", "status": "added", "patch": "+" + self.unit}
        with self.assertRaisesRegex(ValueError, "Overlaps"):
            self.pull(GitHubStub([file]), reviewed=[10])

    def test_unclear_address_holds_only_its_row(self):
        path = "ct1-us/src/ct1_0c030cd0.c"
        with patch.object(team, "spans", return_value={0x0C030CC4: 0x0C031BEC}):
            self.assertEqual(team.guess(path), self.other)
            self.assertEqual(team.guess("ct1-us/src/ct1_0c010000.c"), team.whole("ct1"))

    def test_reference_c_is_not_a_claim(self):
        file = {"filename": "ct1-us/src/camera.c", "status": "modified"}
        with patch.object(team.team_ranges, "reference", return_value=True):
            self.pull(GitHubStub([file], "/* Camera, not built */"))
            with self.assertRaisesRegex(ValueError, "may overlap"):
                self.pull(GitHubStub([file], "/* @unit broken */"))

    def test_incomplete_or_moving_pr(self):
        for stub in (GitHubStub([], count=1), GitHubStub([], heads=("aa", "bb"))):
            with self.assertRaisesRegex(ValueError, "may overlap"):
                self.pull(stub)

    def test_review_keeps_ranges_read_before_a_change(self):
        file = {"filename": "ct1-us/src/a.c", "status": "added", "patch": "+" + self.unit}
        for stub in (GitHubStub([file], heads=("aa", "bb")), GitHubStub([file], count=9)):
            with self.assertRaisesRegex(ValueError, "Overlaps"):
                self.pull(stub, reviewed=[10])

    def test_newer_pr_cannot_block_an_earlier_claim(self):
        file = {"filename": "ct1-us/src/a.c", "status": "added", "patch": "+" + self.unit}
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.pull(GitHubStub([file]), body="Closes #9", number=7, issue=7)
        self.assertIn("newer PR #10", out.getvalue())

    def test_own_linked_draft(self):
        file = {"filename": "ct1-us/src/a.c", "status": "added", "patch": "+" + self.unit}
        self.pull(GitHubStub([file]), body="Closes #12", number=12)
        for body, user in (("Closes #121", 1), ("See #12", 1), ("Closes #12", 2)):
            with self.assertRaisesRegex(ValueError, "Overlaps"):
                self.pull(GitHubStub([file]), body=body, number=12, issue_user=user)

    def test_free_skips_held_rows(self):
        rows = [dict(game="ct1", start=lo, end=lo + 16, priority="queue", names=hex(lo))
                for lo in (0x0C030CC4, 0x0C040000, 0x0C050000)]
        items = [{"number": 3, "title": "claim CT1 0C040000-0C040002"},
                 {"number": 10, "pull_request": {}, "title": "x"}]
        out = io.StringIO()
        with patch.object(team, "live", return_value=items), \
             patch.object(team, "pull_holds", return_value=[(self.other, "")]), \
             patch.object(team.team_ranges, "candidates", return_value=rows), \
             contextlib.redirect_stdout(out):
            team.show_free("ct1", 5)
        self.assertEqual(out.getvalue().splitlines(),
                         ["1 free in CT1", "CT1 0C050000-0C050010 queue 0xc050000"])

    def test_free_explains_and_waives_unclear_prs(self):
        row = dict(game="ct1", start=0x0C050000, end=0x0C050010, priority="queue", names="f")
        for reviewed, first in (((), "PR #10 holds CT1"), ((10,), "1 free in CT1")):
            out = io.StringIO()
            with patch.object(team, "live", return_value=[{"number": 10, "pull_request": {}, "title": "x"}]), \
                 patch.object(team, "pull_holds", return_value=[(team.whole("ct1"), "Unknown.")]), \
                 patch.object(team.team_ranges, "candidates", return_value=[row]), \
                 contextlib.redirect_stdout(out):
                team.show_free("ct1", 5, reviewed)
            self.assertTrue(out.getvalue().startswith(first), out.getvalue())

    def test_recheck_after_create(self):
        mine = {"number": 8, "title": "claim CT1 0C03165C-0C0316A6", "html_url": "test"}
        rival = {"number": 7, "title": "claim CT1 0C030CC4-0C031BEC"}
        with patch.object(sys, "argv", ["team", "claim", "ct1", "0C03165C-0C0316A6", "test"]), \
             patch.object(team, "local_check"), patch.object(team, "live", side_effect=[[], [mine, rival]]), \
             patch.object(team, "api", side_effect=[{"sha": "base"}, {"sha": "base"}, mine]), \
             patch.object(team.subprocess, "check_output", side_effect=["base", b""]), \
             contextlib.redirect_stdout(io.StringIO()):
            with self.assertRaisesRegex(ValueError, "#7"):
                team.main()


if __name__ == "__main__":
    unittest.main()
