#!/usr/bin/env python3
"""One claim board for people and agents. claim, next, renew, submit and release post publicly."""
import argparse
import base64
import csv
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time
from urllib.parse import quote
import uuid

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/shcmatch"))
import team_ranges
import team_learning
import team_worker
from team_client import Client
from team_github import GitHub, INBOX
from team_state import scope as area_of

REPO = "SirGiggles2/crazy-taxi-matching"
CLAIM = re.compile(r"claim\s+(CT[12])\s+(0C[0-9A-F]{6})(?:-(0C[0-9A-F]{6}))?", re.I)


def api(endpoint, *args):
    gh = shutil.which("gh") or shutil.which("gh.exe")
    if not gh:
        raise ValueError("Install GitHub CLI and sign in with gh auth login.")
    out = subprocess.check_output([gh, "api", f"repos/{REPO}/{endpoint}", *args],
                                  stdin=subprocess.DEVNULL)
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


def fetcher(head, read):
    """Read a file as text at one exact commit. Nothing from a PR is ever run."""
    def fetch(path):
        blob = read(f"contents/{quote(path)}?ref={head}")
        if blob.get("encoding") != "base64":
            raise ValueError(f"Cannot read {path} at {head}.")
        return base64.b64decode(blob["content"]).decode("utf8", errors="replace")
    return fetch


def whole(game):
    return game, team_ranges.BASE, team_ranges.BASE + team_ranges.SIZES[game]


def guess(path):
    """Hold the queue row an address-named file sits in, or the whole game if unknown."""
    game = path[:3].lower()
    m = re.search(r"/ct[12]_(0c[0-9a-f]{6})[.]c$", path, re.I)
    for lo, hi in spans(game).items() if m else ():
        if lo <= int(m[1], 16) < hi:
            return game, lo, hi
    return whole(game)


def pending_ranges(files, fetch):
    """Yield (range, problem) for a PR. An unclear file holds a range instead of hiding."""
    for f in files:
        path = f["filename"]
        try:
            for scope in team_ranges.pull_ranges([f], fetch):
                yield scope, ""
        except (ValueError, OSError, subprocess.SubprocessError) as e:
            old = f.get("previous_filename") or path
            if isinstance(e, team_ranges.NoHeader) and team_ranges.reference(ROOT, old):
                continue
            yield guess(path if re.match(r"ct[12]-us/", path, re.I) else old), str(e)


def pull_holds(n, read=None):
    """Every range an open PR touches, read at one fixed revision."""
    read = read or api
    pr = read(f"pulls/{n}")
    head = pr["head"]["sha"]
    pages = read(f"pulls/{n}/files?per_page=100", "--paginate", "--slurp")
    files = [f for page in pages for f in page]
    holds = list(pending_ranges(files, fetcher(head, read)))
    if len(files) != pr["changed_files"] or read(f"pulls/{n}")["head"]["sha"] != head:
        # Keep the ranges we did read. A review may only waive the unknown part.
        why = "GitHub did not list every file, or the PR changed. Try again."
        holds.extend((whole(game), why) for game in team_ranges.SIZES)
    return holds


def linked(pull, issue):
    """A worker's own draft closes their claim. It must not block them."""
    return bool(issue) and pull["user"]["id"] == issue["user"]["id"] and bool(re.search(
        rf"\b(?:close[sd]?|fix(?:e[sd])?|resolve[sd]?):?\s+#{issue['number']}\b",
        pull.get("body") or "", re.I))


def check_pulls(scope, items, number=None, reviewed=()):
    issue = next((r for r in items if r["number"] == number and "pull_request" not in r), None)
    for row in items:
        n = row["number"]
        if "pull_request" not in row or linked(row, issue):
            continue
        for other, problem in pull_holds(n):
            if not overlaps(scope, other):
                continue
            if issue and n > number:
                # Issues and PRs share one number sequence. The earlier claim wins.
                print(f"Note: newer PR #{n} may overlap your claim #{number}. Tell its author.")
                break
            if not problem:
                raise ValueError(f"Overlaps pending PR #{n}. Coordinate with its author first.")
            if n not in reviewed:
                raise ValueError(f"PR #{n} may overlap. {problem} Read that PR yourself, then "
                                 f"add --reviewed {n} if it is clear.")


