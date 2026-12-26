#!/usr/bin/env python3
"""The coordinator. A GitHub Action runs it from main. It reads issues and PRs as data only."""
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/shcmatch"))
import team
from team_github import GitHub, Gone, INBOX, REF, REPO
import team_ranges
import team_learning
from team_state import AGENT, HUMAN, WAIT, Board, clean_summary, conflict, drop, empty, scope

FIELDS = {"op", "id", "worker", "run", "game", "start", "end", "human", "pr", "version", "summary"}
FIELDS |= team_learning.COMMON | team_learning.CHECK | team_learning.REPORT
PULL_READS = 4      # PRs to read per run. A new PR holds everything until it is read.
PULL_FILES = 300    # a bigger PR needs a maintainer
FILE_READS = 15     # clipped files to fetch per PR
REPLIES = 20        # comments per run
CONFIRM = 50        # vanished PRs or issues to ask about per run
LOOKUPS = 5         # expiring issue claims to check for owner comments per run
# Hourly requests left when we stop, serve only current owners, and stop reading PRs.
STOP, SAVE, READ = 60, 250, 400
REREAD = 6 * 3600   # main moves, so a PR that did not change can hold less than before


def load(api):
    parent = api.tip()
    return (parent, api.snapshot(parent)) if parent else (None, empty())


def persist(api, parent, state):
    """Save every decision in one commit. If anyone else saved first, GitHub refuses it."""
    text = json.dumps(state, sort_keys=True, separators=(",", ":"))
    tree = api.call("git/trees", "POST", {"tree": [
        {"path": "board.json", "mode": "100644", "type": "blob", "content": text}]})
    commit = api.call("git/commits", "POST", {"message": "Record queue decisions", "tree": tree["sha"],
                                              "parents": [parent] if parent else []})
    if parent:
        api.call("git/refs/heads/" + REF, "PATCH", {"sha": commit["sha"], "force": False})
    else:
        api.call("git/refs", "POST", {"ref": "refs/heads/" + REF, "sha": commit["sha"]})
    return commit["sha"]


def everything():
    return [list(team.whole(game)) for game in team_ranges.SIZES]


class TooBig(ValueError):
    """Our own limits. Only a maintainer can clear this PR."""


def read_pull(api, number):
    """Ranges of one PR. A huge PR goes on hold and never stops the queue. None when any call to GitHub failed."""
    reads = size = 0
    broken = False

    def read(path, *pages):
        nonlocal broken
        try:
            return ask(path, *pages)
        except TooBig:
            raise
        except (ValueError, OSError, subprocess.SubprocessError):       # ValueError: a cut off answer, or a 404 for something listed
            broken = True           # team.py goes on with less: do not trust that result
            raise

    def ask(path, *pages):
        nonlocal reads, size
        if pages:
            if size > PULL_FILES:
                raise TooBig("Too many files.")
            return [list(api.pages(path.split("?")[0]))]
        if path.startswith("contents/"):
            reads += 1
            if reads > FILE_READS:
                raise TooBig("Too many clipped files.")
        data = api.call(path)
        size = max(size, data.get("changed_files", 0))
        return data

    try:
        holds = team.pull_holds(number, read)
    except TooBig:
        holds = [(scope, "Too many files.") for scope in everything()]
    except (ValueError, OSError, subprocess.SubprocessError):
        return None
    if broken:
        return None
    return ([list(s) for s, problem in holds if not problem],
            [list(s) for s, problem in holds if problem])


def due(old, head, now):
    """New pushes wait ten minutes and unclear PRs an hour, so nobody can spend our requests."""
    if not old or now - old["read"] >= REREAD:
        return True
    return now - old["read"] >= (3600 if old["head"] == head else 600) and (
        old["head"] != head or bool(old["unclear"]))


def choose(rows, holds, now):
    """Which PRs to read now. Take turns between authors, longest unread first."""
    seen, order = {}, []
    ready = [r for r in rows if due(holds.get(str(r["number"])), r["head"]["sha"], now)]
    for row in sorted(ready, key=lambda r: holds.get(str(r["number"]), {"read": 0})["read"]):
        turn = seen[row["user"]["id"]] = seen.get(row["user"]["id"], 0) + 1
        order.append((turn, len(order), row["number"]))
    return [number for _, _, number in sorted(order)[:PULL_READS]]


