"""Offline range fixtures. No live checkout or GitHub requests."""
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import team_ranges as ranges


class Checkout(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.addCleanup(ranges.clear_cache)
        self.root = Path(tmp.name)
        self.write("README.md", "Already taken: 0C010090 in Crazy Taxi 1; 0C010010-0C010020 in CT2.")
        self.write("tools/shcmatch/learn/benchmark.json",
                   json.dumps({"functions": {"ct1": {"held": {}, "missing": {}}, "ct2": {}}}))
        for game in ("ct1", "ct2"):
            self.write(f"{game}-us/functions.txt", "F 0c010070 4 held\nF 0c010074 0 next\n")
            self.write(f"{game}-us/src/partial.c", "/* Partial, not a build unit yet: 0C010010-0C010020 */")
            self.write(f"docs/findings/{game}-queue.tsv",
                       "start\tend\tnames\ttwin_names\n"
                       "0C010010\t0C010020\tplain\t-\n"
                       "0C010020\t0C010030\ttwin\tunknown\n"
                       "0C010030\t0C010040\tport\tdonor\n"
                       "0C010040\t0C010050\tstale\t-\n"
                       "0C010060\t0C010070\tdata\t-\n"
                       "0C010070\t0C010074\theld\t-\n"
                       "0C010080\t0C010090\topen missing\t-\n"
                       "0C010090\t0C0100A0\treserved\t-\n")
        self.write("ct1-us/src/sdk/a.c", "/* @unit 0C010044-0C010050 @data 0C010060-0C010064 "
                   "@ddata 0C0100A0-0C0100B0 @bdata 0C0100C0-0C0100D0 */")
        self.write("ct2-us/src/donor.c", "/* @unit 0C010100-0C010120 */")
        self.write("docs/findings/shared-code.tsv",
                   "class\tct1_addr\tct1_name\tct2_addr\tct2_name\n"
                   "moved\t0C010034\tport\t0C010104\tdonor\n")

    def write(self, path, text):
        file = self.root / path
        file.parent.mkdir(exist_ok=True, parents=True)
        file.write_text(text, encoding="utf8")

    def test_priority_and_exclusions(self):
        rows = ranges.candidates(self.root)
        self.assertEqual([r["names"] for r in rows if r["game"] == "ct1"], ["port", "twin", "plain"])
        self.assertEqual(rows[0]["ready"], "donor")
        self.assertEqual(rows[0]["start"], 0x0C010030)
        self.assertTrue(all(r["game"] == "ct2" for r in rows[3:]))
        self.assertNotIn("plain", [r["names"] for r in rows[3:]])

    def test_kept_functions_stay_open_unless_locked(self):
        self.write("ct1-us/functions.txt", "F 0c010100 8 one\nF 0c010108 8 two\nF 0c010110 8 held\nF 0c010118 8 four\n")
        self.write("ct1-us/src/kept.c", "/* @unit 0C010100-0C010120 +asmfunc=two,held -size */")
        at = lambda a, b: ranges.blocked(self.root, "ct1", ranges.BASE + a, ranges.BASE + b)
        self.assertIn("covered", at(0x100, 0x108))
        self.assertEqual("", at(0x108, 0x110))
        self.assertTrue(at(0x110, 0x118))
        self.assertIn("covered", at(0x118, 0x120))

    def test_half_open_claims_and_data(self):
        for address in [0x44, 0x60, 0xA0, 0xC0]:
            start = ranges.BASE + address
            self.assertIn("covered", ranges.blocked(self.root, "ct1", start - 2, start + 2))
        self.assertEqual("", ranges.blocked(self.root, "ct1", 0x0C010050, 0x0C010060))
        self.assertIn("Locked", ranges.blocked(self.root, "ct1", 0x0C010070, 0x0C010072))
        self.assertIn("README", ranges.blocked(self.root, "ct1", 0x0C010090, 0x0C010092))
        self.write("README.md", "")
        ranges.clear_cache()
        self.assertEqual("", ranges.blocked(self.root, "ct1", 0x0C010090, 0x0C010092))

    def test_assembly_unit_is_taken(self):
        path = "ct1-us/src/sdk/a.src"
        self.write(path, "; @unit 0C010080-0C010090\n")
        ranges.clear_cache()
        self.assertIn("Already covered", ranges.blocked(self.root, "ct1", 0x0C010084, 0x0C010088))
        self.assertFalse(ranges.reference(self.root, path))

    def test_reference_and_lost_locks(self):
        self.write("ct1-us/src/camera.c", "/* Reference C, not built */")
        self.assertTrue(ranges.reference(self.root, "ct1-us/src/camera.c"))
        self.assertFalse(ranges.reference(self.root, "ct1-us/src/partial.c"))
        self.assertFalse(ranges.reference(self.root, "ct1-us/src/absent.c"))
        self.write("ct1-us/src/late.c", "/*\n partial, not in the build: @unit 0C010010-0C010020 */")
        self.assertFalse(ranges.reference(self.root, "ct1-us/src/late.c"))
        # "missing" is a queue name, so only a name found nowhere is lost.
        self.assertEqual(ranges.lost_locks(self.root, "ct1"), [])
        self.write("tools/shcmatch/learn/benchmark.json",
                   json.dumps({"functions": {"ct1": {"held": {}, "ghost": {}}, "ct2": {}}}))
        self.assertEqual(ranges.lost_locks(self.root, "ct1"), ["ghost"])

    def test_locked_function_of_unknown_size(self):
        self.write("ct1-us/functions.txt", "F 0c010100 0 held\nD 0c010110 4 next\n")
        self.assertIn("Locked", ranges.blocked(self.root, "ct1", 0x0C01010E, 0x0C010110))
        self.assertEqual("", ranges.blocked(self.root, "ct1", 0x0C010110, 0x0C010112))

    def test_invalid(self):
        for lo, hi in [(0, 4), (3, 4), (4, 4), (10, 8), (0x0c010001, 0x0c010002), (0x0c010002, 0xffffffff)]:
            self.assertTrue(ranges.blocked(self.root, "ct1", lo, hi))


class PullFiles(unittest.TestCase):
    path = "ct1-us/src/sdk/a.c"
    header = "/* @unit 0C010010-0C010020 @data 0C010030-0C010040 */"
    expected = [("ct1", 0x0C010010, 0x0C010020), ("ct1", 0x0C010030, 0x0C010040)]

    def test_whole_pr(self):
        files = [{"filename": "README.md"},
                 {"filename": self.path, "status": "modified",
                  "patch": "@@ -1 +1 @@\n-/* old */\n+" + self.header},
                 {"filename": "ct2-us/src/deleted.c", "status": "removed"},
                 {"filename": "ct2-us/src/partial.c", "status": "added",
                  "patch": "+/* Partial, not a build unit yet: 0C010010-0C010030, options -size. */"}]
        fetch = Mock(side_effect=AssertionError)
        self.assertEqual(ranges.pull_ranges(files, fetch), self.expected + [("ct2", 0x0C010010, 0x0C010030)])

    def test_missing_changed_renamed_or_clipped(self):
        for details in [{}, {"patch": "@@ -10 +10 @@\n+" + self.header},
                        {"patch": "+/* @unit 0c010010-0c010020 @data 0c0100"},
                        {"patch": "+" + self.header, "truncated": True},
                        {"patch": "+" + self.header, "additions": 75},
                        {"patch": "+" + self.header, "status": "renamed",
                         "previous_filename": "ct1-us/src/old.c"}]:
            fetch = Mock(return_value=self.header)
            self.assertEqual(ranges.pull_ranges([dict(details, filename=self.path)], fetch), self.expected)
            fetch.assert_called_once_with(self.path)

    def test_data_only_unit(self):
        text = "/* @unit 0C010010-0C010010 @ddata 0C010030-0C010040 */"
        self.assertEqual(ranges.pull_ranges([{"filename": self.path}], lambda _: text), self.expected[1:])
        with self.assertRaises(ValueError):
            ranges.pull_ranges([{"filename": self.path}], lambda _: "/* @unit 0C010010-0C010010 */")

    def test_assembly_unit(self):
        path = "ct1-us/src/sdk/a.src"
        for text in ["; @unit 0C010010-0C010020\n; ASM: from our own listing\n", "; @unit 0C010010-0C010020\r\n"]:
            self.assertEqual(ranges.pull_ranges([{"filename": path}], lambda _: text), self.expected[:1])
        for text in ["", "; no unit\n; @unit 0C010010-0C010020\n", "; @unit 0C010020-0C010010\n", "; @unit\n"]:
            with self.assertRaises(ValueError):
                ranges.pull_ranges([{"filename": path}], lambda _: text)

    def test_multiline_partial(self):
        partial = "/* partial, not in the build.\nTo register: @unit 0c010010-0c010020 @data 0c010030-0c010040 */"
        self.assertEqual(ranges.pull_ranges([{"filename": self.path}], lambda _: partial), self.expected)

    def test_fail_closed_even_after_valid_file(self):
        files = [{"filename": self.path, "patch": "+" + self.header},
                 {"filename": "ct1-us/src/ct1_0c010050.c"}]
        for text in ["", "void f(void) {}", "/* @unit 0c010010-0c010000 */",
                     "/* @unit 0c010010-0c010020 @data ??? */"]:
            with self.assertRaises(ValueError):
                ranges.pull_ranges(files, lambda _: text)
        with self.assertRaises(ValueError):
            ranges.pull_ranges([{"filename": "docs/a.md"}] * 3000, lambda _: "")


if __name__ == "__main__":
    unittest.main()
