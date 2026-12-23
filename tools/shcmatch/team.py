#!/usr/bin/env python3
"""One claim board for people and agents. Only the claim command writes to GitHub."""
import argparse
import csv
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/shcmatch"))
from ct2exact import units

REPO = "SirGiggles2/crazy-taxi-matching"
CLAIM = re.compile(r"claim\s+(CT[12])\s+(0C[0-9A-F]{6})(?:-(0C[0-9A-F]{6}))?", re.I)


def api(endpoint, *args):
    gh = shutil.which("gh") or shutil.which("gh.exe")
    if not gh:
        raise ValueError("Install GitHub CLI and sign in with gh auth login.")
    out = subprocess.check_output([gh, "api", f"repos/{REPO}/{endpoint}", *args])
    return json.loads(out)


def spans(game):
    with (ROOT / f"docs/findings/{game}-queue.tsv").open(encoding="utf8") as f:
        return {int(r["start"], 16): int(r["end"], 16)
                for r in csv.DictReader(f, delimiter="\t")}


def parse(scope):
    m = CLAIM.fullmatch(scope.strip())
    if not m:
        raise ValueError("Use claim CT1 START-END with eight hex digits per address.")
    game, start, end = m.groups()
    game, start = game.lower(), int(start, 16)
    end = int(end, 16) if end else spans(game).get(start)
    if not end or not 0x0c010000 <= start < end or (start | end) & 1:
        raise ValueError("Check the US range. Include an exclusive end for non-queue units.")
    return game, start, end


def overlaps(a, b):
    return a[0] == b[0] and a[1] < b[2] and b[1] < a[2]


def claims(items, game=None):
    for row in sorted(items, key=lambda r: r["number"]):
        if "pull_request" in row or not re.match(r"^claim\s+CT[12]\b", row["title"], re.I):
            continue
        if game and row["title"].split()[1].lower() != game:
            continue
        try:
            scope = parse(row["title"])
        except ValueError as e:
            raise ValueError(f"Resolve ambiguous claim #{row['number']} first. {e}") from e
        yield row["number"], scope


def check(scope, board, number=None):
    if number is not None and (number, scope) not in board:
        raise ValueError(f"#{number} is not open for that exact range. Stop.")
    for n, other in board:
        if (number is None or n < number) and overlaps(scope, other):
            raise ValueError(f"Overlap with #{n}. Do not start. Close your duplicate if any.")


def pending_ranges(files):
    """Read added unit headers as text. Never execute a contributor's branch."""
    for f in files:
        path = f["filename"]
        if f["status"] == "removed" or not re.match(r"^ct[12]-us/src/.*[.]c$", path):
            continue
        game = path[:3]
        seen = False
        for line in f.get("patch", "").splitlines():
            header = re.match(r"^\+\s*/\*\s*(?:@unit |Partial, not a build unit yet: )"
                              r"(0C[0-9A-F]{6}-0C[0-9A-F]{6})", line, re.I)
            if header:
                seen = True
                yield parse(f"claim {game} {header[1]}")
        if not seen:
            m = re.fullmatch(r"ct[12]-us/src/ct[12]_(0c[0-9a-f]{6})[.]c", path, re.I)
            if m:
                start = int(m[1], 16)
                yield game, start, spans(game).get(start, start + 2)


def check_pulls(scope, items):
    for row in items:
        if "pull_request" not in row:
            continue
        n = row["number"]
        pages = api(f"pulls/{n}/files?per_page=100", "--paginate", "--slurp")
        files = [f for page in pages for f in page]
        if any(overlaps(scope, other) for other in pending_ranges(files)):
            raise ValueError(f"Overlaps pending PR #{n}. Coordinate with its author first.")


def local_check(scope):
    game, start, end = scope
    root = ROOT / (game + "-us")
    if end > 0x0c010000 + (1468208 if game == "ct1" else 1452148):
        raise ValueError("Outside the US executable.")
    for path, lo, hi, data in units(root):
        if overlaps(scope, (game, lo, hi)) or (data and overlaps(scope, (game, *data))):
            raise ValueError(f"Already covered by {path}.")
    locked = json.loads((ROOT / "tools/shcmatch/learn/benchmark.json").read_text())["functions"][game]
    for line in (root / "functions.txt").read_text().splitlines():
        kind, addr, size, name = line.split()[:4]
        lo = int(addr, 16)
        if kind == "F" and name in locked and overlaps(scope, (game, lo, lo + max(2, int(size)))):
            raise ValueError(f"Locked benchmark {name}.")
    # Preserve older claims while the project moves from README to issues.
    for line in (ROOT / "README.md").read_text(encoding="utf8").splitlines():
        if line.startswith("Already taken"):
            for part in line.split(";"):
                if f"Crazy Taxi {game[-1]}" in part:
                    for addr in re.findall(r"0C[0-9a-f]{6}(?:-0C[0-9a-f]{6})?", part, re.I):
                        if overlaps(scope, parse(f"claim {game} {addr}")):
                            raise ValueError(f"Reserved in README at {addr}.")