def local_check(scope):
    why = team_ranges.blocked(ROOT, *scope)
    if why:
        raise ValueError(why)


def hexes(scope):
    return f"{scope[0].upper()} {scope[1]:08X}-{scope[2]:08X}"


def queue():
    """The coordinator's saved board, or None while the queue is switched off."""
    api_client = GitHub(limit=5)
    tip = api_client.tip()
    return api_client.snapshot(tip) if tip else None


def lease_line(item, now):
    left = int(item["expires"] - now) // 60
    state = f"left {left} min"
    if "pr" in item:
        days = int(now - item["submitted"]) // 86400
        state = f"PR #{item['pr']} in review {days} days" + (" STALLED" if days >= 7 else "")
    return " ".join((hexes(area_of(item)), item["worker"], state, item["version"]))


def show_board():
    data = queue()
    if data:
        print("Queue paused" if data["paused"] else "Queue on")
        for item in data["leases"].values():
            print("  assigned", lease_line(item, time.time()))
    rows = [r for r in live() if not r["title"].startswith(INBOX)]
    for r in rows:
        pull = "pull_request" in r
        print(f"#{r['number']}", "PR" if pull else "issue",
              r["updated_at"], r["user"]["login"], r["title"])
        worker = re.match(r"Worker `([A-Za-z0-9._/-]+)`", r.get("body") or "")
        if worker:
            print("  worker", worker[1])
        if pull:
            for scope, problem in pull_holds(r["number"]):
                print("  UNRESOLVED" if problem else "  holds", hexes(scope), problem)
        else:
            try:
                list(claims([r]))
            except ValueError as e:
                print("  UNRESOLVED", e)
    if not rows:
        print("No open issues or PRs.")
    for game in team_ranges.SIZES:
        for lo, hi, _ in team_ranges.reservations(ROOT, game):
            print("README holds", hexes((game, lo, hi)))
        lost = team_ranges.lost_locks(ROOT, game)
        if lost:
            print(f"UNRESOLVED {game.upper()} locked names without an address:", " ".join(lost))


def show_free(game, limit, reviewed=()):
    """Queue rows nobody holds right now. Still claim one before editing."""
    items = live()
    held = [scope for _, scope in claims(items, game)]
    held.extend(area_of(x) for x in ((queue() or {}).get("leases") or {}).values())
    for row in items:
        if "pull_request" in row:
            n = row["number"]
            for scope, problem in pull_holds(n):
                if problem and n in reviewed:
                    continue
                if problem and scope[0] == game:
                    print(f"PR #{n} holds {hexes(scope)}. {problem} Read it, then add --reviewed {n}.")
                held.append(scope)
    rows = [r for r in team_ranges.candidates(ROOT) if r["game"] == game
            and not any(overlaps((game, r["start"], r["end"]), h) for h in held)]
    print(f"{len(rows)} free in {game.upper()}")
    for r in rows[:limit]:
        print(hexes((game, r["start"], r["end"])), r["priority"], " ".join(r["names"].split()[:5]))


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
                        "--limit", "20", "--", term], check=True, stdin=subprocess.DEVNULL)


def still_current(sha):
    if api("commits/main")["sha"] != sha:
        raise ValueError("Upstream moved. Refresh and verify again. Check the board before retrying.")


def verify_worker(items, number, worker):
    row = next((r for r in items if r["number"] == number), None)
    body = (row or {}).get("body") or ""
    form = re.match(r"### Worker name\s+(\S+)", body)   # written by the issue form
    if body.splitlines()[:1] != [f"Worker `{worker}`"] and not (form and form[1] == worker):
        raise ValueError(f"Worker mismatch on #{number}. Check the claim before editing.")


def reply(result):
    print(json.dumps(result, sort_keys=True))
    return 0 if result["status"] != "wait" else 3


