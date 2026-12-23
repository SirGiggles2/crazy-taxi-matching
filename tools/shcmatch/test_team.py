"""Offline claim tests. Never create issues during a test."""
import contextlib
import io
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import team


class Claims(unittest.TestCase):
    def setUp(self):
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
        with patch.object(team, "units", return_value=[("a.c", *self.other[1:], None)]):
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

    def test_main_moved(self):
        with patch.object(team, "api", return_value={"sha": "new"}):
            with self.assertRaisesRegex(ValueError, "Upstream moved"):
                team.still_current("base")

    def test_pending_pr(self):
        file = {"filename": "ct1-us/src/ct1_0c030cc4.c", "status": "modified",
                "patch": "-/* @unit 0C030CC4-0C030CCA */\n+/* @unit 0C030CC4-0C031BEC +r13 */"}
        with patch.object(team, "api", return_value=[[file]]):
            with self.assertRaisesRegex(ValueError, "pending PR #10"):
                team.check_pulls(self.task, [{"number": 10, "pull_request": {}}])

    def test_removed_unit_is_free(self):
        file = {"filename": "ct1-us/src/ct1_0c030cc4.c", "status": "removed"}
        self.assertFalse(list(team.pending_ranges([file])))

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
