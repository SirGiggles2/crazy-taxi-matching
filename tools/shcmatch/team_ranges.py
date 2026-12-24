"""Offline, half-open US ranges for the team board. One checkout per invocation."""
from bisect import bisect_right
import csv
import json
import re
from functools import lru_cache
from pathlib import Path

BASE = 0x0C010000
SIZES = {"ct1": 1468208, "ct2": 1452148}
ADDRESS = r"0c[0-9a-f]{6}"
SPAN = re.compile(rf"\b({ADDRESS})\s*-\s*({ADDRESS})\b", re.I)
TAG = re.compile(r"@(unit|data|ddata|bdata)\b\s*=?", re.I)
HEADER = re.compile(r"^\s*/\*\s*(@unit|partial)\b", re.I)


ASM_HEADER = re.compile(r"^\s*;\s*(@unit\b.*)$", re.I)  # an assembly unit: ct*-us/src/<name>.src


class NoHeader(ValueError):
    """The file never says which US range it covers."""


def _ranges(game, path, text):
    """Read a unit or a partial's leading comment. Never guess from a filename."""
    head = text.lstrip("\ufeff \r\n\t")
    if str(path).lower().endswith(".src"):
        asm = ASM_HEADER.match(head.split("\n", 1)[0].rstrip("\r"))
        head = f"/* {asm[1]} */" if asm else ""
    marker = HEADER.match(head)
    if not marker:
        raise NoHeader(f"Unknown source range in {path}.")
    comment, end, _ = head.partition("*/")
    tags = list(TAG.finditer(comment))
    if (not end or any(not SPAN.match(comment, tag.end()) for tag in tags)
            or sum(tag[1].lower() == "unit" for tag in tags) > 1):
        raise ValueError(f"Incomplete or invalid range header in {path}.")
    spans = SPAN.findall(comment)
    if not spans:
        raise ValueError(f"Missing range in {path}.")
    for i, (a, b) in enumerate(spans):
        lo, hi = int(a, 16), int(b, 16)
        # A data-only unit has an empty code range and real ranges after it.
        if i == 0 and lo == hi and len(spans) > 1 and marker[1].lower() == "@unit":
            continue
        if not BASE <= lo < hi <= BASE + SIZES[game]:
            raise ValueError(f"Invalid US range in {path}: {a}-{b}.")
        yield game, lo, hi


def _rows(path):
    with path.open(encoding="utf-8") as f:
        yield from csv.DictReader(f, delimiter="\t")


def _reserved(readme, game, queue):
    """Only the README's explicit reservations count. Endpoints are exclusive."""
    for line in readme.splitlines():
        if not re.match(r"^Already taken\b", line, re.I):
            continue
        for part in line.split(";"):
            addresses = re.findall(rf"\b({ADDRESS})(?:\s*-\s*({ADDRESS}))?\b", part, re.I)
            games = set(re.findall(r"\b(?:Crazy Taxi |CT)([12])\b", part, re.I))
            if addresses and len(games) != 1:
                raise ValueError(f"Ambiguous reservation in README: {part}")
            if game[-1] in games:
                for a, b in addresses:
                    lo = int(a, 16)
                    hi = int(b, 16) if b else queue.get(lo)
                    if not hi or hi <= lo:
                        raise ValueError(f"Unknown reservation in README: {part}")
                    yield lo, hi, f"Reserved in README at {a}."


def _kept(first, table, starts, locked):
    """The open functions of a unit: +asmfunc keeps the original's instructions for them. One locked in either game is not open."""
    option = re.search(r"\s\+asmfunc=(\S+)", first.partition("*/")[0])
    names = {part.split(":")[0] for part in option[1].split(",")} - locked if option else set()
    for _, addr, _, name in sorted(table, key=lambda row: int(row[1], 16)):
        if name in names:
            i = bisect_right(starts, int(addr, 16))
            yield int(addr, 16), starts[i] if i < len(starts) else 1 << 32


@lru_cache(maxsize=4)
def _index(root, game):
    """Cache one immutable snapshot per game for CLI checks across many workers."""
    folder = root / (game + "-us")
    rows = []
    for row in _rows(root / f"docs/findings/{game}-queue.tsv"):
        rows.append(dict(row, game=game, start=int(row["start"], 16), end=int(row["end"], 16)))
    if not (folder / "src").is_dir():
        raise ValueError(f"Missing source tree in {folder}.")
    locks = root / "tools/shcmatch/learn/benchmark.json"
    benchmark = json.loads(locks.read_text(encoding="utf8"))["functions"]
    locked = set(benchmark[game])
    table = [line.split()[:4] for line in (folder / "functions.txt").read_text(encoding="utf8").splitlines()
             if line.startswith(("F ", "D "))]
    starts = sorted({int(row[1], 16) for row in table})
    built = []
    for path in sorted([*(folder / "src").rglob("*.c"), *(folder / "src").rglob("*.src")]):
        with path.open(encoding="utf-8-sig", errors="replace") as f:
            first = f.readline()
        if re.match(r"^\s*(?:/\*|;)\s*@unit\b", first, re.I):
            kept = list(_kept(first, table, starts, set().union(*benchmark.values())))
            for _, lo, hi in _ranges(game, path, first):
                for a, b in kept:
                    if lo <= a < hi:
                        if lo < a:
                            built.append((lo, a, f"Already covered by {path.relative_to(root)}."))
                        lo = min(b, hi)
                if lo < hi:
                    built.append((lo, hi, f"Already covered by {path.relative_to(root)}."))
    taken = list(built)
    for kind, addr, size, name in table:
        if kind == "F" and name in locked:
            lo = int(addr, 16)
            hi = lo + int(size)
            if hi == lo:  # Unknown size. Protect everything up to the next symbol.
                i = bisect_right(starts, lo)
                hi = starts[i] if i < len(starts) else BASE + SIZES[game]
            taken.append((lo, hi, f"Locked benchmark {name}."))
    # A queue row can still name a locked function missing from functions.txt.
    for row in rows:
        names = locked.intersection(row["names"].split())
        if names:
            taken.append((row["start"], row["end"], f"Locked benchmark {min(names)}."))
    queue = {row["start"]: row["end"] for row in rows}
    taken.extend(_reserved((root / "README.md").read_text(encoding="utf8"), game, queue))
    return rows, built, taken


