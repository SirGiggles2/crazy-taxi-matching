#!/usr/bin/env python3
"""Offline tests of the whole queue against a fake GitHub and a fake clock. No network."""
import base64
from copy import deepcopy
from datetime import datetime, timezone
import io
import json
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path
import random
import subprocess
import sys
import tempfile
import threading
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import team
import team_client
import team_dispatch
from team_github import GitHub, Gone, INBOX, REF
from team_state import Board, clean_summary, conflict, empty, scope

START = 0x0C020000
MINUTE = 60


def tasks(count, game="ct1"):
    return [dict(game=game, start=START + i * 16, end=START + i * 16 + 16) for i in range(count)]


def ask(i, **fields):
    return dict(dict(worker=f"w{i}", run=f"r{i}", id=f"q{i}", op="next", game="both"), **fields)


def failed():
    return subprocess.CalledProcessError(1, "gh")


class FakeGitHub(GitHub):
    """Issues, PRs and one branch. Unknown calls fail the test."""

    def __init__(self):
        self.now, self.actor, self.main = 1700000000, 1, "a" * 40
        self.issues, self.pulls, self.comments, self.commits = {}, {}, [], []
        self.said, self.slip, self.gone = [], set(), set()
        self.trees, self.calls, self.remaining, self.crash = {}, 0, 1000, None
        self.number, self.left, self.budget = 0, 400, 400

    def iso(self):
        return datetime.fromtimestamp(self.now, timezone.utc).isoformat().replace("+00:00", "Z")

    def issue(self, title, body="", actor=1):
        self.number += 1
        self.issues[self.number] = dict(number=self.number, title=title, body=body, state="open",
                                        user={"id": actor, "login": f"u{actor}"}, updated_at=self.iso())
        return self.number

    def pull(self, header, actor=1, body="", path="ct1-us/src/x.c", files=None, head=None):
        self.number += 1
        files = files or [dict(filename=path, status="added", patch="@@ -0,0 +1 @@\n+" + header)]
        self.pulls[self.number] = dict(number=self.number, title="PR", body=body, user={"id": actor},
                                       head={"sha": head or f"{self.number:040x}"}, state="open",
                                       changed_files=len(files), files=files)
        return self.number

    def board(self):
        return self.trees[self.commits[-1]["tree"]] if self.commits else empty()

    def call(self, path, method="GET", data=None, raw=False):
        self.calls += 1
        self.left -= 1
        if self.left < 0:
            raise ValueError("Request budget reached.")
        if path in self.gone:
            raise Gone(path)
        if self.crash and self.crash(path, method):
            raise failed()
        path, _, query = path.partition("?")
        part = path.split("/")
        if path == "/user":
            return {"id": self.actor}
        if path == "/rate_limit":
            return {"resources": {"core": {"remaining": self.remaining}}}
        if path == "commits/main":
            return {"sha": self.main}
        if path == "git/matching-refs/heads/" + REF:
            return [{"ref": "refs/heads/" + REF, "object": {"sha": self.commits[-1]["sha"]}}] if self.commits else []
        if path == "contents/board.json" and raw:
            return deepcopy(self.board())
        if path == "git/trees":
            self.trees[f"t{len(self.trees)}"] = json.loads(data["tree"][0]["content"])
            return {"sha": f"t{len(self.trees) - 1}"}
        if path == "git/commits":
            self.made = dict(sha=f"c{self.calls}", tree=data["tree"], parents=data["parents"])
            return self.made
        if part[:2] == ["git", "refs"]:
            tip = [self.commits[-1]["sha"]] if self.commits else []
            if self.made["parents"] != tip or data.get("force"):
                raise failed()
            self.commits.append(self.made)
            return {}
        if path == "issues" and method == "POST":
            return deepcopy(self.issues[self.issue(data["title"], data["body"], self.actor)])
        if path == "issues":
            rows = [r for r in self.issues.values() if r["state"] == "open" and r["number"] not in self.slip]
            page = int(query.rsplit("page=", 1)[1])
            return deepcopy(rows[(page - 1) * 100:page * 100])
        if part[0] == "issues":
            row = self.issues[int(part[1])]
            if part[-1] == "comments" and method == "GET":
                rows = [dict(user={"id": a}, created_at=t) for m, a, t in self.said if m == row["number"]]
                page = int(query.rsplit("page=", 1)[1])
                return rows[(page - 1) * 100:page * 100]
            if part[-1] == "comments":
                self.comments.append((row["number"], data["body"]))
            elif method == "PATCH":
                row.update(data)
            else:
                return deepcopy(row)
            row["updated_at"] = self.iso()
            return {}
        if path == "pulls":
            rows = [r for r in self.pulls.values() if r["state"] == "open" and r["number"] not in self.slip]
            page = int(query.rsplit("page=", 1)[1])
            return deepcopy(rows[(page - 1) * 100:page * 100])
        if path == "git/trees/main":
            return {"tree": []}
        if part[0] == "compare":
            head = path.split("...", 1)[1]
            row = next(r for r in self.pulls.values() if r["head"]["sha"] == head)
            return {"files": deepcopy(row.get("live", row["files"])[:300])}
        if part[0] == "pulls":
            row = self.pulls[int(part[1])]
            page = int(query.rsplit("page=", 1)[1]) if query else 1
            return deepcopy(row["files"][(page - 1) * 100:page * 100] if part[-1] == "files" else row)
        raise AssertionError((method, path, query))


