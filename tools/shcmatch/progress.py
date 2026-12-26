#!/usr/bin/env python3
"""Build the fetched main commit in isolation and report verified progress. See docs/progress.md."""
import argparse
from collections import defaultdict
import csv
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ct2exact
import team
import team_ranges

ROOT = team.ROOT
SIZES = team_ranges.SIZES
REF = "refs/remotes/origin/main"


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, text=True).strip()


def build(root, sha, images):
    # A clean export excludes local edits, ignored files and stale build results.
    with tempfile.TemporaryFile() as archive:
        subprocess.run(["git", "-c", "core.autocrlf=false", "archive", sha],
                       cwd=ROOT, stdout=archive, check=True)
        archive.seek(0)
        subprocess.run(["tar", "-xf", "-"], cwd=root, stdin=archive, check=True)
    # fetch.sh recreates compiler folders. Share only the downloaded inputs.
    work = root / "build" / "progress-sdk"
    cache = Path(os.environ.get("SHCWORK", Path.home() / "shcmatch-work")) / "dl"
    if cache.is_dir():
        shutil.copytree(cache, work / "dl")
    subprocess.run(["bash", "start.sh", *images], cwd=root, check=True,
                   env=dict(os.environ, SHCWORK=str(work)), stdout=sys.stderr)
    totals = {}
    for game in SIZES:
        folder = root / (game + "-us")
        result = subprocess.check_output(
            [sys.executable, "-I", "tools/shcmatch/ct2exact.py", "--game", game, str(folder)],
            cwd=root, text=True)
        ranges = ct2exact.units(folder)
        code, data = ct2exact.count(ranges)
        if not result.startswith(f"exact code {code} data {data} of {SIZES[game]} "):
            raise ValueError(f"{game} count disagrees with the exported verifier")
        totals[game] = categories(root, game, ranges)
    return totals


def categories(root, game, ranges):
    """Credit only classified intervals. Unmapped literals and data stay unattributed."""
    counts = dict(game=0, sdk=0, unknown=0)
    events = []
    for _, start, end, data in ranges:
        events.extend([(start, "exact", 1), (end, "exact", -1)])
        if data:
            counts["unknown"] += data[1] - data[0]
    with (root / "docs/findings/shared-code.tsv").open(encoding="utf8") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            start = int(row[game + "_addr"], 16)
            end = start + int(row[game + "_size"])
            scope = row["scope"]
            if scope in ("game", "sdk"):
                events.extend([(start, scope, 1), (end, scope, -1)])
    active = dict(exact=0, game=0, sdk=0)
    last = 0
    for addr, kind, delta in sorted(events):
        if active["exact"]:
            labels = [k for k in ("game", "sdk") if active[k]]
            counts[labels[0] if len(labels) == 1 else "unknown"] += addr - last
        active[kind] += delta
        last = addr
    if sum(counts.values()) != sum(ct2exact.count(ranges)):
        raise ValueError("category totals disagree")
    return counts


def totals_table(values):
    rows = ["| | Exact bytes | Done |", "|---|---|---|"]
    for game, size in SIZES.items():
        n = values[game]
        rows.append(f"| Crazy Taxi {game[-1]} ({size:,} bytes) | {n:,} | {100*n/size:.1f}% |")
    n = sum(values.values())
    rows.append(f"| Both | {n:,} | {100*n/sum(SIZES.values()):.1f}% |")
    return "\n".join(rows)


def replace_section(text, pattern, new):
    matches = list(re.finditer(pattern, text, re.M))
    if len(matches) != 1:
        raise ValueError("expected one generated section")
    match = matches[0]
    return text[:match.start()] + new + text[match.end():]


def readme(text, values):
    return replace_section(text, r"^\| \| Exact bytes \| Done \|\n\|---\|---\|---\|\n"
                           r"\| Crazy Taxi 1 [^\n]+\n\| Crazy Taxi 2 [^\n]+\n\| Both [^\n]+$",
                           totals_table(values))


def handoff(text, sha, day, values):
    start = "<!-- matching-progress -->"
    end = "<!-- /matching-progress -->"
    block = f"{start}\nVerified main `{sha}` ({day} UTC)\n\n{totals_table(values)}\n{end}"
    if start in text or end in text:
        if text.count(start) != 1 or text.count(end) != 1:
            raise ValueError("damaged handoff markers")
        return replace_section(text, start + r"[\s\S]*?" + end, block)
    header = r"^## Live status[^\n]*$"
    match = re.search(header, text, re.M)
    if not match:
        raise ValueError("missing Live status heading")
    return replace_section(text, header, match[0] + "\n\n" + block)


def history_report(history, sha, day, totals):
    """Keep one observation per verified revision and compare UTC daily closes."""
    entry = dict(day=day, counts=totals)
    if sha in history and history[sha] != entry:
        raise ValueError("verified counts changed for the same revision")
    history[sha] = entry
    daily = {}
    for item in history.values():
        daily[item["day"]] = {g: sum(item["counts"][g].values()) for g in SIZES}
    lines = ["UTC main commit date | CT1 change | CT2 change"]
    previous = None
    for date, values in daily.items():
        adjacent = previous and (datetime.fromisoformat(date) - datetime.fromisoformat(previous)).days == 1
        delta = [f"{values[g]-daily[previous][g]:+,}" if adjacent else "unknown" for g in SIZES]
        lines.append(" | ".join([date, *delta]))
        previous = date
    return "\n".join(lines)