def reservations(root: Path, game):
    """Older README claims, for display."""
    queue = {row["start"]: row["end"] for row in _index(root, game)[0]}
    return list(_reserved((root / "README.md").read_text(encoding="utf8"), game, queue))


def clear_cache():
    """Call after changing checkouts in a long-running process."""
    _index.cache_clear()


def blocked(root: Path, game, start, end):
    """Return the first local conflict, or an empty string for an available range."""
    if game not in SIZES or not BASE <= start < end <= BASE + SIZES[game]:
        return "Outside the US executable."
    if (start | end) & 1:
        return "Unaligned US code range."
    for lo, hi, why in _index(root, game)[2]:
        if lo < end and start < hi:
            return why
    return ""


def reference(root: Path, path):
    """True for C already on main without a header. It is reading material, not a claim."""
    file = root / path
    if not file.is_file():
        return False
    text = file.read_text(encoding="utf-8-sig", errors="replace").lstrip()
    if file.suffix.lower() == ".src":
        return not ASM_HEADER.match(text.split("\n", 1)[0])
    return not HEADER.match(text)


def lost_locks(root: Path, game):
    """Locked benchmark names with no address here. A person has to check these."""
    locks = json.loads((root / "tools/shcmatch/learn/benchmark.json").read_text(encoding="utf8"))
    known = {name for row in _index(root, game)[0] for name in row["names"].split()}
    for line in (root / f"{game}-us/functions.txt").read_text(encoding="utf8").splitlines():
        if line.startswith("F "):
            known.add(line.split()[3])
    return sorted(set(locks["functions"][game]) - known)


def candidates(root: Path):
    """CT1 first. Within a game prefer solved donors, then twins, then queue order."""
    available = []
    shared = root / "docs/findings/shared-code.tsv"
    twins = list(_rows(shared)) if shared.exists() else []
    for game, donor in (("ct1", "ct2"), ("ct2", "ct1")):
        donor_units = _index(root, donor)[1]
        ready = {}
        for pair in twins:
            if pair["class"] not in ("same", "moved"):
                continue
            src = int(pair[donor + "_addr"], 16)
            if any(lo <= src < hi for lo, hi, _ in donor_units):
                ready[int(pair[game + "_addr"], 16)] = pair[donor + "_name"]
        for row in _index(root, game)[0]:
            start, end = row["start"], row["end"]
            if blocked(root, game, start, end):
                continue
            solved = [name for addr, name in ready.items() if start <= addr < end]
            twin = row.get("twin_names", "-").strip() not in ("", "-")
            priority = "ready" if solved else "shared" if twin else "queue"
            available.append(dict(row, priority=priority, ready=" ".join(solved)))
    rank = {"ready": 0, "shared": 1, "queue": 2}
    return sorted(available, key=lambda row: (row["game"], rank[row["priority"]]))


def _patch_header(file):
    """A complete first line at the start of the new file can save a blob request."""
    if file.get("status") == "renamed" or file.get("previous_filename") or file.get("truncated"):
        return None
    patch = file.get("patch") or ""
    lines = patch.splitlines()
    if not lines:
        return None
    # GitHub may truncate a patch even when its first hunk looks complete.
    for key, prefix in (("additions", "+"), ("deletions", "-")):
        if key in file and sum(line.startswith(prefix) for line in lines) != file[key]:
            return None
    if lines[0].startswith("@@"):
        if not re.match(r"^@@ -\d+(?:,\d+)? \+1(?:,\d+)? @@", lines[0]):
            return None
        lines = lines[1:]
    for line in lines:
        if line.startswith("-"):
            continue
        if line.startswith(("+", " ")) and HEADER.match(line[1:]) and "*/" in line:
            return line[1:]
        break
    return None


def pull_ranges(files, fetch):
    """Inspect every source file. fetch(path) must return text at the exact PR head."""
    result = []
    if len(files) >= 3000:
        raise ValueError("PR file list may be truncated at GitHub's 3000-file limit.")
    for file in files:
        if not isinstance(file, dict):
            raise ValueError("Invalid PR file entry.")
        path = file.get("filename")
        if not isinstance(path, str) or not path:
            raise ValueError("Missing PR filename.")
        if file.get("status") == "removed":
            continue
        match = re.fullmatch(r"(ct[12])-us/src/.+\.(?:c|src)", path, re.I)
        if not match:
            if re.fullmatch(r"ct[12]-us/src/.+\.(?:c|src)", file.get("previous_filename", ""), re.I):
                raise ValueError(f"Source moved outside matching tree: {path}.")
            continue
        game = match[1].lower()
        text = _patch_header(file)
        if not text:
            text = fetch(path)
            if not isinstance(text, str) or not text:
                raise ValueError(f"Missing PR source for {path}.")
        result.extend(_ranges(game, path, text))
    return list(dict.fromkeys(result))