def confirm(api, kind, number):
    """Ask about one item missing from a list. Returns its row, None if closed, or "unknown"."""
    try:
        row = api.call(f"{kind}/{number}")
    except Gone:
        return None
    except subprocess.SubprocessError:
        return "unknown"
    # A transferred issue answers with its new number.
    return row if row["state"] == "open" and row["number"] == number else None


def read_pulls(api, state, reviewed, now, may_read=True):
    """Every open PR with its ranges. `reviewed` holds NUMBER@HEAD marks from a maintainer."""
    rows = {r["number"]: r for r in api.pages("pulls?state=open&sort=created&direction=asc")}
    # A PR can slip between two pages. Ask about each one that vanished before freeing its range.
    linked = {str(x["pr"]) for x in state["leases"].values() if "pr" in x}
    missing = [n for n in sorted(state["holds"], key=lambda n: (n not in linked, int(n))) if int(n) not in rows]
    pulls = {}
    for i, n in enumerate(missing):
        row = confirm(api, "pulls", int(n)) if i < CONFIRM else "unknown"
        if row == "unknown":
            pulls[n] = state["holds"][n]   # keep it and ask again in the next run
        elif row:
            rows[int(n)] = row
    todo = choose(rows.values(), state["holds"], now) if may_read else []
    for number, row in sorted(rows.items()):
        n, head = str(number), row["head"]["sha"]
        old = state["holds"].get(n)
        if number in todo and api.left >= 150:   # always keep enough to save
            got = read_pull(api, number)
            if got:
                pr = dict(head=head, read=now, ranges=got[0], unclear=got[1])
            elif old and old["read"] and old["head"] == head and not old.get("failed"):
                # Nothing was pushed: keep its ranges and try again in an hour. An unclear one is due by then anyway.
                pr = dict(old, read=now if old["unclear"] else now - REREAD + 3600)
            else:
                pr = dict(head=head, read=now, ranges=[], unclear=everything(), failed=True)
        elif old and old["read"]:
            # Keep the last known ranges until its turn.
            pr = {k: v for k, v in old.items() if k != "moved"}
            if old["head"] != head:
                pr["moved"] = True
        else:
            pr = dict(head=head, read=0, ranges=[], unclear=everything())
        marks = [m.split("@", 1)[1] for m in reviewed if m.startswith(n + "@")]
        # A mark clears what a maintainer looked at, never a read that failed.
        if pr["read"] and not pr.get("failed") and any(len(m) >= 7 and pr["head"].startswith(m) for m in marks):
            pr = dict(pr, unclear=[])
        closes = re.findall(r"\b(?:close[sd]?|fix(?:e[sd])?|resolve[sd]?):?\s+#(\d+)\b",
                            row.get("body") or "", re.I)
        pulls[n] = dict(pr, actor=row["user"]["id"], closes=sorted({int(c) for c in closes}))
    return pulls


