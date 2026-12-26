"""Disc-free integration tests. Exercise the real board without contacting GitHub."""
from pathlib import Path
import sys
import tempfile
import time
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import auto_worker as worker
from team_state import Board, empty


class TestWorkers(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.row = dict(game="ct1", start=0x0C010000, end=0x0C010020, lane="game",
                        kind="twin", names="example", target="ct1-us/src/result.c",
                        source="ct2-us/src/input.c")
        self.board = empty()
        self.board["main"] = "base"
        self.clock = int(time.time())
        self.server = Board(self.board, "base", self.clock, [], lambda *args: "", {})
        self.request = dict(op="claim", actor=1, worker="auto-1", run="test", id="first", **self.row)
        self.lease = self.server.attempt(self.request)["lease"]

    def test_only_one_owner(self):
        result = self.server.attempt(dict(self.request, id="second", worker="auto-2"))
        self.assertEqual(result["status"], "wait")
        worker.verify(self.lease, self.board, "base", self.clock)
        for base, now in [("other", self.clock), ("base", self.lease["expires"])]:
            with self.assertRaises(RuntimeError):
                worker.verify(self.lease, self.board, base, now)
        self.board["leases"].clear()
        with self.assertRaises(RuntimeError):
            worker.verify(self.lease, self.board, "base", self.clock)

    def test_renew_then_drop(self):
        class FakeClient:
            def board(_, age):
                return self.board

            def send(_, request):
                return self.server.attempt(dict(request, actor=1, id="renew"))
        with patch.object(worker.time, "monotonic", side_effect=[100, 100, 950, 1015]):
            check = worker.guard(FakeClient(), self.lease, "base")
            check()
            self.server.now += 850
            check()
            self.assertGreater(self.board["leases"][self.lease["version"]]["expires"], self.clock + 3600)
            self.board["leases"].clear()
            with self.assertRaises(RuntimeError):
                check()

    def test_wrong_range_and_bad_import_are_rejected(self):
        log = self.root / "port"
        ok = f"at {worker.span(self.row)}, 0 halfwords differ"
        for text, expected in [(ok, True), ("no address found for x\n" + ok, False),
                               (ok.replace("0020", "0040"), False), ("", False)]:
            log.write_text(text)
            self.assertEqual(worker.linked(log, self.row), expected)

    def test_history_does_not_multiply(self):
        for n in range(3):
            folder = self.root / str(n)
            folder.mkdir()
            offset = worker.seed_history(folder)
            self.assertEqual(offset, n * 3)
            with (folder / "tries.jsonl").open("ab") as log:
                log.write(b"{}\n")
            worker.write(folder / "result.json", dict(offset=offset, linked_bytes=32,
                         game="ct1", kind="twin", lane="game", tries=2))
        self.assertEqual(worker.record_stats(self.root)[("ct1", "twin", "game")], [96, 6])

    def test_sort_first_runs_one_search_for_the_whole_file(self):
        row = dict(self.row, kind="partial")
        target = self.root / row["target"]
        target.parent.mkdir(parents=True)
        target.write_text("/* Partial, not a build unit yet: 0C010000-0C010020, options +r01. */\nint example(void)\n{\n}\n")
        ran = []
        def run(args, *rest):
            ran.append(Path(args[1]).name)
            return 1
        with patch.object(worker, "command", side_effect=run):
            self.assertEqual(worker.attempt(self.root, self.root, row, lambda: None, 8, False, True), "no exact link")
        self.assertEqual(ran, ["port.py", "sortfirst.py"])

    def test_failed_draft_never_builds(self):
        log = self.root / "draft.err"
        log.write_text("unsure address")
        with patch.object(worker, "command", return_value=0) as run:
            self.assertEqual(worker.attempt(self.root, self.root, self.row, lambda: None, 8, True),
                             "unmapped addresses")
            run.assert_called_once()

    @unittest.skipUnless(sys.platform == "linux", "private process groups require Linux")
    def test_stall(self):
        with self.assertRaises(TimeoutError):
            worker.command([sys.executable, "-c", "import time; time.sleep(20)"],
                           self.root, self.root / "stall.log", lambda: None, 0.05)

    def test_local_review_and_resume(self):
        repo = self.root / "repo"
        repo.mkdir()
        def git(*args):
            return worker.git(*args, cwd=repo)
        git("init", "-q")
        git("config", "user.name", "Offline test")
        git("config", "user.email", "test@example.invalid")
        tree = repo / "ct1-us"
        (tree / "src").mkdir(parents=True)
        for name in ["functions.txt", "symbols.txt", "src/.keep"]:
            (tree / name).write_text("fixture")
        git("add", "ct1-us")
        git("commit", "-qm", "base")
        base = git("rev-parse", "HEAD")
        self.board["main"] = self.lease["base"] = base
        self.board["leases"][self.lease["version"]]["base"] = base
        class LocalClient:
            actor = 1
            def __init__(self):
                self.api = self
            def call(_, path):
                return {"sha": base}
            def board(_, age):
                return self.board
            def send(_, request):
                return dict(status="granted", lease=self.lease)
        def pilot(work, *args):
            (work / self.row["target"]).write_text("synthetic")
            return "review"
        folder = self.root / "state"
        folder.mkdir()
        args = worker.argparse.Namespace(budget=8, guided=False, sort_first=False)
        real_git = worker.git
        def local_git(*args, cwd=repo):
            return real_git(*args, cwd=cwd)
        with patch.object(worker, "ROOT", repo), patch.object(worker, "Client", LocalClient), \
             patch.object(worker, "git", local_git), patch.object(worker.ranges, "blocked", return_value=""), \
             patch.object(worker, "attempt", side_effect=[RuntimeError("crash")]):
            with self.assertRaisesRegex(RuntimeError, "crash"):
                worker.process(self.row, folder, args, base, "auto-1")
            with patch.object(worker, "attempt", pilot):
                self.assertEqual(worker.process(self.row, folder, args, base, "auto-1"), "review")
        self.assertEqual(git("rev-parse", "HEAD"), base)
        self.assertNotEqual(worker.read(folder / "result.json")["commit"], base)
        self.assertFalse((repo / self.row["target"]).exists())

    def test_repeat_scan_and_input_change(self):
        tree = self.root / "ct1-us"
        tree.mkdir()
        for name in ("functions.txt", "symbols.txt"):
            (tree / name).touch()
        tools = self.root / worker.TOOLS
        tools.mkdir(parents=True)
        for name in ("auto_worker.py", "port.py", "twinport.py", "reword.py", "sortfirst.py"):
            (tools / name).touch()
        source = self.root / self.row["source"]
        source.parent.mkdir(parents=True)
        source.write_text("fixture")
        job = worker.plan_id(self.root, self.row, 25, True)
        self.assertEqual(job, worker.plan_id(self.root, self.row, 25, True))
        self.assertNotEqual(job, worker.plan_id(self.root, self.row, 25, True, True))
        source.write_text("changed")
        self.assertNotEqual(job, worker.plan_id(self.root, self.row, 25, True))

    def test_unmatched_draft_releases_and_moves_on(self):
        class LocalClient:
            actor = 1
            def __init__(self):
                self.api = self
            def call(_, path):
                return {"sha": "base"}
            def board(_, age):
                return self.board
            def send(_, request):
                if request["op"] == "claim":
                    return dict(status="granted", lease=self.lease)
                return self.server.attempt(dict(request, actor=1, id="release"))
        folder = self.root / "state"
        folder.mkdir()
        args = worker.argparse.Namespace(budget=8, guided=True, sort_first=False)
        with patch.object(worker, "ROOT", self.root), patch.object(worker, "Client", LocalClient), \
             patch.object(worker, "git"), patch.object(worker.ranges, "blocked", return_value=""), \
             patch.object(worker, "attempt", return_value="no exact link"):
            self.assertEqual(worker.process(self.row, folder, args, "base", "auto-1"), "no exact link")
        self.assertFalse(self.board["leases"])
        self.assertEqual(worker.read(folder / "result.json")["linked_bytes"], 0)
