"""Disc-free review of a checked-out PR merge. A pass never proves MATCH."""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ct2exact
import team_ranges as ranges

LOCK = "tools/shcmatch/learn/benchmark.json"


def progress(text):
    """Read the README table and require internally consistent rounded totals."""
    values = {}
    for line in text.splitlines():
        row = [s.strip() for s in line.strip("| ").split("|")]
        for key, size in [*ranges.SIZES.items(), ("both", sum(ranges.SIZES.values()))]:
            label = "Both" if key == "both" else f"Crazy Taxi {key[-1]} ({size:,} bytes)"
            if row[0] != label:
                continue
            if key in values or len(row) != 3:
                raise ValueError(f"Invalid README row for {label}")
            count = int(row[1].replace(",", ""))
            if not 0 <= count <= size or row[2] != f"{100 * count / size:.1f}%":
                raise ValueError(f"Invalid README percentage for {label}")
            values[key] = count
    if len(values) != 3 or values["both"] != values["ct1"] + values["ct2"]:
        raise ValueError("Missing or inconsistent README progress totals")
    return values


def protected(table, names, limit):
    rows = sorted((int(a, 16), int(n), name) for kind, a, n, name, *_ in
                  (line.split() for line in table.splitlines() if line.startswith(("F ", "D "))))
    result = set()
    for i, (start, size, name) in enumerate(rows):
        if name in names:
            end = start + size if size else rows[i+1][0] if i+1 < len(rows) else limit
            result.add((start, end, name))
    return result


def inspect(root, changes, old):
    if LOCK in changes:
        raise ValueError("The locked benchmark changed")
    benchmark = json.loads(old(LOCK))
    for group in benchmark["files"].values():
        if any("ct2-us/" + path in changes for path in group):
            raise ValueError("A frozen CT2 benchmark file changed")
    counts = progress((root / "README.md").read_text(encoding="utf8"))
    before = progress(old("README.md"))
    warnings = []
    for game, size in ranges.SIZES.items():
        folder = game + "-us"
        table = folder + "/functions.txt"
        names = set(benchmark["functions"][game])
        locked = protected(old(table), names, ranges.BASE + size)
        if locked != protected((root / table).read_text(encoding="utf8"), names, ranges.BASE + size):
            raise ValueError(f"{game} locked function boundaries changed")
        # Some benchmark names have no surviving address in functions.txt.
        missing = names - {name for _, _, name in locked}
        spans = []
        for path, status in changes.items():
            if not re.fullmatch(folder + r"/src/.+\.(c|src)", path, re.I):
                continue
            if status != "A":
                original = old(path)
                if missing.intersection(re.findall(r"\w+", original)):
                    raise ValueError(f"{path} references an unmapped locked function")
                if ranges.HEADER.match(original) or ranges.ASM_HEADER.match(original):
                    check_lock(game, path, original, locked)
            if status == "D":
                continue
            text = (root / path).read_text(encoding="utf-8-sig", errors="replace")
            if missing.intersection(re.findall(r"\w+", text)):
                raise ValueError(f"{path} references an unmapped locked function")
            for lo, hi in check_lock(game, path, text, locked):
                spans.append((lo, hi, path))
        # Catch duplicate changes, including partial drafts and separate data ranges.
        spans.sort()
        for (_, end, path), (start, _, other) in zip(spans, spans[1:]):
            if start < end:
                raise ValueError(f"Overlapping claims in {path} and {other}")
        # Also compare against unchanged units. A partial has no linked output.
        units = ct2exact.units(str(root / folder))
        upper = sum(ct2exact.count(units))
        if counts[game] > upper:
            raise ValueError(f"{game} README exceeds available unit bytes ({upper:,})")
        if spans and before[game] == counts[game]:
            warnings.append(f"{game} ranges changed with unchanged README count. Check the linked total.")
        for lo, hi, path in spans:
            for name, start, end, data in units:
                if Path(folder, name).as_posix() == path:
                    continue
                if (start < hi and lo < end) or (data and data[0] < hi and lo < data[1]):
                    raise ValueError(f"{path} overlaps {name}")
    return warnings


def check_lock(game, path, text, locked):
    spans = list(ranges._ranges(game, path, text))
    for _, lo, hi in spans:
        if (lo | hi) & 1:
            raise ValueError(f"Unaligned range in {path}")
        for a, b, name in locked:
            if a < hi and lo < b:
                raise ValueError(f"{path} touches locked benchmark {name}")
    return [(lo, hi) for _, lo, hi in spans]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base", help="base revision of a clean merge checkout")
    base = parser.parse_args().base
    root = Path(__file__).resolve().parents[2]

    def git(*args):
        return subprocess.check_output(["git", *args], cwd=root).decode("utf8", errors="replace")

    commit = git("rev-parse", "--verify", "--end-of-options", base + "^{commit}").strip()
    fields = git("diff", "--no-renames", "--name-status", "-z", commit, "HEAD").split("\0")
    changes = dict(zip(fields[1::2], fields[::2]))
    for warning in inspect(root, changes, lambda path: git("show", f"{commit}:{path}")):
        print("::warning::" + warning)
    print("Disc-free checks passed. Independent linked MATCH and ct2exact counts still required.")


if __name__ == "__main__":
    main()
