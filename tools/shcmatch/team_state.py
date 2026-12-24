"""Queue rules with no network and no clock. The coordinator supplies actors and time."""
import hashlib
import re

from team_ranges import BASE, SIZES

NAME = re.compile(r"[A-Za-z0-9][A-Za-z0-9_.-]{0,63}")
AGENT, HUMAN = 3600, 48 * 3600   # seconds without a check-in
REPLY = 2 * 3600                 # keep answers longer than any request can be replayed
WAIT = 600                       # a worker stops waiting for an answer after this
ACCOUNT_LIMIT = 32
CLAIM_BYTES = 16 * 1024          # the largest queue row is 15,464 bytes
ACCOUNT_BYTES = 192 * 1024       # unsubmitted work, enough for 32 of the largest rows


def empty():
    return dict(schema=1, leases={}, replies={}, holds={}, cursors={}, notices={},
                cooldown={}, history=[], paused=False, main="")


def scope(x):
    return x["game"], x["start"], x["end"]


def conflict(a, b):
    return a[0] == b[0] and a[1] < b[2] and b[1] < a[2]


def ident(req):
    return f"{req['actor']}:{req['id']}"


def note(state, now, item, reason):
    state["history"].append(dict(time=now, worker=item["worker"], version=item["version"],
                                 game=item["game"], start=item["start"], end=item["end"], reason=reason))
    state["history"] = state["history"][-200:]


def drop(state, now, version, reason):
    note(state, now, state["leases"].pop(version), reason)


def reconcile(state, pulls, now):
    """Free finished and expired work. Needs the complete list of open PRs."""
    for key, item in list(state["leases"].items()):
        if "pr" in item:
            if str(item["pr"]) not in pulls:
                drop(state, now, key, "PR closed or merged")
        elif item["expires"] <= now:
            drop(state, now, key, "expired")
    state["cooldown"] = {k: v for k, v in state["cooldown"].items() if v > now}
    state["replies"] = {k: v for k, v in state["replies"].items() if v["until"] > now}


def clean_summary(text):
    if not isinstance(text, str) or len(text) > 300 or (text and not text.isprintable()):
        raise ValueError("Use one short public summary")
    if re.search(r"(?i)([a-z]:[\\/]|/(home|users|mnt)/|://|www\.|[a-f0-9]{16}|(\b[0-9a-f]{2,4}\s+){5})", text):
        raise ValueError("Keep paths, links and raw data out of the summary")
    return text


