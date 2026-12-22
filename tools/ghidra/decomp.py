#!/usr/bin/env python3
"""Decompile chosen functions of a Dreamcast 1ST_READ.BIN with Ghidra (headless).

Imports the binary raw as SuperH4 little endian at the given base, runs Ghidra's auto analysis,
names every function from a functions.txt ("F <hex addr> <size> <name>"), and writes Ghidra's
pseudo-C for the chosen functions to <out>/<name>.c.

Ghidra lives in tools-ext/ (git-ignored, downloaded by hand; see docs/findings/ghidra-pilot.md).
The Ghidra project goes to build/ghidra/ and is reused on the next run (use --fresh to redo it).

usage: python -I tools/ghidra/decomp.py <1ST_READ.BIN> <functions.txt> <out dir> <name+...|ALL>
           [--base 0C010000] [--fresh]
"""
import argparse
import os
import pathlib
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
GHIDRA = ROOT / "tools-ext" / "ghidra_12.2_PUBLIC"
PROJ_DIR = ROOT / "build" / "ghidra"
HOME_DIR = ROOT / "build" / "ghidra-home"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary")
    ap.add_argument("functions")
    ap.add_argument("out")
    ap.add_argument("names")
    ap.add_argument("--base", default="0C010000")
    ap.add_argument("--fresh", action="store_true")
    a = ap.parse_args()

    headless = GHIDRA / "support" / ("analyzeHeadless.bat" if sys.platform == "win32" else "analyzeHeadless")
    if not headless.exists():
        sys.exit(f"[ERROR] Ghidra not found at {GHIDRA}")
    binary = pathlib.Path(a.binary).resolve()
    proj_name = binary.stem + "_" + a.base
    if a.fresh and PROJ_DIR.exists():
        for p in PROJ_DIR.glob(proj_name + ".*"):
            shutil.rmtree(p) if p.is_dir() else p.unlink()
    PROJ_DIR.mkdir(parents=True, exist_ok=True)

    script_args = [str(pathlib.Path(a.functions).resolve()), str(pathlib.Path(a.out).resolve()), a.names]
    common = ["-scriptPath", str(pathlib.Path(__file__).resolve().parent),
              "-postScript", "DecompList.java", *script_args]
    if (PROJ_DIR / (proj_name + ".gpr")).exists():
        cmd = [str(headless), str(PROJ_DIR), proj_name, "-process", binary.name, "-noanalysis", *common]
    else:
        cmd = [str(headless), str(PROJ_DIR), proj_name, "-import", str(binary),
               "-loader", "BinaryLoader", "-loader-baseAddr", "0x" + a.base,
               "-processor", "SuperH4:LE:32:default", *common]
    # Settings and cache go under build/: the Claude desktop app virtualizes AppData, which breaks
    # Ghidra's OSGi cache ("The data file must be inside the data dir"). The env route avoids the
    # launcher splitting a VMARGS path that has spaces.
    env = dict(os.environ)
    env["XDG_CONFIG_HOME"] = str(HOME_DIR / "settings")
    env["XDG_CACHE_HOME"] = str(HOME_DIR / "cache")
    (HOME_DIR / "settings").mkdir(parents=True, exist_ok=True)
    (HOME_DIR / "cache").mkdir(parents=True, exist_ok=True)
    r = subprocess.run(cmd, cwd=str(ROOT), env=env, stdin=subprocess.DEVNULL)
    return r.returncode


if __name__ == "__main__":
    raise SystemExit(main())