def read_issues(api, state, now):
    """Open issues. Checks leased ones that vanished, and owner comments on ones about to expire."""
    rows = {r["number"]: r for r in api.pages("issues?state=open&sort=created&direction=asc")}
    asked = looked = 0
    for item in state["leases"].values():
        n = item.get("issue")
        if n is None or "pr" in item:
            continue
        if n not in rows:
            asked += 1
            row = confirm(api, "issues", n) if asked <= CONFIRM else "unknown"
            if row == "unknown":
                # Stand in for the issue, so this run neither frees nor extends it for long.
                row = dict(number=n, title="claim " + team.hexes(scope(item)), user={"id": item["actor"]},
                           updated_at=datetime.fromtimestamp(now, timezone.utc).isoformat())
                item["expires"] = max(item["expires"], now + 900)
            if row:
                rows[n] = row
        if n in rows and item["expires"] <= now:
            looked += 1
            if looked > LOOKUPS:
                item["expires"] = now + 900
                continue
            since = datetime.fromtimestamp(now - HUMAN, timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
            try:
                last = [stamp(c, "created_at") for c in api.pages(f"issues/{n}/comments?since={since}", 10)
                        if c["user"]["id"] == item["actor"]]
            except Gone:
                last = []
            except ValueError:
                last = [now]   # over 1,000 comments in two days. Do not punish the owner.
            except subprocess.SubprocessError:
                item["expires"] = now + 900
                continue
            item["expires"] = max([item["expires"], *(t + HUMAN for t in last)])
    return list(rows.values())


def stamp(row, field="updated_at"):
    return int(datetime.fromisoformat(row[field].replace("Z", "+00:00")).timestamp())


def split_issues(rows):
    issues = [r for r in rows if "pull_request" not in r]
    return ([r for r in issues if r["title"].startswith(INBOX)],
            [r for r in issues if re.match(r"claim\s+CT[12]\b", r["title"], re.I)])


def incoming(state, boxes, now):
    """Requests from mailbox issues. The actor is always the issue's author, never the text."""
    batch = []
    state["cursors"] = {k: v for k, v in state["cursors"].items()
                        if k in {str(r["number"]) for r in boxes}}
    for row in boxes:
        number, body = str(row["number"]), row.get("body") or ""
        digest = hashlib.sha256(body.encode()).hexdigest()
        if state["cursors"].get(number) == digest or now - stamp(row) >= AGENT or len(body) > 65536:
            continue
        state["cursors"][number] = digest
        try:
            doc = json.loads(body)
        except (ValueError, RecursionError):
            continue
        if isinstance(doc, list) and 0 < len(doc) <= 32:
            # Nobody waits for a late grant, but a late renewal still counts.
            late = now - stamp(row) >= WAIT
            batch.extend(dict({k: v for k, v in obj.items() if k in FIELDS}, actor=row["user"]["id"])
                         for obj in doc if isinstance(obj, dict) and len(json.dumps(obj)) <= 4096
                         and not (late and obj.get("op") in ("next", "claim")))
    return batch


def tell(state, number, text, close=False):
    """Queue a reply with the decision itself, so a crash cannot lose either one."""
    state["notices"][str(number)] = dict(text=text, close=close, tries=0)


def refresh_issues(state, claims, pulls, now):
    """An issue claim lives while its issue is open and its owner posts within 48 hours."""
    rows = {r["number"]: r for r in claims}
    for version, item in list(state["leases"].items()):
        if "issue" not in item or "pr" in item:
            continue
        row = rows.get(item["issue"])
        linked = next((n for n, pr in pulls.items() if item["issue"] in pr["closes"]
                       and pr["actor"] == item["actor"]
                       and any(conflict(scope(item), x) for x in pr["ranges"])), None)
        if linked:
            item.update(pr=int(linked), submitted=now)
        elif not row:
            drop(state, now, version, "issue closed")
        elif read_title(row) != scope(item):
            drop(state, now, version, "issue title changed")
        elif item["expires"] <= now:
            drop(state, now, version, "expired")
            tell(state, item["issue"], QUIET, close=True)


QUIET = ("Released after 48 hours without activity from its owner. Your notes stay here. "
         "Reopen the issue to ask for the range again.")


def read_title(row):
    try:
        return team.parse(row["title"])
    except ValueError:
        return None


def issue_claims(board, claims):
    """People claim with a plain issue. Answer each one with a comment."""
    state = board.state
    held = {x.get("issue") for x in state["leases"].values()}
    for row in sorted(claims, key=lambda r: r["number"]):
        n, area = row["number"], read_title(row)
        if n in held or str(n) in state["notices"]:
            continue
        if not area:
            tell(state, n, "Not reserved. Name the issue `claim CT1 START-END` with two US hex "
                 "addresses, end excluded. Then reopen it.", close=True)
            continue
        if state["paused"] or not board.grants or "not been read yet" in board.busy(area):
            continue   # leave it open and answer in a later run
        if board.now - stamp(row) >= HUMAN:
            tell(state, n, QUIET, close=True)
            continue
        linked = next((int(k) for k, pr in board.pulls.items() if n in pr["closes"]
                       and pr["actor"] == row["user"]["id"]
                       and any(conflict(area, x) for x in pr["ranges"])), None)
        result = board.attempt(dict(op="claim", id=f"issue-{n}-{stamp(row)}-{area[1]:x}", worker=f"issue-{n}",
                                    run=f"issue-{n}", actor=row["user"]["id"], human=True, issue=n,
                                    game=area[0], start=area[1], end=area[2], pr=linked))
        if result["status"] == "granted":
            tell(state, n, f"Reserved {team.hexes(area)} for you. Comment at least every 48 hours to "
                 f"keep it, and put `Closes #{n}` in your PR. Close this issue to release it.")
        else:
            tell(state, n, f"Not reserved. {result['reason']}. Pick another range, or reopen this "
                 "issue later.", close=True)


def update(state, rows, pulls, base, now, paused, grants=True, release=None, root=ROOT):
    """Every decision of one run. No network."""
    boxes, claims = split_issues(rows)
    state.update(paused=paused, main=base, holds=pulls, learning=1)
    refresh_issues(state, claims, pulls, now)
    requests = incoming(state, boxes, now)
    wants = any(r.get("op") == "next" for r in requests)
    board = Board(state, base, now, team_ranges.candidates(root) if wants else [],
                  lambda *area: team_ranges.blocked(root, *area), pulls, grants)
    if release:
        version, reason = release
        if version not in state["leases"]:
            raise ValueError("No such assignment to release")
        item = state["leases"][version]
        drop(state, now, version, "maintainer: " + clean_summary(reason))
        if "issue" in item:
            tell(state, item["issue"], "A maintainer released this range. " + clean_summary(reason), close=True)
            claims = [r for r in claims if r["number"] != item["issue"]]
    # Current owners first, so new work can never crowd out a renewal.
    for req in sorted(requests, key=lambda r: r.get("op") in ("next", "claim")):
        try:
            board.attempt(req)
        except ValueError:
            continue   # Nobody to answer. The request had no usable name or ID.
    issue_claims(board, claims)


def deliver(api, state):
    """Post saved replies, a few per run. A crash here repeats a comment at worst."""
    for number, item in list(state["notices"].items())[:REPLIES]:
        if api.left < 20:   # keep enough to save what was said
            return
        try:
            if not item.get("said"):
                api.call(f"issues/{number}/comments", "POST", {"body": item["text"]})
                item["said"] = True
            if item["close"]:
                api.call(f"issues/{number}", "PATCH", {"state": "closed", "state_reason": "not_planned"})
        except (Gone, subprocess.SubprocessError):
            item["tries"] += 1
            if item["tries"] < 5:
                continue
        del state["notices"][number]


def cycle(api, paused, base, reviewed=(), release=None):
    """One full pass. Returns False if another coordinator saved first."""
    if api.call("commits/main")["sha"] != base:
        raise ValueError("Main moved. The next run will use it.")
    left = api.call("/rate_limit")["resources"]["core"]["remaining"]
    if left < STOP:
        raise ValueError("GitHub requests are nearly used up. Waiting for the reset.")
    now = int(time.time())   # one clock reading, so every step agrees on what expired
    parent, state = load(api)
    before = json.dumps(state, sort_keys=True)
    rows = read_issues(api, state, now)
    pulls = read_pulls(api, state, reviewed, now, left >= READ)
    update(state, rows, pulls, base, now, paused, left >= SAVE, release)
    if api.call("commits/main")["sha"] != base:
        raise ValueError("Main moved during the check. Nothing was granted.")
    if json.dumps(state, sort_keys=True) != before:
        try:
            parent = persist(api, parent, state)
        except subprocess.SubprocessError:
            if api.tip() != parent:
                return False
            raise
    if state["notices"]:
        deliver(api, state)
        persist(api, parent, state)
    print(f"{len(state['leases'])} assignments, {len(pulls)} open PRs, paused={paused}")
    return True


def main():
    mode = os.getenv("TAXI_QUEUE", "")
    if (mode not in ("on", "paused") or os.getenv("GITHUB_REPOSITORY") != REPO
            or os.getenv("GITHUB_REF") != "refs/heads/main"):
        raise SystemExit("The queue only runs on upstream main with TAXI_QUEUE set to on or paused.")
    api = GitHub(limit=400)
    if api.call("")["private"]:
        raise SystemExit("The repository is private. Actions would cost money, so the queue stops.")
    base = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=ROOT, text=True).strip()
    version = os.getenv("TAXI_RELEASE", "").strip()
    release = (version, os.getenv("TAXI_REASON", "").strip() or "No reason given") if version else None
    for _ in range(3):
        if cycle(api, mode == "paused", base, os.getenv("TAXI_REVIEWED", "").split(), release):
            return
    raise SystemExit("Another run saved first. The next run will retry.")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, subprocess.SubprocessError) as e:
        sys.exit(f"Stopped. {e}")
