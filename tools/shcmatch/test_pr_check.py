"""Synthetic PR fixtures. No SDK, GitHub, game files or prior checkout required."""
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import pr_check as check

REPORT = """| Crazy Taxi 1 (1,468,208 bytes) | 16 | 0.0% |
| Crazy Taxi 2 (1,452,148 bytes) | 16 | 0.0% |
| Both | 32 | 0.0% |
"""


class PullRequest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.base = {"README.md": REPORT, check.LOCK: json.dumps({
            "files": {"exam": ["src/frozen.c"]}, "functions": {"ct1": {"locked": {}, "unmapped": {}}, "ct2": {}}
        })}
        for game in ("ct1", "ct2"):
            self.base[game + "-us/functions.txt"] = "F 0c010010 0 locked\nF 0c010020 4 open\n"
            self.base[game + "-us/src/first.c"] = "/* @unit 0C010000-0C010010 */\n"
        for path, text in self.base.items():
            self.write(path, text)

    def write(self, path, text):
        file = self.root / path
        file.parent.mkdir(exist_ok=True, parents=True)
        file.write_text(text, encoding="utf8")

    def add(self, text, path="ct1-us/src/next.c"):
        self.write(path, text)
        return check.inspect(self.root, {path: "A"}, self.base.__getitem__)

    def test_adjacent_and_unchanged_counts(self):
        self.assertEqual([], check.inspect(self.root, {}, self.base.__getitem__))
        self.assertIn("unchanged README", self.add("; @unit 0C010010-0C010020", "ct2-us/src/n.src")[0])

    def test_locked_data_and_zero_size_boundaries(self):
        with self.assertRaisesRegex(ValueError, "locked benchmark"):
            self.add("/* @unit 0C010020-0C010024 @data 0C01001E-0C010020 */")

    def test_unmapped_lock_rejected(self):
        with self.assertRaisesRegex(ValueError, "unmapped locked"):
            self.add("/* @unit 0C010020-0C010024 */\nvoid unmapped(void) {}")

    def test_moved_lock_rejected(self):
        path = "ct1-us/functions.txt"
        self.write(path, self.base[path].replace("locked", "replacement"))
        with self.assertRaisesRegex(ValueError, "locked function boundaries"):
            check.inspect(self.root, {path: "M"}, self.base.__getitem__)

    def test_protected_files(self):
        for path in (check.LOCK, "ct2-us/src/frozen.c"):
            with self.assertRaisesRegex(ValueError, "benchmark"):
                check.inspect(self.root, {path: "D"}, self.base.__getitem__)

    def test_invalid_overlaps_and_unsupported_headers(self):
        for head in ("/* @unit 0C01000C-0C010010 */", "/* partial 0C010002-0C010004 */",
                     "/* @unit 0C010021-0C010028 */", "/* no source range */"):
            with self.subTest(head=head), self.assertRaises(ValueError):
                self.add(head)

    def test_changed_drafts_overlap(self):
        paths = ["ct2-us/src/a.c", "ct2-us/src/b.c"]
        for path in paths:
            self.write(path, "/* partial 0C010020-0C010030 */")
        with self.assertRaisesRegex(ValueError, "Overlapping claims"):
            check.inspect(self.root, dict.fromkeys(paths, "A"), self.base.__getitem__)

    def test_inconsistent_report(self):
        for report in (REPORT.replace("32", "99"), REPORT.replace("0.0%", "8.4%"),
                       REPORT.replace("16", "19").replace("32", "38")):
            self.write("README.md", report)
            with self.assertRaisesRegex(ValueError, "README"):
                check.inspect(self.root, {"README.md": "M"}, self.base.__getitem__)


if __name__ == "__main__":
    unittest.main()
