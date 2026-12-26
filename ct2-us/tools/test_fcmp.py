"""Run fcmp's normal scoring path against small assembler and linker fixtures."""

import contextlib
import io
import os
from pathlib import Path
import runpy
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch


FCMP = Path(__file__).with_name("fcmp.py").resolve()
ASSEMBLY = """\
_discarded: ; function: discarded
          .ALIGN      16
_probe: ; function: probe
          MOV         #1,R0
          NOP
          .ALIGN      16
L1:
          MOV.L       Lpool,R1
          RTS
          NOP
          .ALIGN\t4
Lpool:
          .DATA.L     _value
"""


class ComparisonTests(unittest.TestCase):
    def score(self, last_instruction=0x0009, shared_pool=False, wrapped_label=False, long_table=False, private=False, inc=False):
        load = 0xD102 if shared_pool else 0xD101
        retail = struct.pack("<9H", 0xE001, *([0x0009] * 5), load, 0x000B, 0x0009)
        assembled = retail[:-2] + struct.pack("<H", last_instruction)
        # The probe starts at +4. Its pool is at +24, or +28 after the other function.
        pool = struct.pack("<I", 0x12345678)
        assembly = ASSEMBLY
        if wrapped_label:
            assembly = assembly.replace("_probe: ; function: probe", "_probe:\n          ; function: probe")
        if long_table:                         # as SHC writes it: one operand list over several lines, "+" in column 1
            assembly += "          .DATA.L     H'00000008+_value\n" + "          .DATA.L     " + ",\n+          ".join([",".join(["H'11111111"] * 25)] * 2) + "\n"
        link_map = "_probe H'0E100004\n"
        if private:
            assembly = assembly.replace('_probe:', 'L243:')
            link_map = link_map.replace('_probe ', 'L243 ')
        if shared_pool:
            assembly = assembly.replace("Lpool:", "_owner: ; function: owner\n          RTS\n          NOP\nLpool:")
            link_map += "_owner H'0E100018\n"
            pool = struct.pack("<2H", 0x000B, 0x0009) + pool
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            sdk = root / "sdk" / "bin"
            sdk.mkdir(parents=True)
            for tool in ("shc.exe", "asmsh.exe", "lnk.exe", "elf2bin.exe"):
                (sdk / tool).touch()
            (root / ".env").write_text("SDK_PATH=sdk\n", encoding="ascii")
            header = '/* @unit 0C010004-0C010016 +asmfunc=probe' + (' +inc=src/sub' if inc else '') + ' */\n'
            (root / "probe.c").write_text((header if private or inc else "") + "void probe(void) {}\n", encoding="ascii")
            (root / "BASE").write_text("0C010000\n", encoding="ascii")
            (root / "functions.txt").write_text("F 0C010004 18 probe\n", encoding="ascii")
            (root / "1ST_READ.BIN").write_bytes(bytes(4) + retail + bytes(2) + pool)

            def run_tool(args, **kwargs):
                out = root / "out"
                tool = Path(args[1]).name
                if tool == "shc.exe":
                    if inc:
                        self.assertIn(r"-include=src\sub,src,sdk", args)
                    (out / "u.s").write_text(assembly, encoding="ascii")
                elif tool == "asmsh.exe":
                    (out / "u.obj").touch()
                elif tool == "lnk.exe":
                    (out / "u.map").write_text(link_map, encoding="ascii")
                elif tool == "elf2bin.exe":
                    (out / "u.bin").write_bytes(bytes(4) + assembled + bytes(2) + pool)
                return subprocess.CompletedProcess(args, 0, "", "")

            output = io.StringIO()
            cwd = Path.cwd()
            try:
                os.chdir(root)
                with (
                    patch.dict(os.environ, {"FCMP_DIR": "out"}),
                    patch.object(sys, "argv", [str(FCMP), "probe.c", "--score", "--loads", "--pairs"]),
                    patch.object(sys, "path", sys.path.copy()),
                    patch.object(subprocess, "run", side_effect=run_tool),
                    contextlib.redirect_stdout(output),
                ):
                    runpy.run_path(str(FCMP))
            finally:
                os.chdir(cwd)
            self.assembled = (root / "out" / "u.s").read_text(encoding="ascii")
        return output.getvalue()

    def test_kept_private_body_is_visible_and_scored(self):
        output = self.score(private=True, last_instruction=0x000B)
        self.assertIn('.EXPORT     L243', self.assembled)
        self.assertIn('SCORE probe 2', output.splitlines())

    def test_extra_include_path_precedes_src(self):
        self.assertIn('SCORE probe 0', self.score(inc=True).splitlines())

    def test_includes_internal_alignment_and_excludes_pool_padding(self):
        output = self.score()
        self.assertIn("SCORE probe 0", output.splitlines())
        self.assertIn("MATCH      18 bytes of code", output)
        self.assertIn("LOADS probe C value", output)
        self.assertIn("PAIR probe value 12345678", output)

    def test_detects_a_changed_instruction_after_padding(self):
        output = self.score(last_instruction=0x7001)  # ADD #1,R0
        self.assertIn("SCORE probe 2", output.splitlines())
        self.assertIn("first difference at +16", output)
        self.assertNotIn("MATCH", output)

    def test_resolves_a_pool_emitted_after_another_function(self):
        output = self.score(shared_pool=True)
        self.assertIn("SCORE probe 0", output.splitlines())
        self.assertIn("LOADS probe C value", output.splitlines())
        self.assertIn("PAIR probe value 12345678", output.splitlines())

    def test_scores_a_function_whose_label_has_its_own_line(self):
        output = self.score(wrapped_label=True)
        self.assertIn("SCORE probe 0", output.splitlines())

    def test_splitting_a_long_table_keeps_the_offset_of_an_address(self):
        self.score(long_table=True)
        self.assertIn("H'00000008+_value", self.assembled)
        self.assertEqual(self.assembled.count("H'11111111"), 50)
        self.assertLessEqual(max(map(len, self.assembled.splitlines())), 255)


if __name__ == "__main__":
    unittest.main()