def active_claims():
    # PRs compare against the same tree. Keep the before/after PR checks uncached.
    tree = None

    def read(endpoint, *args):
        nonlocal tree
        if endpoint == "git/trees/main?recursive=1":
            if tree is None:
                tree = team.api(endpoint)
            return tree
        return team.api(endpoint, *args)

    data = team.queue() or {}
    now = time.time()
    holds = [(team.area_of(x), x["worker"]) for x in data.get("leases", {}).values()
             if "pr" in x or x["expires"] > now]
    items = team.live()
    holds.extend((area, f"issue #{n}") for n, area in team.claims(items))
    for item in items:
        if "pull_request" in item:
            n = item["number"]
            for scope, problem in team.pull_holds(n, read):
                holds.append((scope, f"PR #{n}" + (" unresolved" if problem else "")))
    return holds


def queue_view(rows):
    lines = ["game\tstart\tend\tpriority"]
    for r in rows:
        lines.append(f'{r["game"]}\t{r["start"]:08X}\t{r["end"]:08X}\t{r["priority"]}')
    return "\n".join(lines) + "\n"


def save(path, content):
    path.parent.mkdir(parents=True, exist_ok=True)
    if path.exists() and path.read_bytes() == content:
        return
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
        temp = Path(f.name)
        try:
            f.write(content)
        except Exception:
            f.close()
            temp.unlink()
            raise
    try:
        if path.exists():
            shutil.copymode(path, temp)
        temp.replace(path)
    finally:
        temp.unlink(missing_ok=True)


def edit(path, transform):
    original = path.read_bytes()
    newline = "\r\n" if b"\r\n" in original else "\n"
    text = original.decode("utf8").replace("\r\n", "\n")
    return transform(text).replace("\n", newline).encode("utf8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("images", nargs=2, type=Path, help="both US images, as for start.sh")
    parser.add_argument("--history", type=Path, default=ROOT / "build/progress/history.json")
    parser.add_argument("--live", action="store_true", help="read GitHub claims and check main")
    parser.add_argument("--write", action="store_true", help="save history, README and queue view")
    parser.add_argument("--handoff", type=Path, help="also refresh an existing local HANDOFF.md")
    args = parser.parse_args()
    if args.handoff and not args.write:
        parser.error("--handoff requires --write")
    sha = git("rev-parse", "--verify", REF)
    day = datetime.fromtimestamp(int(git("show", "-s", "--format=%ct", sha)), timezone.utc).date().isoformat()
    history = json.loads(args.history.read_text(encoding="utf8")) if args.history.exists() else {}
    if history:
        git("merge-base", "--is-ancestor", next(reversed(history)), sha)
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        totals = build(root, sha, [p.resolve(strict=True) for p in args.images])
        rows = team_ranges.candidates(root)
    values = {g: sum(counts.values()) for g, counts in totals.items()}
    print("Verified", sha, day, "UTC")
    print(totals_table(values))
    for game, counts in totals.items():
        print(game, "remaining", SIZES[game] - values[game], counts)
    print(history_report(history, sha, day, totals))
    print(len(rows), "queue candidates before claims")
    if args.live:
        holds = active_claims()
        grouped = defaultdict(list)
        for area, owner in holds:
            grouped[owner].append(team.hexes(area))
        for owner, areas in grouped.items():
            print(owner, ", ".join(areas[:3]), f"and {len(areas)-3} more" if len(areas) > 3 else "")
        print(sum(not any(team.overlaps((r["game"], r["start"], r["end"]), area) for area, _ in holds)
                  for r in rows), "outside current holds")
        team.still_current(sha)
    else:
        print("Active claims unknown. Use --live to check GitHub.")
    if args.write:
        if git("rev-parse", "--verify", REF) != sha:
            raise ValueError("main changed during build")
        trees = ("ct1-us", "ct2-us", "docs/findings/ct1-queue.tsv", "docs/findings/ct2-queue.tsv",
                 "docs/findings/shared-code.tsv", "tools/shcmatch/learn/benchmark.json")
        if git("diff", "--name-only", sha, "--", *trees) or git("ls-files", "--others", "--exclude-standard", "--", *trees):
            raise ValueError("game trees or queue inputs differ from verified main. Refresh in a clean checkout.")
        docs = ROOT / "README.md"
        changes = {docs: edit(docs, lambda text: readme(text, values)),
                   ROOT / "docs/findings/open-queue.tsv": queue_view(rows).encode(),
                   args.history: (json.dumps(history, indent=2) + "\n").encode()}
        if args.handoff:
            changes[args.handoff] = edit(args.handoff, lambda text: handoff(text, sha, day, values))
        for path, content in changes.items():
            save(path, content)


if __name__ == "__main__":
    main()