def learn(term):
    needle = term.casefold()
    ledger = ROOT / "tools/shcmatch/ledger"
    for p in sorted(ledger.glob("ct[12].jsonl")) + sorted(ledger.glob("notes/*.jsonl")):
        for i, line in enumerate(p.read_text(encoding="utf8").splitlines(), 1):
            if needle in line.casefold():
                r = json.loads(line)
                print(f"{p.name}:{i}", r.get("game"), r.get("fn"), r.get("result"),
                      r.get("score_before", "?"), "->", r.get("score_after", "?"),
                      r.get("idea", ""), r.get("reason", ""))
    for p in [ROOT / "skills/decomp-king/dk-idioms/SKILL.md", *sorted((ROOT / "docs/findings").glob("*.md"))]:
        for i, line in enumerate(p.read_text(encoding="utf8").splitlines(), 1):
            if needle in line.casefold():
                print(f"{p.relative_to(ROOT)}:{i}", line.strip())


def live():
    pages = api("issues?state=open&sort=created&direction=asc&per_page=100", "--paginate", "--slurp")
    return [row for page in pages for row in page]


def search_live(term):
    gh = shutil.which("gh") or shutil.which("gh.exe")
    if not gh:
        raise ValueError("Install GitHub CLI to search issue and PR discussions.")
    for kind in ("issues", "prs"):
        subprocess.run([gh, "search", kind, "--repo", REPO, "--match", "title,body,comments",
                        "--limit", "20", "--", term], check=True)


def still_current(sha):
    if api("commits/main")["sha"] != sha:
        raise ValueError("Upstream moved. Refresh and verify again. Check the board before retrying.")


def verify_worker(items, number, worker):
    row = next((r for r in items if r["number"] == number), None)
    if not row or (row.get("body") or "").splitlines()[:1] != [f"Worker `{worker}`"]:
        raise ValueError(f"Worker mismatch on #{number}. Check the claim before editing.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="cmd", required=True)
    commands.add_parser("board")
    search = commands.add_parser("learn")
    search.add_argument("term")
    search.add_argument("--live", action="store_true", help="also search GitHub issues and PRs")
    for name in ["check", "claim", "verify"]:
        p = commands.add_parser(name)
        p.add_argument("game", choices=["ct1", "ct2"])
        p.add_argument("scope", help="US START-END or queue START")
        if name in ("claim", "verify"):
            p.add_argument("worker", help="unique public worker or branch name")
        if name == "verify":
            p.add_argument("issue", type=int)
    a = parser.parse_args()
    if a.cmd == "learn":
        learn(a.term)
        if a.live:
            search_live(a.term)
        return
    if a.cmd == "board":
        rows = live()
        if not rows:
            print("No open issues or PRs. Also check legacy reservations in README.md.")
        for r in rows:
            print(f"#{r['number']}", "PR" if "pull_request" in r else "issue",
                  r["updated_at"], r["user"]["login"], r["title"])
            worker = re.match(r"Worker `([A-Za-z0-9._/-]+)`", r.get("body") or "")
            if worker:
                print("  worker", worker[1])
        return
    scope = parse(f"claim {a.game} {a.scope}")
    _, start, end = scope
    title = f"claim {a.game.upper()} {start:08X}-{end:08X}"
    sha = api("commits/main")["sha"]
    head = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=ROOT, text=True).strip()
    if sha != head:
        raise ValueError("Run from a clean checkout at current upstream main. Refresh first.")
    if subprocess.check_output(["git", "status", "--porcelain", "--", "ct1-us/src", "ct2-us/src",
                                "ct1-us/functions.txt", "ct2-us/functions.txt",
                                "tools/shcmatch/learn/benchmark.json", "README.md", "docs/findings"], cwd=ROOT):
        raise ValueError("Use a clean main checkout for claims.")
    local_check(scope)
    items = live()
    for row in items:
        if "pull_request" in row:
            print("Review open PR", row["number"], row["title"])
    check(scope, list(claims(items, a.game)), getattr(a, "issue", None))
    check_pulls(scope, items)
    still_current(sha)
    if a.cmd == "check":
        print(title, "available at this check only. Check open PRs too.")
        return
    if a.cmd == "claim":
        if not re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9._/-]{0,79}", a.worker):
            raise ValueError("Use a short public worker or branch name.")
        body = f"Worker `{a.worker}`\n\nBase {sha}\n\nEnd excluded. Progress and lessons go below."
        issue = api("issues", "-f", "title=" + title, "-f", "body=" + body)
        print(issue["html_url"], flush=True)
        a.issue = issue["number"]
        items = live()
        check(scope, list(claims(items, a.game)), a.issue)
        check_pulls(scope, items)
        still_current(sha)
    verify_worker(items, a.issue, a.worker)
    print(f"#{a.issue} has priority for {title}. Worker {a.worker}.")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, subprocess.CalledProcessError, OSError) as e:
        sys.exit(f"Stopped. {e}")