def ask(a, scope=None):
    """Commands answered by the coordinator. Exit 0 is confirmed, 3 means wait, 1 means stop."""
    client = Client()
    if a.cmd in ("next", "claim"):
        req = dict(op=a.cmd, worker=a.worker, run=uuid.uuid4().hex, game=a.game)
        if scope:
            req.update(start=scope[1], end=scope[2], human=a.human)
            if a.pr:
                req["pr"] = a.pr
        return reply(client.send(req))
    leases = client.board(0)["leases"]
    if a.cmd == "status":
        mine = [x for x in leases.values() if x["actor"] == client.actor and x["worker"] == a.worker
                and ("pr" in x or x["expires"] > time.time())]
        print(json.dumps(mine, sort_keys=True))
        return 0
    item = leases.get(a.version)
    if (not item or item["actor"] != client.actor or item["worker"] != a.worker
            or ("pr" not in item and item["expires"] <= time.time())):
        raise ValueError("You do not own that assignment any more. Stop and ask for a new one.")
    if a.cmd == "verify":
        if scope != area_of(item):
            raise ValueError("That assignment covers a different range. Stop.")
        return reply(dict(status="granted", lease=item))
    req = dict(op=a.cmd, worker=a.worker, run=item["run"], version=a.version)
    if a.cmd == "submit":
        req["pr"] = a.pr
    if a.cmd == "release":
        req["summary"] = a.summary
    return reply(client.send(req))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="cmd", required=True)
    commands.add_parser("board", help="open claims, PR ranges and anything unresolved")
    free = commands.add_parser("free", help="list queue ranges nobody holds")
    free.add_argument("game", choices=["ct1", "ct2"])
    free.add_argument("--limit", type=int, default=15)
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
            p.add_argument("version", help="assignment version, or issue number while the queue is off")
        if name == "claim":
            p.add_argument("--human", action="store_true", help="a person, not an AI: 48 hours, not one")
            p.add_argument("--pr", type=int, help="adopt your own open PR")
    for name, text in (("next", "ask for the best free range"), ("status", "list your assignments"),
                       ("renew", "keep an assignment for another hour"),
                       ("submit", "hold an assignment while its PR is open"),
                       ("release", "give an assignment back")):
        p = commands.add_parser(name, help=text)
        p.add_argument("worker")
        if name == "next":
            p.add_argument("--game", choices=["both", "ct1", "ct2"], default="both")
        elif name != "status":
            p.add_argument("version")
        if name == "submit":
            p.add_argument("pr", type=int)
        if name == "release":
            p.add_argument("--summary", default="", help="what you tried and the next idea")
    p = commands.add_parser("run", help="keep a local agent working on one range after another",
                            usage="team.py run WORKER [options] -- PROGRAM [arguments]")
    p.add_argument("worker")
    p.add_argument("--game", choices=["both", "ct1", "ct2"], default="both")
    p.add_argument("--max-jobs", type=int, default=5)
    p.add_argument("--max-minutes", type=int, default=240)
    p = commands.add_parser("pause", help="stop a local loop after its current range")
    p.add_argument("worker")
    for name in ("free", "check", "claim", "verify"):
        commands.choices[name].add_argument(
            "--reviewed", type=int, action="append", default=[], metavar="PR",
            help="you read this unclear PR yourself and it does not overlap")
    for op in ("report", "verify-finding", "handoff"):
        commands.add_parser(op, help="publish a finding or review").add_argument("--file", type=Path, required=True)
    commands.add_parser("export").add_argument("--output", type=Path, required=True)
    search.add_argument("--offline", type=Path, help="search an exported event log")
    words, program = sys.argv[1:], []
    if words[:1] == ["run"] and "--" in words:   # everything after -- belongs to the agent
        cut = words.index("--")
        words, program = words[:cut], words[cut + 1:]
    a = parser.parse_args(words)
    if a.cmd == "export":
        text = team_learning.export_jsonl(Client().board(0))
        with a.output.open("x", encoding="utf8") as f:
            f.write(text)
        return
    if a.cmd in ("report", "verify-finding", "handoff"):
        obj = json.loads(a.file.read_text(encoding="utf8"))
        if not isinstance(obj, dict) or {"op", "actor", "id"}.intersection(obj):
            raise ValueError("Send a record without op, actor or id")
        client = Client()
        if client.board(0).get("learning") != 1:
            raise ValueError("Shared findings are not enabled on upstream yet")
        return reply(client.send(dict(obj, op=a.cmd)))
    if a.cmd == "learn":
        learn(a.term)
        if a.live:
            if queue():
                for item in team_learning.search(Client().board(), a.term):
                    print(json.dumps(item, sort_keys=True))
            search_live(a.term)
        if a.offline:
            offline = team_learning.import_jsonl(a.offline.read_text(encoding="utf8"))
            for item in team_learning.search(offline, a.term):
                print(json.dumps(item, sort_keys=True))
        return
    if a.cmd == "board":
        return show_board()
    if a.cmd == "pause":
        return team_worker.pause(a.worker)
    on = a.cmd != "free" and queue()
    if a.cmd == "run":
        if not on:
            raise ValueError("The queue is off, so there is nothing to hand out.")
        return team_worker.run(a.worker, a.game, a.max_jobs, a.max_minutes,
                               program, Client(GitHub(limit=10**6)))
    if a.cmd in ("next", "status", "renew", "submit", "release"):
        if not on:
            raise ValueError("The queue is off. Use claim and verify instead.")
        return ask(a)
    if on and a.cmd in ("claim", "verify"):
        return ask(a, parse(f"claim {a.game} {a.scope}"))
    if a.cmd == "verify":
        if not a.version.isdecimal():
            raise ValueError("The queue is off. Give the claim's issue number.")
        a.issue = int(a.version)
    sha = api("commits/main")["sha"]
    head = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=ROOT, text=True).strip()
    if sha != head:
        raise ValueError("Run from a clean checkout at current upstream main. Refresh first.")
    if subprocess.check_output(["git", "status", "--porcelain", "--", "ct1-us/src", "ct2-us/src",
                                "ct1-us/functions.txt", "ct2-us/functions.txt",
                                "tools/shcmatch/learn/benchmark.json", "README.md", "docs/findings"], cwd=ROOT):
        raise ValueError("Use a clean main checkout for claims.")
    if a.cmd == "free":
        return show_free(a.game, a.limit, a.reviewed)
    scope = parse(f"claim {a.game} {a.scope}")
    title = "claim " + hexes(scope)
    local_check(scope)
    for item in (on or {"leases": {}})["leases"].values():
        if overlaps(scope, area_of(item)):
            raise ValueError(f"Assigned to worker {item['worker']}.")
    items = live()
    number = getattr(a, "issue", None)
    check(scope, list(claims(items, a.game)), number)
    check_pulls(scope, items, number, a.reviewed)
    still_current(sha)
    if a.cmd == "check":
        print(title, "available at this check only. Claim it before editing.")
        return
    if a.cmd == "claim":
        if not re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9._/-]{0,79}", a.worker):
            raise ValueError("Use a short public worker or branch name.")
        body = f"Worker `{a.worker}`\n\nBase {sha}\n\nEnd excluded. Progress and lessons go below."
        if a.reviewed:
            body += "\n\nRead by hand: " + ", ".join(f"#{n}" for n in sorted(set(a.reviewed)))
        issue = api("issues", "-f", "title=" + title, "-f", "body=" + body)
        print(issue["html_url"], flush=True)
        a.issue = issue["number"]
        items = live()
        check(scope, list(claims(items, a.game)), a.issue)
        check_pulls(scope, items, a.issue, a.reviewed)
        still_current(sha)
    verify_worker(items, a.issue, a.worker)
    print(f"#{a.issue} has priority for {title}. Worker {a.worker}.")


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (ValueError, subprocess.SubprocessError, OSError) as e:
        sys.exit(f"Stopped. {e}")
    except KeyboardInterrupt:
        sys.exit("Stopped by you.")