class Queue(unittest.TestCase):
    def setUp(self):
        self.hub, self.free, self.blocked = FakeGitHub(), tasks(5), lambda root, *area: ""
        for mock in (patch.object(team_dispatch.team_ranges, "candidates", side_effect=lambda _: self.free),
                     patch.object(team_dispatch.team_ranges, "blocked", side_effect=lambda *a: self.blocked(*a)),
                     patch.object(team_dispatch.team_ranges, "reference", return_value=False),
                     patch("time.time", side_effect=lambda: self.hub.now)):
            mock.start()
            self.addCleanup(mock.stop)

    def run_queue(self, minutes=0, **options):
        self.hub.now += minutes * MINUTE
        self.hub.left = self.hub.budget   # each run starts with a new budget
        with redirect_stdout(io.StringIO()):
            self.assertTrue(team_dispatch.cycle(self.hub, options.pop("paused", False), self.hub.main, **options))
        self.no_overlap()
        return self.hub.board()

    def no_overlap(self):
        held = [scope(x) for x in self.hub.board()["leases"].values()]
        self.assertFalse([1 for i, a in enumerate(held) for b in held[i + 1:] if conflict(a, b)])

    def mail(self, *requests, actor=1):
        return self.hub.issue(INBOX + str(self.hub.number), json.dumps(list(requests)), actor)

    def answer(self, i, actor=1):
        return self.hub.board()["replies"][f"{actor}:q{i}"]["result"]

    def lease(self, i=0, actor=1, **fields):
        self.mail(ask(i, **fields), actor=actor)
        self.run_queue()
        return self.answer(i, actor)["lease"]

    def follow(self, lease, op, i, **fields):
        self.mail(dict(ask(i, op=op), worker=lease["worker"], run=lease["run"], version=lease["version"],
                       **fields), actor=lease["actor"])

    def human(self, area="CT1 0C020000-0C020010", actor=1, body=""):
        return self.hub.issue("claim " + area, body, actor)

    # One owner

    def test_same_range_has_one_winner(self):
        for i in range(6):
            self.mail(ask(i, op="claim", **self.free[0]), actor=i + 1)
        self.run_queue()
        got = [self.answer(i, i + 1)["status"] for i in range(6)]
        self.assertEqual(sorted(got), ["granted"] + ["wait"] * 5)

    def test_nested_adjacent_and_other_game(self):
        def claim(i, game, lo, hi):
            self.mail(ask(i, op="claim", game=game, start=START + lo, end=START + hi), actor=i + 1)
        for i, row in enumerate((("ct1", 0, 64), ("ct1", 16, 20), ("ct1", 64, 80), ("ct2", 16, 20))):
            claim(i, *row)
        self.run_queue()
        self.assertEqual([self.answer(i, i + 1)["status"] for i in range(4)],
                         ["granted", "wait", "granted", "granted"])

    def test_replay_grants_nothing_extra(self):
        lease = self.lease()
        self.mail(ask(0))
        self.run_queue()
        self.assertEqual(self.answer(0)["lease"], lease)
        self.assertEqual(len(self.hub.board()["leases"]), 1)

    def test_two_coordinators(self):
        """The slower one must reread and see the first one's grant."""
        self.lease()
        self.mail(ask(1, op="claim", **self.free[1]), actor=2)
        parent, state = team_dispatch.load(self.hub)
        self.run_queue()
        with self.assertRaises(subprocess.CalledProcessError):
            team_dispatch.persist(self.hub, parent, state)
        self.assertEqual(len(self.hub.board()["leases"]), 2)

    def test_lost_race_reports_false(self):
        self.lease()
        self.mail(ask(1), actor=2)
        real, saved = team_dispatch.persist, []

        def rival(api, parent, state):
            if not saved:
                saved.append(real(api, parent, dict(self.hub.board(), main="rival")))
            return real(api, parent, state)
        with patch.object(team_dispatch, "persist", side_effect=rival):
            self.assertFalse(team_dispatch.cycle(self.hub, False, self.hub.main))
        self.run_queue()
        self.assertEqual(self.answer(1, 2)["status"], "granted")

    def test_actor_comes_from_github(self):
        self.mail(ask(0, actor=99, issue=7, version="x"), actor=2)
        self.run_queue()
        item, = self.hub.board()["leases"].values()
        self.assertEqual((item["actor"], "issue" in item), (2, False))

    def test_bad_mail_is_ignored(self):
        for body in ("", "{}", "nope", "[" * 5000, "[1, null]", json.dumps([ask(0)] * 33),
                     json.dumps([ask(0, worker="../x")]), json.dumps([dict(ask(0), pad="x" * 5000)])):
            self.hub.issue(INBOX + "bad", body)
        self.mail(ask(1, op="claim", game="ct1", start="0", end=None), ask(2, op="nope"), ask(3, game=[]), ask(4))
        self.run_queue()
        self.assertEqual([self.answer(i)["status"] for i in range(1, 5)], ["error"] * 3 + ["granted"])

    # Expiry at 15, 60 and 2880 minutes

    def test_agent_expiry_and_late_return(self):
        lease = self.lease()
        self.follow(lease, "renew", 1)
        self.run_queue(15)
        self.run_queue(59)
        self.assertIn(lease["version"], self.hub.board()["leases"])
        self.run_queue(1)
        self.assertFalse(self.hub.board()["leases"])
        new = self.lease(2, actor=2, op="claim", **self.free[0])
        for i, op in enumerate(("renew", "release", "submit"), 10):
            self.follow(lease, op, i, pr=1)
        self.run_queue()
        self.assertEqual([self.answer(i)["status"] for i in (10, 11, 12)], ["error"] * 3)
        self.assertEqual(list(self.hub.board()["leases"]), [new["version"]])

    def test_human_issue_lives_48_hours(self):
        n = self.human()
        self.run_queue()
        self.assertIn("Reserved CT1 0C020000-0C020010", self.hub.comments[-1][1])
        self.run_queue(2000)
        self.hub.said.append((n, 1, self.hub.iso()))
        self.hub.now += 100 * MINUTE
        self.hub.said.append((n, 2, self.hub.iso()))   # a stranger cannot extend it
        self.hub.issues[n]["updated_at"] = self.hub.iso()
        self.hub.now -= 100 * MINUTE
        self.run_queue(2879)
        self.assertEqual(len(self.hub.board()["leases"]), 1)
        self.run_queue(1)
        self.assertFalse(self.hub.board()["leases"])
        self.assertEqual(self.hub.issues[n]["state"], "closed")
        self.run_queue()
        self.assertEqual(len(self.hub.comments), 2)

    def test_human_and_agent_never_share(self):
        self.lease(op="claim", **self.free[0])
        n = self.human(actor=2)
        self.run_queue()
        self.assertIn("Not reserved. Taken by worker w0", self.hub.comments[-1][1])
        self.assertEqual(self.hub.issues[n]["state"], "closed")

    def test_human_issue_edits(self):
        n = self.human()
        self.run_queue()
        self.hub.now += MINUTE
        self.hub.issues[n].update(title="claim CT1 0C020010-0C020020", updated_at=self.hub.iso())
        self.run_queue()
        self.assertEqual([x["start"] for x in self.hub.board()["leases"].values()], [START + 16])
        self.hub.issues[n]["state"] = "closed"
        self.run_queue(1)
        self.assertFalse(self.hub.board()["leases"])
        self.human("CT1 START-END")
        self.run_queue()
        self.assertIn("two US hex", self.hub.comments[-1][1])

    def test_late_mail(self):
        lease = self.lease()
        self.follow(lease, "renew", 1)
        self.mail(ask(2), actor=2)
        board = self.run_queue(40)
        self.assertEqual(self.answer(1)["status"], "granted")
        self.assertNotIn("2:q2", board["replies"])

    # Pull requests

    unit = "/* @unit 0C020000-0C020010 */"

    def test_submitted_work_stays_reserved(self):
        lease = self.lease()
        n = self.hub.pull(self.unit)
        self.follow(lease, "submit", 1, pr=n)
        self.run_queue()
        self.run_queue(9000)
        self.assertIn(lease["version"], self.hub.board()["leases"])
        self.hub.slip.add(n)   # lost between two pages, but still open
        self.assertIn(lease["version"], self.run_queue()["leases"])
        self.hub.pulls[n]["state"] = "closed"
        self.assertFalse(self.run_queue()["leases"])

    def test_strangers_pr_cannot_evict_or_submit(self):
        lease = self.lease()
        n = self.hub.pull(self.unit, actor=2)
        self.follow(lease, "renew", 1)
        self.follow(lease, "submit", 2, pr=n)
        self.run_queue(30)
        self.assertEqual([self.answer(i)["status"] for i in (1, 2)], ["granted", "error"])

    def test_human_pr_links_by_closes(self):
        n = self.human()
        self.run_queue()
        self.hub.pull(self.unit, body=f"Closes #{n}")
        self.run_queue(5000)
        item, = self.hub.board()["leases"].values()
        self.assertIn("pr", item)

    def test_unclaimed_pr_blocks_and_can_be_adopted(self):
        n = self.hub.pull(self.unit)
        self.mail(ask(0, op="claim", **self.free[0]), actor=2)
        self.mail(ask(1, op="claim", pr=n, **self.free[0]), actor=2)
        self.mail(ask(2, op="claim", pr=n, **self.free[0]), actor=1)
        self.run_queue()
        self.assertEqual([self.answer(0, 2)["status"], self.answer(1, 2)["status"], self.answer(2)["status"]],
                         ["wait", "error", "granted"])

    def test_unclear_pr_holds_until_reviewed_at_that_head(self):
        n = self.hub.pull("void f(void) {}", actor=2)
        self.hub.call, real = (lambda path, *a, **k: {"encoding": "base64", "content": "aW50IHg7"}      # no unit header
                               if path.startswith("contents/ct1") else real(path, *a, **k)), self.hub.call
        self.lease_wait(0)
        self.run_queue(reviewed=[f"{n}@{'f' * 40}", f"{n}@", str(n)])
        self.lease_wait(1)
        head = self.hub.pulls[n]["head"]["sha"]
        self.mail(ask(2, op="claim", **self.free[0]))
        self.run_queue(reviewed=[f"{n}@{head}"])
        self.assertEqual(self.answer(2)["status"], "granted")

    def lease_wait(self, i):
        self.mail(ask(i, op="claim", **self.free[0]))
        self.run_queue()
        self.assertIn("unclear ranges", self.answer(i)["reason"])

    def test_passing_read_error_heals(self):
        self.hub.pull("void f(void) {}", path="ct1-us/src/late.c")
        self.hub.crash = lambda path, method: path.startswith("pulls/")
        self.lease_wait(0)
        self.hub.crash = None
        self.hub.pulls[1]["files"] = [dict(filename="README.md", status="modified")]
        self.run_queue(61)
        self.mail(ask(1, op="claim", **self.free[0]))
        self.run_queue()
        self.assertEqual(self.answer(1)["status"], "granted")

    def test_huge_and_many_prs_do_not_stop_renewals(self):
        lease = self.lease()
        clipped = [dict(filename=f"ct1-us/src/f{i}.c", status="added") for i in range(2999)]
        self.hub.pull("", actor=2, files=clipped)
        for i in range(12):
            self.hub.pull(f"/* @unit {START + 4096 + i * 16:08X}-{START + 4112 + i * 16:08X} */", actor=2)
        self.follow(lease, "renew", 1)
        self.hub.crash = lambda path, method: path.startswith("contents/ct1")
        before = self.hub.calls
        self.run_queue(20)
        self.assertEqual(self.answer(1)["status"], "granted")
        self.assertLess(self.hub.calls - before, 100)
        self.run_queue(1)
        self.run_queue(1)
        self.run_queue(1)
        self.assertTrue(all(pr["read"] for pr in self.hub.board()["holds"].values()))

    # Hostile input

    def test_junk_issues_drain(self):
        lease = self.lease()
        for _ in range(220):
            self.human("CT1 START-END", actor=9)
        self.follow(lease, "renew", 1)
        for _ in range(11):
            self.run_queue(1)
        self.assertEqual(self.answer(1)["status"], "granted")
        self.assertEqual(len(self.hub.comments), 220)
        self.assertEqual(len({n for n, _ in self.hub.comments}), 220)
        self.assertFalse(self.hub.board()["notices"])

    def test_file_system_error_is_unclear(self):
        self.hub.pull("", files=[dict(filename="ct1-us/src/" + "a" * 300 + ".c", status="added", patch="+int x;")])
        self.hub.crash = lambda path, method: path.startswith("contents/ct1")
        self.lease_wait(0)
        self.hub.crash = None
        self.hub.pull("int y;", path="ct1-us/src/b.c")
        self.hub.call, real = (lambda path, *a, **k: {"encoding": "base64", "content": "aW50IHg7"}
                               if path.startswith("contents/ct1") else real(path, *a, **k)), self.hub.call
        with patch.object(team_dispatch.team_ranges, "reference", side_effect=OSError(36, "File name too long")):
            self.run_queue(61)
        self.assertTrue(all(pr["unclear"] for pr in self.hub.board()["holds"].values()))

    def test_stacked_pr_lets_go_after_the_other_lands(self):
        n = self.hub.pull(f"/* @unit {START:08X}-{START + 16:08X} */", actor=3)
        self.assertEqual(len(self.run_queue()["holds"][str(n)]["ranges"]), 1)
        self.hub.pulls[n]["live"] = []                  # the same bytes are in main now
        self.assertEqual(len(self.run_queue(60)["holds"][str(n)]["ranges"]), 1)
        self.assertEqual(self.run_queue(360)["holds"][str(n)]["ranges"], [])

    def test_failed_reread_keeps_the_ranges(self):
        n = self.hub.pull(f"/* @unit {START:08X}-{START + 16:08X} */", actor=3)
        mark = [f"{n}@{n:040x}"]
        for reviewed in ([], mark):
            held = self.run_queue(361, reviewed=reviewed)["holds"][str(n)]["ranges"]
            self.assertEqual(len(held), 1)
            self.hub.crash = lambda path, method: path.startswith(("pulls/", "compare/"))
            pr = self.run_queue(361, reviewed=reviewed)["holds"][str(n)]
            self.hub.crash = None
            self.assertEqual((pr["ranges"], pr["unclear"]), (held, []))

    def test_one_failed_call_keeps_the_ranges(self):
        own = [dict(filename="ct1-us/src/x.c", status="added", patch=f"+/* @unit {START:08X}-{START + 16:08X} */")]
        n = self.hub.pull("", actor=3, files=own + [dict(filename=f"docs/{i}.md", status="added") for i in range(400)])
        self.hub.pulls[n]["live"] = own
        for reviewed in ([], [f"{n}@{n:040x}"]):
            for part in ("compare/", "git/trees/main"):
                held = self.run_queue(361, reviewed=reviewed)["holds"][str(n)]["ranges"]
                self.assertEqual(len(held), 1)
                self.hub.crash = lambda path, method: path.startswith(part)
                pr = self.run_queue(361, reviewed=reviewed)["holds"][str(n)]
                self.hub.crash = None
                self.assertEqual((pr["ranges"], pr["unclear"]), (held, []), part)

    def test_marked_pr_keeps_ranges_when_a_file_read_fails(self):
        n = self.hub.pull("", actor=3, files=[
            dict(filename="ct1-us/src/x.c", status="added", patch=f"+/* @unit {START:08X}-{START + 16:08X} */"),
            dict(filename="ct1-us/src/y.c", status="added")])                # no patch: GitHub clipped it
        text = f"/* @unit {START + 32:08X}-{START + 48:08X} */"
        good, real = {"encoding": "base64", "content": base64.b64encode(text.encode()).decode()}, self.hub.call
        for error in (failed(), Gone("x"), ValueError("cut off")):
            self.hub.call = lambda path, *a, **k: good if path.startswith("contents/ct1") else real(path, *a, **k)
            held = self.run_queue(361, reviewed=[f"{n}@{n:040x}"])["holds"][str(n)]["ranges"]
            self.assertEqual(len(held), 2)

            def call(path, *a, **k):
                if path.startswith("contents/ct1"):
                    raise error
                return real(path, *a, **k)
            self.hub.call = call
            pr = self.run_queue(361, reviewed=[f"{n}@{n:040x}"])["holds"][str(n)]
            self.assertEqual((pr["ranges"], pr["unclear"]), (held, []), repr(error))

    def test_mark_does_not_clear_a_failed_first_read(self):
        n = self.hub.pull(f"/* @unit {START:08X}-{START + 16:08X} */", actor=3)
        self.hub.crash = lambda path, method: path.startswith(("pulls/", "compare/"))
        pr = self.run_queue(reviewed=[f"{n}@{n:040x}"])["holds"][str(n)]
        self.assertTrue(pr["unclear"])
        self.hub.crash = None
        pr = self.run_queue(61, reviewed=[f"{n}@{n:040x}"])["holds"][str(n)]
        self.assertEqual((len(pr["ranges"]), pr["unclear"]), (1, []))

    def test_big_stale_list_with_a_short_live_one(self):
        own = [dict(filename="ct1-us/src/x.c", status="added", patch=f"+/* @unit {START:08X}-{START + 16:08X} */")]
        n = self.hub.pull("", actor=3, files=own + [dict(filename=f"docs/{i}.md", status="added") for i in range(400)])
        self.hub.pulls[n]["live"] = own
        pr = self.run_queue()["holds"][str(n)]
        self.assertEqual((len(pr["ranges"]), pr["unclear"]), (1, []))

    def test_pushes_cannot_burn_requests_or_starve_others(self):
        lease = self.lease()
        big = [dict(filename=f"docs/{i}.md", status="added") for i in range(2999)]
        noisy = [self.hub.pull("", actor=9, files=big) for _ in range(6)]
        quiet = self.hub.pull(f"/* @unit {START + 4096:08X}-{START + 4112:08X} */", actor=3)
        before = self.hub.calls
        for minute in range(60):
            for n in noisy:
                self.hub.pulls[n]["head"] = {"sha": f"{minute:020x}{n:020x}"}
            self.run_queue(1)
            if minute == 0:
                self.assertTrue(self.hub.board()["holds"][str(quiet)]["read"])
            if minute == 30:
                self.follow(lease, "renew", 1)
        self.assertLess(self.hub.calls - before, 1000)
        self.assertEqual(self.answer(1)["status"], "granted")

    def test_unread_pr_leaves_people_waiting(self):
        for _ in range(9):
            self.hub.pull("", actor=9, files=[dict(filename="README.md", status="modified")])
        n = self.human()
        self.run_queue()
        self.assertEqual((self.hub.issues[n]["state"], self.hub.comments), ("open", []))
        self.run_queue(1)
        self.run_queue(1)
        self.assertIn("Reserved", self.hub.comments[0][1])

    def test_low_requests_skip_pr_reads(self):
        self.hub.pull(self.unit)
        self.hub.remaining = 399
        self.assertEqual(self.run_queue()["holds"]["1"]["read"], 0)

    def test_size_limits(self):
        def claim(i, start, size):
            self.mail(ask(i, op="claim", game="ct1", start=START + start, end=START + start + size))
        claim(0, 0, 16386)
        for i in range(1, 14):
            claim(i, 16384 * i, 16384)
        self.run_queue()
        self.assertEqual([self.answer(i)["status"] for i in range(14)], ["error"] + ["granted"] * 12 + ["wait"])

    def test_issue_claim_is_released_by_its_issue(self):
        n = self.human()
        self.run_queue()
        item, = self.hub.board()["leases"].values()
        self.follow(item, "release", 1)
        self.run_queue()
        self.assertIn(f"Close issue #{n}", self.answer(1)["reason"])
        self.hub.slip.add(n)
        self.assertEqual(len(self.run_queue()["leases"]), 1)

    def test_deleted_items_free_their_range(self):
        n = self.human()
        lease = self.lease(op="claim", **self.free[1])
        p = self.hub.pull("/* @unit 0C020010-0C020020 */")
        self.follow(lease, "submit", 1, pr=p)
        self.assertEqual(len(self.run_queue()["leases"]), 2)
        self.hub.slip |= {n, p}
        self.hub.crash = lambda path, method: path in (f"issues/{n}", f"pulls/{p}")
        self.assertEqual(len(self.run_queue(3000)["leases"]), 2)   # an error is not an answer
        self.hub.gone |= {f"issues/{n}", f"pulls/{p}"}
        self.assertEqual(len(self.run_queue()["leases"]), 0)

    def test_many_prs_closing_together(self):
        for i in range(120):
            self.hub.pull("", files=[dict(filename="README.md", status="modified")])
        self.run_queue()
        self.hub.budget = 100
        for row in self.hub.pulls.values():
            row["state"] = "closed"
        sizes = [len(self.run_queue(1)["holds"]) for _ in range(3)]
        self.assertEqual(sizes, [70, 20, 0])

    def test_one_clock_per_run(self):
        n = self.human()
        self.run_queue()
        self.hub.said.append((n, 1, self.hub.iso()))
        real = team_dispatch.read_pulls

        def slow(*args):
            self.hub.now += 2 * MINUTE
            return real(*args)
        self.hub.now += 2879 * MINUTE
        with patch.object(team_dispatch, "read_pulls", side_effect=slow):
            self.run_queue()
        self.assertEqual(self.hub.issues[n]["state"], "open")

    def test_comment_flood_does_not_extend_or_hide(self):
        n = self.human()
        self.run_queue()
        self.hub.said = [(n, 2, self.hub.iso())] * 500
        self.run_queue(2881)
        self.assertEqual(self.hub.issues[n]["state"], "closed")
        m = self.human("CT1 0C020040-0C020050")
        self.run_queue()
        self.hub.said = [(m, 2, self.hub.iso())] * 500 + [(m, 1, self.hub.iso())]
        self.hub.now += 60 * MINUTE
        self.hub.said[-1] = (m, 1, self.hub.iso())
        self.run_queue(2821)
        self.assertEqual(self.hub.issues[m]["state"], "open")

    def test_submit_right_after_a_push_waits(self):
        lease = self.lease()
        n = self.hub.pull("", files=[dict(filename="README.md", status="modified")])
        self.run_queue()
        self.hub.pulls[n].update(head={"sha": "e" * 40}, files=[
            dict(filename="ct1-us/src/x.c", status="added", patch="+" + self.unit)])
        self.follow(lease, "submit", 1, pr=n)
        self.run_queue(1)
        self.assertEqual(self.answer(1)["status"], "wait")
        self.follow(lease, "submit", 2, pr=n)
        self.run_queue(9)
        self.assertEqual(self.answer(2)["status"], "submitted")

    def test_submit_before_the_pr_is_read_waits(self):
        lease = self.lease()
        self.hub.remaining = 300   # too low to read new PRs
        self.follow(lease, "submit", 1, pr=self.hub.pull(self.unit))
        self.run_queue()
        self.assertEqual(self.answer(1)["status"], "wait")

    def test_gh_never_reads_our_input(self):
        api = GitHub.__new__(GitHub)
        api.gh, api.left = "gh", 9
        with patch("subprocess.run", return_value=subprocess.CompletedProcess([], 0, b"{}", b"")) as run:
            api.call("issues/1")
        self.assertEqual(run.call_args.kwargs["input"], b"")
        with patch.object(team.shutil, "which", return_value="gh"), \
             patch.object(team.subprocess, "check_output", return_value=b"{}") as out:
            team.api("issues")
        self.assertEqual(out.call_args.kwargs["stdin"], subprocess.DEVNULL)

    def test_gh_errors(self):
        api = GitHub.__new__(GitHub)
        api.gh, api.left = "gh", 9
        for text, kind in (("gh: Not Found (HTTP 404)", Gone), ("gh: Gone (HTTP 410)", Gone),
                           ("gh: Bad gateway (HTTP 502)", subprocess.CalledProcessError)):
            result = subprocess.CompletedProcess([], 1, b"", text.encode())
            with patch("subprocess.run", return_value=result), redirect_stderr(io.StringIO()), \
                 self.assertRaises(kind):
                api.call("issues/1")

    # Trouble

    def test_crash_between_save_and_reply(self):
        self.human()
        self.hub.crash = lambda path, method: path.endswith("/comments")
        self.run_queue()
        self.assertEqual(len(self.hub.board()["leases"]), 1)
        self.assertFalse(self.hub.comments)
        self.hub.crash = None
        self.run_queue(1)
        self.run_queue(1)
        self.assertEqual(len(self.hub.comments), 1)
        self.assertEqual(len(self.hub.board()["leases"]), 1)

    def test_failed_save_grants_nothing(self):
        self.mail(ask(0))
        self.hub.crash = lambda path, method: path.startswith("git/refs")
        with self.assertRaises(subprocess.CalledProcessError):
            self.run_queue()
        self.assertFalse(self.hub.commits)
        self.hub.crash = None
        self.run_queue()
        self.assertEqual(self.answer(0)["status"], "granted")

    def test_pause_keeps_owners_and_stops_grants(self):
        lease = self.lease()
        n = self.human("CT1 0C020040-0C020050")
        self.follow(lease, "renew", 1)
        self.mail(ask(2), actor=2)
        self.run_queue(5, paused=True)
        self.assertEqual((self.answer(1)["status"], self.answer(2, 2)["status"]), ("granted", "wait"))
        self.assertEqual(self.hub.issues[n]["state"], "open")
        self.run_queue()
        self.assertEqual(len(self.hub.board()["leases"]), 2)

    def test_low_rate_limit(self):
        lease = self.lease()
        self.follow(lease, "renew", 1)
        self.mail(ask(2), actor=2)
        self.hub.remaining = 200
        self.run_queue(5)
        self.assertEqual((self.answer(1)["status"], self.answer(2, 2)["status"]), ("granted", "wait"))
        self.hub.remaining = 20
        with self.assertRaisesRegex(ValueError, "nearly used up"):
            self.run_queue()

    def test_main_moves(self):
        lease = self.lease()
        with self.assertRaisesRegex(ValueError, "Main moved"):
            team_dispatch.cycle(self.hub, False, "b" * 40)
        self.blocked = lambda root, *area: "Already covered by x.c."
        self.follow(lease, "renew", 1)
        self.run_queue()
        self.assertIn("Main changed", self.answer(1)["reason"])

    def test_maintainer_release(self):
        n = self.human()
        self.run_queue()
        version, = self.hub.board()["leases"]
        self.run_queue(release=(version, "stuck"))
        self.assertFalse(self.hub.board()["leases"])
        self.assertEqual(self.hub.board()["history"][-1]["reason"], "maintainer: stuck")
        self.assertEqual(self.hub.issues[n]["state"], "closed")
        with self.assertRaisesRegex(ValueError, "No such"):
            self.run_queue(release=("gone", "x"))

    def test_quiet_run_writes_nothing(self):
        self.lease()
        saved = len(self.hub.commits)
        self.run_queue(1)
        self.assertEqual(len(self.hub.commits), saved)

    def test_release_cools_down_and_hides_private_text(self):
        lease = self.lease()
        self.follow(lease, "release", 1, summary="log is in /home/me/x")
        self.follow(lease, "release", 2, summary="Tried both orders")
        self.mail(ask(3))
        self.run_queue()
        self.run_queue()
        self.assertEqual([self.answer(i)["status"] for i in (1, 2)], ["error", "released"])
        self.assertEqual(self.answer(3)["lease"]["start"], START + 16)
        for text in ("C:\\games", "https://x", "de ad be ef 00 11", "a\nb", "x" * 301):
            with self.assertRaises(ValueError):
                clean_summary(text)

    def test_off_switches(self):
        for env in ({}, {"TAXI_QUEUE": "on"}, {"TAXI_QUEUE": "on", "GITHUB_REPOSITORY": "fork/x"}):
            with patch.dict(team_dispatch.os.environ, env, clear=True), self.assertRaises(SystemExit):
                team_dispatch.main()

    # Client

    def client(self, actor=1, home=None):
        self.hub.actor = actor
        if not home:
            temp = tempfile.TemporaryDirectory()
            self.addCleanup(temp.cleanup)
            home = temp.name
        return team_client.Client(self.hub, home)

    def talk(self, client, request, on_poll=None):
        def sleep(seconds):
            self.hub.now += seconds
            (on_poll or self.run_queue)()
        with patch("time.sleep", side_effect=sleep), \
             patch("time.monotonic", side_effect=lambda: self.hub.now), redirect_stderr(io.StringIO()):
            return client.send(request)

    def test_client_round_trip(self):
        self.run_queue()
        client = self.client()
        got = self.talk(client, dict(ask(0), id=None))
        self.assertEqual(got["status"], "granted")
        with self.assertRaisesRegex(ValueError, "already owns"):
            self.talk(client, ask(0))
        done = self.talk(client, dict(op="release", worker="w0", run="r0", version=got["lease"]["version"]))
        self.assertEqual(done["status"], "released")
        self.assertEqual(sum(r["title"].startswith(INBOX) for r in self.hub.issues.values()), 1)

    def test_client_without_answer_owns_nothing(self):
        self.run_queue()
        client = self.client()
        with self.assertRaisesRegex(ValueError, "do not own"):
            self.talk(client, ask(0), lambda: None)

    def test_client_takes_back_an_abandoned_request(self):
        self.run_queue()
        client = self.client()

        def crash(polls):
            def step():
                polls.append(1)
                if len(polls) == 2:
                    raise KeyboardInterrupt
            return step

        def abandon(request):
            with patch("time.sleep", side_effect=lambda s: (setattr(self.hub, "now", self.hub.now + s), self.run_queue())), \
                 patch("time.monotonic", side_effect=lambda: self.hub.now), redirect_stderr(io.StringIO()):
                client.abandon(request)
        # Never sent: the file goes away. Sent: it may still be granted, so wait and release it.
        team_client.write(client.home / "request-x.json", dict(data=dict(ask(1), actor=1), created=self.hub.now))
        abandon(ask(1))
        self.assertFalse(list(client.home.glob("request-*.json")))
        with self.assertRaises(KeyboardInterrupt):
            self.talk(client, ask(0), crash([]))
        self.assertFalse(self.hub.board()["leases"])
        abandon(ask(0))
        self.assertFalse(self.hub.board()["leases"])
        self.assertEqual([h["worker"] for h in self.hub.board()["history"]], ["w0"])
        # gh timed out after GitHub took the request.
        real = client.publish

        def late(items):
            real(items)
            raise OSError("timed out")
        with patch.object(client, "publish", late), self.assertRaises(OSError):
            self.talk(client, ask(2), lambda: None)
        abandon(ask(2))
        self.assertFalse(self.hub.board()["leases"])
        self.assertEqual([h["worker"] for h in self.hub.board()["history"]], ["w0", "w2"])

    def test_client_mailbox_recovery(self):
        self.run_queue()
        client = self.client()
        team_client.write(client.home / "mailbox.json", {"title": INBOX + "lost"})
        n = self.hub.issue(INBOX + "lost", "[]")
        client.publish([dict(ask(0), actor=1)])
        self.assertNotIn("actor", json.loads(self.hub.issues[n]["body"])[0])
        self.hub.issues[n]["state"] = "closed"
        client.publish([ask(1)])
        self.assertEqual(json.loads(self.hub.issues[n + 1]["body"])[0]["id"], "q1")
        self.hub.gone.add(f"issues/{n + 1}")
        client.publish([ask(3)])
        n += 1
        self.hub.issues[n + 1]["user"]["id"] = 5
        with self.assertRaisesRegex(ValueError, "not ours"):
            client.publish([ask(2)])

    def test_lock_excludes_other_processes(self):
        with tempfile.TemporaryDirectory() as folder:
            path, order = Path(folder) / "lock", []

            def other():
                with team_client.locked(path):
                    order.append("second")
            with team_client.locked(path):
                thread = threading.Thread(target=other)
                thread.start()
                thread.join(0.3)
                order.append("first")
            thread.join(5)
            self.assertEqual(order, ["first", "second"])

    # Load

    def load(self, workers, per_machine=10):
        """Every worker asks, renews four times in an hour, then a tenth go silent."""
        self.free = tasks(workers + 5)
        order = list(range(workers))
        random.Random(7).shuffle(order)
        groups = [order[i:i + per_machine] for i in range(0, workers, per_machine)]
        for group in groups:
            self.mail(*[ask(i) for i in group], actor=1 + group[0] % 40 + 1000 * groups.index(group))
        self.run_queue()
        leases = {x["worker"]: x for x in self.hub.board()["leases"].values()}
        self.assertEqual(len(leases), workers)
        start, runs = self.hub.calls, 0
        for tick in range(4):
            self.hub.now += 15 * MINUTE
            for k, group in enumerate(groups):
                box = self.hub.issues[k + 1]
                box["body"] = json.dumps([dict(op="renew", id=f"t{tick}-{i}", worker=f"w{i}", run=f"r{i}",
                                               version=leases[f"w{i}"]["version"]) for i in group if i % 10])
                box["updated_at"] = self.hub.iso()
                if k % 5 == 4 or group is groups[-1]:   # events arrive in bursts
                    self.run_queue()
                    runs += 1
        alive = {x["worker"] for x in self.hub.board()["leases"].values()}
        self.assertEqual(alive, {f"w{i}" for i in order if i % 10})
        return self.hub.calls - start, runs, len(json.dumps(self.hub.board()))

    def test_load(self):
        for workers in (2, 20, 100, 300):
            with self.subTest(workers=workers):
                self.hub = FakeGitHub()
                calls, runs, size = self.load(workers)
                print(f"{workers} workers: {runs} runs, {calls} coordinator calls an hour, board {size // 1024} KiB",
                      file=sys.stderr)
                self.assertLess(calls, 1000)


if __name__ == "__main__":
    unittest.main()