class Board:
    """One pass over the queue. Requests run one at a time, so a range has one owner."""

    def __init__(self, state, base, now, tasks, blocked, pulls, grants=True):
        if not isinstance(pulls, dict):
            raise ValueError("Missing pull request snapshot")
        self.state, self.base, self.now = state, base, now
        self.tasks, self.blocked, self.pulls, self.grants = tasks, blocked, pulls, grants
        reconcile(state, pulls, now)

    def attempt(self, req):
        """Answer a request once. Replaying it returns the same answer."""
        if not isinstance(req, dict) or type(req.get("actor")) is not int:
            raise ValueError("Invalid request")
        for field in ("worker", "run", "id", "op"):
            if not isinstance(req.get(field), str) or not NAME.fullmatch(req[field]):
                raise ValueError("Invalid " + field)
        key = ident(req)
        previous = self.state["replies"].get(key)
        if previous:
            lease = previous["result"].get("lease")
            if lease and lease["version"] not in self.state["leases"]:
                return dict(status="error", reason="No longer current")
            return previous["result"]
        try:
            result = self.apply(req)
        except (ValueError, TypeError, KeyError, AttributeError) as exc:
            result = dict(status="error", reason=str(exc)[:160] if type(exc) is ValueError
                          else "Malformed request")
        self.state["replies"][key] = dict(result=result, until=self.now + REPLY)
        return result

    def busy(self, area, exclude=None):
        """Say who holds an overlapping range, or return an empty string."""
        for item in self.state["leases"].values():
            if conflict(area, scope(item)):
                return f"Taken by worker {item['worker']}"
        for num, pr in self.pulls.items():
            if num != exclude and any(conflict(area, held) for held in pr["ranges"]):
                return f"Overlaps PR #{num}"
        for num, pr in self.pulls.items():
            if num != exclude and any(conflict(area, held) for held in pr["unclear"]):
                return (f"PR #{num} has unclear ranges. A maintainer must review it" if pr["read"]
                        else f"PR #{num} has not been read yet. Try again soon")
        return ""

    def apply(self, r):
        if r["op"] in ("report", "verify-finding", "handoff"):
            import team_learning
            if r.get("base") != self.base:
                raise ValueError("Main changed. Refresh your evidence first.")
            item = team_learning.apply(self.state, r, self.now)
            return dict(status="recorded", finding=item["id"], trust=item["status"])
        if r["op"] in ("next", "claim"):
            return self.grant(r)
        item = self.state["leases"].get(r.get("version"))
        if not item or any(item[k] != r.get(k) for k in ("actor", "worker", "run")):
            raise ValueError("Expired or different assignment")
        if "pr" in item:
            raise ValueError("Under review")
        if r["op"] == "release" and "issue" in item:
            raise ValueError(f"Close issue #{item['issue']} to release it")
        if r["op"] == "release":
            why = clean_summary(r.get("summary", "")) or "released"
            # After a real try, `next` offers it to nobody for a day. Anyone can still claim it.
            self.state["cooldown"][repr(scope(item))] = self.now + (86400 if r.get("summary") else 3600)
            drop(self.state, self.now, item["version"], why)
            return dict(status="released")
        if r["op"] == "submit":
            pr = self.pulls.get(str(r["pr"]))
            if pr and (pr.get("moved") or not pr["read"]):
                return dict(status="wait", reason="That PR is new or just changed. Try again in ten minutes")
            if not pr or pr["actor"] != item["actor"] or not any(
                    conflict(scope(item), held) for held in pr["ranges"]):
                raise ValueError("Wrong PR author or range")
            item.update(pr=int(r["pr"]), submitted=self.now)
            return dict(status="submitted")
        if r["op"] == "renew":
            # Any overlapping PR is newer than this grant, so it cannot evict the owner.
            why = self.blocked(*scope(item))
            if why:
                raise ValueError("Main changed. " + why)
            item["expires"] = self.now + (HUMAN if item["human"] else AGENT)
            return dict(status="granted", lease=item.copy())
        raise ValueError("Unknown operation")

    def grant(self, r):
        s, now, actor, worker = self.state, self.now, r["actor"], r["worker"]
        if s["paused"] or not self.grants:
            return dict(status="wait", reason="paused" if s["paused"] else "GitHub requests are running low")
        game, exclude = r["game"], None
        if game not in (*SIZES, "both"):
            raise ValueError("Invalid game")
        active = [x for x in s["leases"].values() if x["actor"] == actor and "pr" not in x]
        if any(x["worker"] == worker for x in active):
            raise ValueError("Worker already owns a task")
        if len(active) >= ACCOUNT_LIMIT:
            return dict(status="wait", reason="account limit")
        if r["op"] == "claim":
            a, b = r["start"], r["end"]
            if (game not in SIZES or type(a) is not int or type(b) is not int
                    or not BASE <= a < b <= BASE + SIZES[game] or (a | b) & 1):
                raise ValueError("Invalid US range")
            if b - a > CLAIM_BYTES:
                raise ValueError(f"Claim at most {CLAIM_BYTES} bytes at a time")
            why = self.blocked(game, a, b)
            if why:
                raise ValueError(why)
            if r.get("pr") is not None:
                exclude = str(r["pr"])
                pr = self.pulls.get(exclude)
                if pr and (pr.get("moved") or not pr["read"]):
                    return dict(status="wait", reason="That PR is new or just changed. Try again in ten minutes")
                if not pr or pr["actor"] != actor or not any(conflict(scope(r), x) for x in pr["ranges"]):
                    raise ValueError("Only its author can adopt a PR that covers this range")
            why = self.busy(scope(r), exclude)
            if why:
                return dict(status="wait", reason=why)
            task = r
        else:
            task = next((t for t in self.tasks if game in ("both", t["game"])
                         and repr(scope(t)) not in s["cooldown"] and not self.busy(scope(t))), None)
            if not task:
                return dict(status="wait", reason="no available range")
        held = sum(x["end"] - x["start"] for x in active)
        if held + task["end"] - task["start"] > ACCOUNT_BYTES:
            return dict(status="wait", reason="account limit")
        human = r["op"] == "claim" and r.get("human") is True
        version = hashlib.sha256(f"{ident(r)}:{now}".encode()).hexdigest()[:24]
        item = dict(actor=actor, worker=worker, run=r["run"], version=version, base=self.base,
                    game=task["game"], start=task["start"], end=task["end"], human=human,
                    request=ident(r), expires=now + (HUMAN if human else AGENT))
        if exclude:
            item.update(pr=int(exclude), submitted=now)
        if "issue" in r:
            item["issue"] = r["issue"]
        s["leases"][version] = item
        return dict(status="granted", lease=item.copy())
