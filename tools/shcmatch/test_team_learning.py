"""Offline tests for the team learning records."""
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import team_learning as learning


class Learning(unittest.TestCase):
    def setUp(self):
        self.state = {}
        self.report = dict(op="report", id="attempt1", actor=1, run="trial-1", worker="alpha",
                           game="ct1", base="a"*40, source="b"*40, evidence="1"*64,
                           start="0C07EA8C", function="nlsndSeqRequest", compiler="SHC 5.1r03",
                           flags="-optimize=0 -size", symptom="Wrong register",
                           idea="Use a shared exit", before=3, after=0, twin="FUN_0c123456")
        self.check = dict(op="verify-finding", id="review1", actor=2, worker="beta",
                          game="ct1", base="a"*40, run="trial-2", evidence="2"*64,
                          finding="attempt1", verdict="confirm", note="Reproduced locally")

    def rejected(self, req, now=110):
        previous = json.dumps(self.state, sort_keys=True)
        with self.assertRaises(ValueError):
            learning.apply(self.state, req, now)
        self.assertEqual(previous, json.dumps(self.state, sort_keys=True))

    def test_zero_score_alone_does_not_verify(self):
        item = learning.apply(self.state, self.report, 100)
        self.assertEqual(item["status"], "reported")
        item["checks"].append({})
        self.assertEqual(learning.search(self.state, "0C07ea8c")[0]["checks"], 0)
        result = learning.apply(self.state, self.check, 110)
        self.assertEqual(result["status"], "verified")
        for term in ("FUN_0c123456", "SHC 5.1r03", "nlsndseqrequest", "-SIZE", "locally"):
            self.assertEqual(learning.search(self.state, term)[0]["checks"], 1)
        self.assertEqual(learning.search(self.state, ".*"), [])

    def test_dispute_is_sticky(self):
        learning.apply(self.state, self.report, 100)
        learning.apply(self.state, self.check, 110)
        dispute = dict(self.check, actor=3, worker="gamma", id="review2", run="trial-3",
                       evidence="3"*64, verdict="dispute", note="The second pool moved")
        self.assertEqual(learning.apply(self.state, dispute, 120)["status"], "disputed")
        confirm = dict(self.check, actor=4, worker="delta", id="review3",
                       evidence="4"*64, run="trial-4")
        self.assertEqual(learning.apply(self.state, confirm, 130)["status"], "disputed")
        self.assertEqual(learning.search(self.state, "second pool")[0]["checks"], 3)

    def test_replay_and_self_verification(self):
        self.rejected(self.check)
        learning.apply(self.state, self.report, 100)
        for changes in (dict(worker="ALPHA"), dict(run="trial-1"),
                        dict(id="attempt1"), dict(evidence="1"*64), dict(finding="unknown"),
                        dict(verdict="verified"), dict(note=""), dict(observed=111),
                        dict(observed=99)):
            with self.subTest(changes=changes):
                self.rejected(dict(self.check, **changes))
        self.rejected(self.check, 99)
        learning.apply(self.state, self.check, 110)
        self.rejected(dict(self.check, id="review2", run="trial-3", evidence="4"*64))
        self.rejected(dict(self.report, id="other", run="new-run", evidence="2"*64))

    def test_shared_account_fresh_worker(self):
        learning.apply(self.state, self.report, 100)
        check = dict(self.check, actor=self.report["actor"])
        self.assertEqual(learning.apply(self.state, check, 110)["status"], "verified")

    def test_scope(self):
        learning.apply(self.state, self.report, 100)
        for key, value in (("compiler", "SHC 5.0r32"), ("flags", "-speed"), ("game", "ct2"),
                           ("start", "0c07ea90"), ("source", "a"*40), ("base", "b"*40),
                           ("function", "other")):
            with self.subTest(key=key):
                self.rejected(dict(self.check, **{key: value}))

    def test_fields(self):
        for key, value in (("before", -1), ("after", True), ("game", []), ("actor", False),
                           ("start", "0c010001"), ("start", "0cffffff"), ("base", "HEAD"),
                           ("worker", "a\nb"), ("note", "unknown field"), ("evidence", "x"*64),
                           ("flags", None), ("idea", "x"*321), ("op", "approve")):
            with self.subTest(key=key):
                self.rejected(dict(self.report, **{key: value}))
        self.rejected(["bad"])
        self.rejected(self.report, True)

    def test_handoff(self):
        handoff = dict(self.report, op="handoff", after=5)
        self.rejected(handoff)
        learning.apply(self.state, dict(handoff, next="Try a different compiler"), 100)
        self.assertEqual(learning.search(self.state, "different compiler")[0]["op"], "handoff")

    def test_round_trip_and_untrusted_data(self):
        learning.apply(self.state, self.report, 100)
        learning.apply(self.state, self.check, 110)
        lines = learning.export_jsonl(self.state)
        view = learning.import_jsonl(lines)
        self.assertEqual(learning.summaries(view), learning.summaries(self.state))
        self.assertEqual(learning.export_jsonl(view), lines)
        with self.assertRaises(ValueError):
            learning.apply(view, dict(self.report, run="new", id="other", evidence="e"*64), 120)
        for invalid in ("{}", "{", "[]", lines+lines, lines.splitlines()[1],
                        '{"actor":1,' + lines[1:],
                        json.dumps(dict(self.report, status="verified", at=100))):
            with self.assertRaisesRegex(ValueError, "Line"):
                learning.import_jsonl(invalid)


if __name__ == "__main__":
    unittest.main()
