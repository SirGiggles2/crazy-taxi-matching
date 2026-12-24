#!/usr/bin/env python3
"""Offline tests of the worker loop with real processes, a throwaway git repo and a fake coordinator."""
import contextlib
from contextlib import redirect_stdout
import io
import json
import os
from pathlib import Path
import signal
import subprocess
import sys
import tempfile
import threading
import time
import unittest
import uuid
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import team
import team_worker as worker
from team_client import Refused

START = 0x0C020000
AGENT = """
import json, os, sys, time
from pathlib import Path
task = json.loads(Path(os.environ["TEAM_INPUT"]).read_text())
assert "GH_TOKEN" not in os.environ and os.environ["TAXI_CT1"] == "game"
"""
DONE = 'Path(os.environ["TEAM_RESULT"]).write_text(json.dumps(%s))\n'


class Coordinator:
    """Answers like the real one. `script` maps an operation to answers, used in order."""

    def __init__(self, base, **script):
        self.base, self.script, self.log = base, script, []

    def send(self, req):
        op = req["op"]
        self.log.append((op, req.get("pr") or req.get("summary")))
        answers = self.script.get(op)
        answer = answers.pop(0) if answers else None
        if isinstance(answer, BaseException):
            raise answer
        if answer:
            return answer
        if op == "next":
            n = sum(o == "next" for o, _ in self.log)
            self.item = dict(worker=req["worker"], run=req["run"], version=f"{uuid.uuid4().hex[:23]}{n}", game="ct1", base=self.base,
                             start=START, end=START + 16, expires=time.time() + 3600)
            return dict(status="granted", lease=self.item)
        assert req["run"] == self.item["run"] and req["version"] == self.item["version"]
        return dict(status=dict(renew="granted", release="released", submit="submitted")[op])

    def board(self):
        return dict(history=[dict(game="ct1", start=START + 8, end=START + 32, reason="Tried a union"),
                             dict(game="ct2", start=START, end=START + 32, reason="Other game")])

    def abandon(self, req):
        self.log.append(("abandon", None))

    def ops(self):
        return [op for op, _ in self.log]


