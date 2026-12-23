#!/usr/bin/env python3
"""The coordinator. A GitHub Action runs it from main. It reads issues and PRs as data only."""
from datetime import datetime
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
from team_github import GitHub, INBOX, REF, REPO
import team_ranges
from team_state import AGENT, HUMAN, WAIT, Board, clean_summary, conflict, drop, empty, scope

FIELDS = {"op", "id", "worker", "run", "game", "start", "end", "human", "pr", "version", "summary"}
NEW_PULLS = 5       # PRs to read per run. The rest stay on hold until a later run.
FILE_READS = 30     # clipped files to fetch per PR
STOP, SAVE = 60, 250  # requests left when we stop, and when we only serve current owners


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


def read_pull(api, number):
    """Ranges of one PR. A huge or unreadable PR goes on hold and never stops the queue."""
    reads = 0

    def read(path, *pages):
        nonlocal reads
        if pages:
            return [list(api.pages(path.split("?")[0]))]
        if path.startswith("contents/"):
            reads += 1
            if reads > FILE_READS:
                raise ValueError("Too many clipped files.")
        return api.call(path)

    try:
        holds = team.pull_holds(number, read)
    except (ValueError, subprocess.CalledProcessError):
        return [], everything()
    return ([list(s) for s, problem in holds if not problem],
            [list(s) for s, problem in holds if problem])


def read_pulls(api, state, reviewed):
    """Reuse a PR's ranges until its head or main moves. `reviewed` holds NUMBER@HEAD marks."""
    rows = list(api.pages("pulls?state=open&sort=created&direction=asc"))
    now, pulls = int(time.time()), {}

    def cached(row):
        old = state["holds"].get(str(row["number"]))
        return old if old and old["head"] == row["head"]["sha"] and old["read"] else None

    todo = [r["number"] for r in rows if not cached(r)][:NEW_PULLS]
    # A hold can come from a passing GitHub error, so retry one old one per run.
    again = [r for r in rows if cached(r) and cached(r)["unclear"] and now - cached(r)["read"] >= 3600]
    todo += [r["number"] for r in sorted(again, key=lambda r: cached(r)["read"])[:1]]
    for row in rows:
        n, head = str(row["number"]), row["head"]["sha"]
        if row["number"] in todo:
            ranges, unclear = read_pull(api, row["number"])
            pr = dict(head=head, read=now, ranges=ranges, unclear=unclear)
        else:
            pr = cached(row) or dict(head=head, read=0, ranges=[], unclear=everything())
        marks = [m.split("@", 1)[1] for m in reviewed if m.startswith(n + "@")]
        if pr["read"] and any(len(m) >= 7 and head.startswith(m) for m in marks):
            pr = dict(pr, unclear=[])
        closes = re.findall(r"\b(?:close[sd]?|fix(?:e[sd])?|resolve[sd]?):?\s+#(\d+)\b",
                            row.get("body") or "", re.I)
        pulls[n] = dict(pr, actor=row["user"]["id"], closes=sorted({int(c) for c in closes}))
    return pulls


def stamp(row):
    return int(datetime.fromisoformat(row["updated_at"].replace("Z", "+00:00")).timestamp())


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
    """An issue claim lives while its issue is open and somebody posts within 48 hours."""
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
        else:
            item["expires"] = max(item["expires"], stamp(row) + HUMAN)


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
        if state["paused"] or not board.grants:
            continue
        if board.now - stamp(row) >= HUMAN:
            tell(state, n, "Released after 48 hours without activity. Your notes stay here. "
                 "Reopen the issue to ask for the range again.", close=True)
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
    state.update(paused=paused, main=base, holds=pulls)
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
    """Post saved replies. A crash here repeats a comment at worst."""
    for number, item in list(state["notices"].items()):
        try:
            if not item.get("said"):
                api.call(f"issues/{number}/comments", "POST", {"body": item["text"]})
                item["said"] = True
            if item["close"]:
                api.call(f"issues/{number}", "PATCH", {"state": "closed", "state_reason": "not_planned"})
        except subprocess.CalledProcessError:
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
    parent, state = load(api)
    before = json.dumps(state, sort_keys=True)
    rows = list(api.pages("issues?state=open&sort=created&direction=asc"))
    pulls = read_pulls(api, state, reviewed)
    update(state, rows, pulls, base, int(time.time()), paused, left >= SAVE, release)
    if api.call("commits/main")["sha"] != base:
        raise ValueError("Main moved during the check. Nothing was granted.")
    if json.dumps(state, sort_keys=True) != before:
        try:
            parent = persist(api, parent, state)
        except subprocess.CalledProcessError:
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
