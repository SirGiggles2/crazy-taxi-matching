"""Send requests to the coordinator. Workers on one machine share one public mailbox issue."""
import contextlib
import json
import os
from pathlib import Path
import subprocess
import sys
import time
import uuid

from team_github import GitHub, Gone, INBOX
from team_state import NAME, WAIT, clean_summary, ident

POLL = 12


def write(path, data):
    temp = path.with_suffix(".tmp-" + uuid.uuid4().hex)
    temp.write_text(json.dumps(data, sort_keys=True), encoding="utf8")
    temp.replace(path)


def read(path):
    return json.loads(path.read_text(encoding="utf8"))


class Refused(ValueError):
    """The coordinator answered no. Silence is a plain ValueError."""


@contextlib.contextmanager
def locked(path):
    """One process at a time, on Windows and Linux."""
    with path.open("a+b") as f:
        if os.name == "nt":
            import msvcrt
            while True:
                f.seek(0)
                try:
                    msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
                    break
                except OSError:
                    time.sleep(0.2)
            try:
                yield
            finally:
                f.seek(0)
                msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1)
        else:
            import fcntl
            fcntl.flock(f, fcntl.LOCK_EX)
            yield


class Client:
    def __init__(self, api=None, home=None):
        self.api = api or GitHub(limit=1000)
        self.actor = self.api.call("/user")["id"]
        self.home = Path(home or Path.home() / ".local/state/crazy-taxi/mail") / str(self.actor)
        self.home.mkdir(parents=True, mode=0o700, exist_ok=True)

    def board(self, age=10):
        """Workers on one machine share one download."""
        cache = self.home / "board.json"
        if cache.exists() and 0 <= time.time() - cache.stat().st_mtime < age:
            return read(cache)
        board = self.api.snapshot()
        write(cache, board)
        return board

    def publish(self, items):
        """Write one batch to our own issue. Call with the lock held."""
        path = self.home / "mailbox.json"
        box = read(path) if path.exists() else {}
        if box.get("number"):
            try:
                issue = self.api.call(f"issues/{box['number']}")
            except Gone:
                issue = dict(state="closed", title=box["title"], user={"id": self.actor})
            if issue["user"]["id"] != self.actor or issue["title"] != box["title"]:
                raise ValueError(f"Mailbox #{box['number']} is not ours any more. Delete {path} and retry.")
            if issue["state"] != "open":
                box = {}
        elif box:
            # We crashed while creating it. Look for it before making another.
            mine = [r for r in self.api.pages("issues?state=open")
                    if r["title"] == box["title"] and r["user"]["id"] == self.actor]
            box = dict(box, number=mine[0]["number"]) if mine else {}
        body = json.dumps([{k: v for k, v in r.items() if k != "actor"} for r in items])
        if box:
            self.api.call(f"issues/{box['number']}", "PATCH", {"body": body})
        else:
            box = {"title": INBOX + uuid.uuid4().hex}
            write(path, box)
            box["number"] = self.api.call("issues", "POST", dict(box, body=body))["number"]
        write(path, box)

    def flush(self, board, now):
        """Send waiting requests together. Never overwrite a batch before it is answered."""
        waiting = []
        for path in sorted(self.home.glob("request-*.json")):
            record = read(path)
            if ident(record["data"]) in board["replies"] or now - record["created"] >= WAIT:
                path.unlink()
            else:
                waiting.append((path, record))
        if not waiting or any(record.get("sent") for _, record in waiting):
            return
        for path, record in waiting[:12]:    # gh can time out after GitHub took it
            write(path, dict(record, tried=True))
        self.publish([record["data"] for _, record in waiting[:12]])
        for path, record in waiting[:12]:
            write(path, dict(record, sent=True))

    def send(self, request):
        """Ask, then wait for the saved answer. No answer means no permission."""
        req = dict(request, actor=self.actor, id=uuid.uuid4().hex)
        for key in ("worker", "run"):
            if not NAME.fullmatch(req[key]):
                raise ValueError(f"Use letters, digits, dots, dashes or underscores for {key}.")
        if req["op"] in ("report", "verify-finding", "handoff"):
            import team_learning
            team_learning.validate(req, int(time.time()))
            if len(json.dumps(req)) > 4096:
                raise ValueError("Shorten the finding")
        clean_summary(req.get("summary", ""))
        if req["op"] in ("next", "claim") and self.board()["paused"]:
            return dict(status="wait", reason="paused")
        write(self.home / f"request-{req['id']}.json", dict(data=req, created=time.time()))
        with contextlib.suppress(OSError):   # the terminal may be gone
            print("Request sent. Waiting for the coordinator.", file=sys.stderr, flush=True)
        end = time.monotonic() + WAIT
        while time.monotonic() < end:
            time.sleep(POLL)
            with locked(self.home / "lock"):
                board = self.board()
                answer = board["replies"].get(ident(req))
                self.flush(board, time.time())
            if answer:
                return self.accept(answer["result"], board)
        raise ValueError("No answer. You do not own anything new. Run status before retrying.")

    def abandon(self, request, wait=90):
        """We stopped waiting for a grant. Take the request back, or release what it was given."""
        def ours(item):
            return item["run"] == request["run"] and item["worker"] == request["worker"]
        sent = []
        with locked(self.home / "lock"):
            for path in self.home.glob("request-*.json"):
                record = read(path)
                if ours(record["data"]):
                    if record.get("sent") or record.get("tried"):
                        sent.append(ident(record["data"]))
                    else:
                        path.unlink()
        end = time.monotonic() + (wait if sent else 1)
        while time.monotonic() < end:
            with contextlib.suppress(ValueError, OSError, subprocess.SubprocessError):
                board = self.api.snapshot()
                lease = next((x for x in board["leases"].values() if x["actor"] == self.actor and ours(x)), None)
                if lease:
                    return self.send(dict(op="release", version=lease["version"], worker=lease["worker"],
                                          run=lease["run"]))
                if not sent or all(x in board["replies"] for x in sent):
                    return
            time.sleep(POLL if sent else 1)

    @staticmethod
    def accept(result, board):
        if result["status"] == "error":
            raise Refused(result["reason"])
        if result["status"] == "granted":
            lease = board["leases"].get(result["lease"]["version"])
            if not lease or ("pr" not in lease and lease["expires"] <= time.time()):
                raise Refused("That assignment already ended. Ask again.")
            reply = dict(result, lease=lease)
            if board.get("findings"):
                import team_learning
                reply["findings"] = [
                    row for row in team_learning.summaries(board)
                    if row["game"] == lease["game"] and row["base"] == lease["base"]
                    and lease["start"] <= int(row["start"], 16) < lease["end"]
                ][-10:]
            return reply
        return result
