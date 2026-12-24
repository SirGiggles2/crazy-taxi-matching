"""Scoped learning records for the team board. No network, builds or file access."""
from copy import deepcopy
import json
import re

IMAGE_BYTES = {"ct1": 1468208, "ct2": 1452148}
TOKEN = r"[A-Za-z0-9_][A-Za-z0-9_.:@+-]{0,95}"
SHA = r"[a-fA-F0-9]{40}"
DIGEST = r"[a-fA-F0-9]{64}"
COMMON = {"op", "id", "actor", "worker", "run", "game", "base", "evidence", "observed"}
SCOPE = {"function", "start", "compiler", "flags", "source"}
REPORT = SCOPE | {"twin", "tag", "symptom", "idea", "before", "after", "next"}
CHECK = SCOPE | {"finding", "verdict", "note"}


def _text(req, key, pattern=None, limit=320):
    val = req.get(key)
    if (not isinstance(val, str) or not val.strip() or len(val) > limit
            or val.strip() != val or not val.isprintable()
            or pattern and not re.fullmatch(pattern, val)):
        raise ValueError(f"Invalid {key}")
    return val


def _number(value, key, minimum=0):
    if type(value) is not int or not minimum <= value <= 2**53 - 1:
        raise ValueError(f"Invalid {key}")
    return value


def _events(state):
    for item in state.get("findings", {}).values():
        yield item
        yield from item["checks"]


def validate(req, now):
    _number(now, "now")
    if not isinstance(req, dict):
        raise ValueError("Expected a finding request")
    op = _text(req, "op", "report|verify-finding|handoff")
    verify = op == "verify-finding"
    if set(req) - COMMON - (CHECK if verify else REPORT):
        raise ValueError("Unknown finding field")
    for field in ("id", "run", "worker"):
        _text(req, field, TOKEN)
    _number(req.get("actor"), "actor", 1)
    game = _text(req, "game", "ct1|ct2")
    event = dict(req, at=now)
    event["base"] = _text(req, "base", SHA).lower()
    event["evidence"] = _text(req, "evidence", DIGEST).lower()
    if "observed" in req and _number(req["observed"], "observed") > now:
        raise ValueError("Future evidence")
    if not verify or "start" in req:
        start = int(_text(req, "start", r"[0-9a-fA-F]{8}"), 16)
        if start % 2 or not 0 <= start - 0x0C010000 < IMAGE_BYTES[game]:
            raise ValueError("Invalid US start")
        event["start"] = f"{start:08x}"
    for field in ("function", "compiler", "flags"):
        if not verify or field in req:
            _text(req, field, TOKEN if field == "function" else None)
    if "source" in req:
        event["source"] = _text(req, "source", SHA).lower()
    if verify:
        _text(req, "finding", TOKEN)
        _text(req, "verdict", "confirm|dispute")
        _text(req, "note")
    else:
        for key in ("symptom", "idea"):
            _text(req, key)
        for key in ("before", "after"):
            _number(req.get(key), key)
        if op == "handoff" or "next" in req:
            _text(req, "next")
        for key in ("twin", "tag"):
            if key in req:
                _text(req, key, TOKEN)
    for key in ("symptom", "idea", "note", "next", "flags"):
        if re.search(r"(?i)(?:[a-z]:[\\/]|/(users|home)/|https?://|(?:\b[0-9a-f]{2,4}\s+){5})", event.get(key, "")):
            raise ValueError("Do not publish paths, links or game bytes")
    return event


def _review(item, event):
    if not item:
        raise ValueError("Unknown finding")
    for key in SCOPE | {"base", "game"}:
        if key in event and event[key] != item.get(key):
            raise ValueError(f"Finding scope mismatch for {key}")
    if event.get("observed", event["at"]) < item["at"]:
        raise ValueError("Evidence predates the finding")
    for prev in (item, *item["checks"]):
        if prev["worker"].casefold() == event["worker"].casefold():
            raise ValueError("Use a different worker for each check")
        if prev["at"] > event["at"]:
            raise ValueError("Stale verification")


def apply(state, req, now):
    """Apply one authenticated request. The caller owns base freshness and serialization."""
    if not isinstance(state, dict) or state.get("offline"):
        raise ValueError("A live board is required")
    event = validate(req, now)
    # Bound board growth without dropping earlier evidence or blocking renewals.
    if len(json.dumps(state.get("findings", {}))) > 2000000:
        raise ValueError("Archive the findings before adding more")
    if event["id"] in state.get("findings", {}):
        raise ValueError("Reused id")
    for prev in _events(state):
        for field in ("id", "run", "evidence"):
            if prev[field] == event[field]:
                raise ValueError(f"Reused {field}")
    if event["op"] == "verify-finding":
        item = state.get("findings", {}).get(event["finding"])
        _review(item, event)
        item["checks"].append(event)
        if event["verdict"] == "dispute":
            item["status"] = "disputed"
        elif item["status"] != "disputed":
            item["status"] = "verified"
    else:
        item = dict(event, status="reported", checks=[])
        state.setdefault("findings", {})[event["id"]] = item
    return deepcopy(item)


def summaries(state):
    """Public, detached summaries. A verified observation never grants build credit."""
    return [{**{k: v for k, v in item.items() if k != "checks"},
             "checks": len(item["checks"])}
            for item in sorted(state.get("findings", {}).values(), key=lambda i: (i["at"], i["id"]))]


def for_assignment(state, lease):
    """Up to ten current reports in the assigned half-open range."""
    return [
        row for row in summaries(state)
        if row["game"] == lease["game"] and row["base"] == lease["base"]
        and lease["start"] <= int(row["start"], 16) < lease["end"]
    ][-10:]


def search(state, term):
    """Literal, case-insensitive search including twins, flags and review notes."""
    if not isinstance(term, str):
        raise ValueError("Expected a text search")
    needle = term.strip().casefold()

    def matches(item):
        rows = (item, *item["checks"])
        return any(needle in str(value).casefold() for row in rows
                   for key, value in row.items() if key != "checks")

    return [summary for summary in summaries(state)
            if matches(state["findings"][summary["id"]])]


def export_jsonl(state):
    """Export public events. Replay reconstructs status instead of trusting a status field."""
    lines = []
    for event in _events(state):
        row = {k: v for k, v in event.items() if k not in ("checks", "status")}
        lines.append(json.dumps(row, sort_keys=True, allow_nan=False) + "\n")
    return "".join(lines)


def _unique_fields(pairs):
    out = dict(pairs)
    if len(out) != len(pairs):
        raise ValueError("Duplicate field")
    return out


def import_jsonl(text):
    """Build a fresh, offline-only view. Never merge imported identities into a live board."""
    if not isinstance(text, str):
        raise ValueError("Expected JSONL text")
    state = {"findings": {}}
    for number, line in enumerate(text.splitlines(), 1):
        if line.strip():
            try:
                row = json.loads(line, object_pairs_hook=_unique_fields)
                if not isinstance(row, dict):
                    raise ValueError("Expected an event object")
                now = row.pop("at", None)
                apply(state, row, now)
            except ValueError as exc:
                raise ValueError(f"Line {number}: {exc}") from exc
    state["offline"] = True
    return state