@unittest.skipUnless(hasattr(os, "killpg"), "the worker loop needs Linux")
class Loop(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        up = self.root / "upstream"
        (up / "ct1-us").mkdir(parents=True)
        (up / "ct1-us/functions.txt").write_text("F 0c01fff0 8 before\nF 0c020000 0 one\nD 0c020004 4 data\nF 0c02000c 40 two\nF 0c020010 4 after\n")
        (up / ".gitignore").write_text("*.BIN\n")

        def git(*args):
            return subprocess.check_output(["git", "-c", "user.name=t", "-c", "user.email=t@example.com",
                                            *args], cwd=up, text=True).strip()
        git("init", "-q", "-b", "main")
        git("add", ".")
        git("commit", "-q", "-m", "base")
        self.base = git("rev-parse", "HEAD")
        git("commit", "-q", "--allow-empty", "-m", "main moved on")
        for name, value in dict(HOME=self.root / "home", UPSTREAM=up.as_uri(), POLL=0.02, GRACE=0.3).items():
            mock = patch.object(worker, name, value)
            mock.start()
            self.addCleanup(mock.stop)

    def go(self, code, jobs=1, hub=None, minutes=5, **script):
        hub = hub or Coordinator(self.base, **script)
        with patch.dict(os.environ, GH_TOKEN="private", TAXI_CT1="game"), redirect_stdout(io.StringIO()) as out:
            try:
                worker.run("w1", "ct1", jobs, minutes, [sys.executable, "-c", AGENT + code], hub)
            finally:
                self.out = out.getvalue()
        return hub

    def states(self):
        return [json.loads(p.read_text())["status"] for p in sorted(self.root.rglob("checkpoint.json"))]

    def test_two_jobs_and_saved_work(self):
        hub = self.go('Path("ct1-us/new.c").write_bytes(b"/* \\x83 */\\n"); Path("ct1-us/X.BIN").write_text("game")\n'
                      + DONE % 'dict(pr=7, summary="both match") if task["version"].endswith("1") else dict(summary="stuck")', 2)
        self.assertEqual(hub.log, [("next", None), ("submit", 7), ("next", None), ("release", "stuck")])
        self.assertEqual(sorted(self.states()), ["released", "submitted"])
        patches = [p.read_bytes() for p in self.root.rglob("work.patch")]
        self.assertEqual(len(patches), 2)
        self.assertTrue(all(b"new.c" in p and b"X.BIN" not in p for p in patches))
        self.assertFalse(list(self.root.rglob("worktree/ct1-us")))

    def test_findings_in_input(self):
        hub = Coordinator(self.base)
        row = dict(id="a", game="ct1", start="0c020000", base=self.base, at=1, checks=[], idea="nested tests")
        with patch.object(hub, "board", return_value=dict(findings={"a": row})):
            self.go('assert task["findings"][0]["idea"] == "nested tests"\n' + DONE % 'dict(summary="x")', hub=hub)

    def test_input(self):
        self.go('Path(os.environ["SHCWORK"], "seen.json").write_text(json.dumps(task))\n' + DONE % 'dict(summary="x")')
        task = json.loads(next(self.root.rglob("seen.json")).read_text())
        self.assertEqual((task["functions"], task["earlier"]), (["one", "two"], ["Tried a union"]))
        self.assertEqual((task["start"], task["end"]), ("0C020000", "0C020010"))

    def test_failures_release_and_stop(self):
        for code, why in (("sys.exit(3)", "status 3"), ("", "TEAM_RESULT"),
                          (DONE % 'dict(summary="see /home/me/x")', "summary"),
                          (DONE % 'dict(summary="x", pr=True)', "positive"),
                          (DONE % 'dict(summary="x", merge=1)', "TEAM_RESULT needs")):
            with self.subTest(why=why), self.assertRaisesRegex(ValueError, why):
                hub = Coordinator(self.base)
                try:
                    self.go(code, 5, hub)
                finally:
                    self.assertEqual(hub.log, [("next", None), ("release", None)])
        self.assertEqual(set(self.states()), {"stopped and released"})
        self.assertTrue(list(self.root.rglob("worktree/ct1-us")))   # unfinished work stays

    def alive(self, name):
        pid = int(next(self.root.rglob(name)).read_text())
        state = Path(f"/proc/{pid}/stat")
        return state.exists() and state.read_text().rsplit(")", 1)[1].split()[0] != "Z"

    child = ('import subprocess, signal\nsignal.signal(signal.SIGTERM, signal.SIG_IGN)\n'
             'c = subprocess.Popen([sys.executable, "-c", "import signal,time; signal.signal(signal.SIGTERM, signal.SIG_IGN); time.sleep(60)"])\n'
             'Path(os.environ["SHCWORK"], "pid").write_text(str(c.pid))\ntime.sleep(%s)\n')

    def test_refused_check_in_kills_everything(self):
        with patch.object(worker, "RENEW", 0.6), patch.object(worker, "GRACE", 0.3), \
             self.assertRaisesRegex(ValueError, "Claim lost: Expired"):
            hub = Coordinator(self.base, renew=[Refused("Expired or different assignment")])
            try:
                self.go(self.child % 60, 1, hub)
            finally:
                self.assertEqual(hub.ops(), ["next", "renew"])   # never release what is not ours
        self.assertFalse(self.alive("pid"))

    def test_child_in_its_own_session_is_stopped(self):
        for end in ("time.sleep(60)", DONE % 'dict(summary="x")'):
            code = self.child.replace("import signal,time;", "import os,signal,time;").replace(
                '"])', '"], start_new_session=True)') % 0 + end
            with patch.object(worker, "GRACE", 0.3), contextlib.suppress(ValueError):
                self.go(code, minutes=0.02 if "sleep(60)" in end else 5)
            self.assertFalse(self.alive("pid"))

    def test_impatient_stop_still_kills_everything(self):
        # A shell starts background jobs with Ctrl-C ignored. Test the normal case.
        self.addCleanup(signal.signal, signal.SIGINT, signal.signal(signal.SIGINT, signal.default_int_handler))
        for sig in (signal.SIGHUP, signal.SIGINT):
            timers = [threading.Timer(t, os.kill, (os.getpid(), sig)) for t in (1, 1.2, 1.4)]
            for t in timers:
                t.start()
            hub = Coordinator(self.base)
            with patch.object(worker, "GRACE", 1), self.assertRaises(KeyboardInterrupt):
                self.go(self.child % 60, 1, hub)
            self.assertEqual(hub.ops(), ["next", "release"])
            self.assertFalse(self.alive("pid"))

    def test_lost_terminal_does_not_stop_the_clean_up(self):
        with patch("builtins.print", side_effect=BrokenPipeError):
            hub = self.go(DONE % 'dict(summary="x")')
        self.assertEqual(hub.ops(), ["next", "release"])

    def test_no_handover_after_a_lost_claim(self):
        lease = worker.Lease(dict(worker="w", run="r", version="v"), worker.clock(), Coordinator(self.base).send)
        lease.lost = "Expired"
        for data in (dict(summary="x"), dict(summary="x", pr=1)):
            with self.assertRaisesRegex(ValueError, "Claim lost"):
                worker.hand_over(lease, data)

    def test_full_disk_gives_the_range_back(self):
        hub = Coordinator(self.base)
        with patch.object(worker, "save", side_effect=OSError("No space")), self.assertRaisesRegex(OSError, "No space"):
            self.go("", 1, hub)
        self.assertEqual(hub.ops(), ["next", "release"])

    def test_second_signal_does_not_cancel_giving_back(self):
        twice = lambda: [os.kill(os.getpid(), signal.SIGHUP) for _ in range(2)]

        class Impatient(Coordinator):
            def send(self, req):
                if req["op"] == "release":
                    twice()
                return super().send(req)

            def abandon(self, req):
                twice()
                super().abandon(req)
        hub = Impatient(self.base)
        with self.assertRaisesRegex(ValueError, "status 3"):
            self.go("sys.exit(3)", hub=hub)
        self.assertEqual(hub.ops(), ["next", "release"])
        hub = Impatient(self.base, next=[KeyboardInterrupt()])
        with self.assertRaises(KeyboardInterrupt):
            self.go("", hub=hub)
        self.assertEqual(hub.ops(), ["next", "abandon"])

    def test_full_disk_after_the_work_still_hands_over(self):
        real = worker.save

        def save(path, value):
            if value.get("summary"):
                raise OSError("No space")
            real(path, value)
        with patch.object(worker, "save", save):
            hub = self.go(DONE % 'dict(summary="x")')
        self.assertEqual(hub.ops(), ["next", "release"])

    def test_unanswered_next_is_taken_back_and_retried(self):
        now = [0]
        hub = Coordinator(self.base, next=[ValueError("No answer")] * 9)
        with patch.object(worker, "clock", lambda: now[0]), \
             patch.object(worker.time, "sleep", lambda s: now.__setitem__(0, now[0] + 30)), \
             self.assertRaisesRegex(ValueError, "No answer"):
            self.go("", minutes=600, hub=hub)
        self.assertEqual(hub.ops(), ["next", "abandon"] * 6)
        hub = Coordinator(self.base, next=[KeyboardInterrupt()])
        with self.assertRaises(KeyboardInterrupt):
            self.go("", hub=hub)
        self.assertEqual(hub.ops(), ["next", "abandon"])

    def test_work_a_patch_cannot_hold_is_kept(self):
        git = 'import subprocess\ng = lambda *a: subprocess.check_call(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", *a])\n'
        write = 'Path("ct1-us/new.c").write_text("work")\n'
        for code, kept in ((write + 'g("add", "."); g("commit", "-qm", "x"); g("checkout", "-q", "HEAD~1")\n', True),
                           ('g("init", "-q", "inner"); Path("inner/a").write_text("work")\n'
                            'g("-C", "inner", "add", "."); g("-C", "inner", "commit", "-qm", "x")\n', True),
                           (write + 'g("checkout", "-qb", "mine"); g("add", "."); g("commit", "-qm", "x")\n', False)):
            with self.subTest(code=code):
                before = set(self.root.rglob("worktree/ct1-us"))
                self.go(git + code + DONE % 'dict(summary="x")')
                self.assertEqual(len(set(self.root.rglob("worktree/ct1-us")) - before), kept, self.out)
        self.assertTrue(any(b"new.c" in p.read_bytes() for p in self.root.rglob("work.patch")))

    def test_own_diff_tool_does_not_empty_the_patch(self):
        home = self.root / "person"
        home.mkdir()
        (home / ".gitconfig").write_text("[diff]\n\texternal = /bin/true\n[color]\n\tdiff = always\n")
        with patch.dict(os.environ, HOME=str(home)):
            self.go('Path("ct1-us/new.c").write_text("work")\n' + DONE % 'dict(summary="x")')
        self.assertIn(b"\n+work", next(self.root.rglob("work.patch")).read_bytes())

    def test_leftover_child_is_stopped(self):
        self.go(self.child % 0 + DONE % 'dict(summary="x")')
        time.sleep(0.1)
        self.assertFalse(self.alive("pid"))

    def test_agent_runs_during_check_in_and_silence_is_retried(self):
        class Slow(Coordinator):
            def send(self, req):
                if req["op"] == "renew":
                    time.sleep(0.4)
                return super().send(req)
        hub = Slow(self.base, renew=[ValueError("No answer"), OSError("offline")])
        with patch.object(worker, "RENEW", 0.1), patch.object(worker, "RETRY", 0.1):
            self.go('a = time.time()\nfor _ in range(100): time.sleep(0.02)\nassert time.time() - a < 3.5\n'
                    + DONE % 'dict(summary="x")', 1, hub)
        self.assertGreaterEqual(hub.ops().count("renew"), 3)
        self.assertIn("release", hub.ops())
        self.assertEqual(self.states(), ["released"])

    def test_stops_before_the_claim_ends(self):
        hub = Coordinator(self.base, renew=[OSError("offline")] * 99)
        with patch.object(worker, "AGENT", 2), patch.object(worker, "MARGIN", 1), \
             patch.object(worker, "RENEW", 0.2), patch.object(worker, "RETRY", 0.1), \
             self.assertRaisesRegex(ValueError, "No confirmed check-in"):
            self.go("time.sleep(60)", 1, hub)
        self.assertNotIn("release", hub.ops())

    def test_time_limit_and_interrupt(self):
        with self.assertRaisesRegex(ValueError, "Time is up"):
            self.go("time.sleep(60)", minutes=0.02)
        timer = threading.Timer(1, os.kill, (os.getpid(), signal.SIGTERM))
        timer.start()
        with self.assertRaises(KeyboardInterrupt):
            self.go("time.sleep(60)")
        self.assertEqual(set(self.states()), {"stopped and released"})

    def test_submit_waits_and_never_releases_after_silence(self):
        code = DONE % 'dict(pr=7, summary="x")'
        with patch.object(worker, "SUBMIT_WAIT", 0.05):
            hub = self.go(code, submit=[dict(status="wait", reason="That PR is new")] * 2)
        self.assertEqual(hub.ops(), ["next"] + ["submit"] * 3)
        hub = Coordinator(self.base, submit=[ValueError("No answer")])
        with self.assertRaisesRegex(ValueError, "No answer"):
            self.go(code, 1, hub)
        self.assertEqual(hub.ops(), ["next", "submit"])

    def test_empty_queue_backs_off_and_pauses(self):
        sleeps, now = [], [0]
        hub = Coordinator(self.base, next=[dict(status="wait", reason="no available range")] * 99)

        def sleep(seconds):
            now[0] += 30
            sleeps.append(now[0])
        with patch.object(worker, "clock", lambda: now[0]), patch.object(worker.time, "sleep", sleep):
            self.go("", minutes=60, hub=hub)
            self.assertEqual(hub.ops().count("next"), 7)   # 0, 1, 3, 7, 15, 30 and 45 minutes
            hub.log.clear()

            def paused(seconds):
                now[0] += 30
                worker.pause("w1")
            with patch.object(worker.time, "sleep", paused):
                self.go("", minutes=600, hub=hub)
        self.assertEqual(hub.ops(), ["next"])
        for name in ("../x", "nobody"):
            with self.assertRaises(ValueError):
                worker.pause(name)

    def test_unreadable_board_gives_the_range_back(self):
        hub = Coordinator(self.base)
        with patch.object(hub, "board", side_effect=OSError("offline")), self.assertRaises(OSError):
            self.go("", 1, hub)
        self.assertEqual(hub.ops(), ["next", "release"])

    def test_one_loop_per_name(self):
        home = self.root / "home/w1"
        home.mkdir(parents=True)
        with worker.only_one(home), self.assertRaisesRegex(ValueError, "already running"):
            self.go("")

    def test_program_is_required(self):
        for command in ([], ["no-such-program"]):
            with self.assertRaisesRegex(ValueError, "program"):
                worker.run("w1", "ct1", 1, 1, command, None)

    def test_command_line(self):
        line = "team.py run jake-01 --game ct1 --max-jobs 5 --max-minutes 240 -- agent.sh claude -p --game x -- y"
        with patch.object(sys, "argv", line.split()), patch.object(team, "queue", return_value=True), \
             patch.object(team, "Client"), patch.object(team, "GitHub"), patch.object(worker, "run") as run:
            team.main()
        self.assertEqual(run.call_args.args[:5], ("jake-01", "ct1", 5, 240, "agent.sh claude -p --game x -- y".split()))

    def test_agent_script(self):
        script = Path(worker.__file__).with_name("agent.sh")
        tree = self.root / "tree"
        tree.mkdir()
        (tree / "start.sh").write_text('echo "setup $*"\n')
        (self.root / "in.json").write_text('{"start": "0C020000"}')
        env = dict(PATH=os.environ["PATH"], TEAM_INPUT=str(self.root / "in.json"), TEAM_RESULT="r", SHCWORK="s",
                   TAXI_CT1="/games/one two.BIN")
        out = subprocess.run([script, "cat"], cwd=tree, env=env, capture_output=True, text=True)
        self.assertTrue(out.stdout.startswith("setup /games/one two.BIN\nYou are one worker"), out)
        self.assertTrue(out.stdout.rstrip().endswith('{"start": "0C020000"}'))
        del env["TAXI_CT1"]
        self.assertEqual(subprocess.run([script, "cat"], cwd=tree, env=env, capture_output=True).returncode, 2)


if __name__ == "__main__":
    unittest.main()
