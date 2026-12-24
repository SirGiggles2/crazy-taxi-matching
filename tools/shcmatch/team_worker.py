"""Keep one local agent busy: take a range, run it, check in, hand it over, repeat. Linux or WSL."""
import contextlib
import json
import os
from pathlib import Path
import re
import shutil
import signal
import subprocess
import threading
import time
import uuid

from team_client import Refused
from team_learning import for_assignment
from team_github import REPO
from team_state import AGENT, NAME, clean_summary, conflict, scope

UPSTREAM = f"https://github.com/{REPO}.git"
HOME = Path.home() / ".local/state/crazy-taxi/workers"
RENEW = 15 * 60     # seconds between check-ins
RETRY = 60          # after a check-in nobody answered
MARGIN = 5 * 60     # stop this long before the last confirmed claim ends
POLL = 2
GRACE = 10          # seconds the agent gets to end by itself
SUBMIT_TRIES, SUBMIT_WAIT = 8, 120
KEEP_ENV = ("PATH", "HOME", "USER", "LANG", "LC_ALL", "TERM")


def clock():
    """Seconds that keep counting while a laptop sleeps, whatever the wall clock says."""
    return time.clock_gettime(time.CLOCK_BOOTTIME)


def say(text):
    """Print, unless the terminal is gone. A closed window must not stop the clean-up."""
    with contextlib.suppress(OSError, ValueError):
        print(text, flush=True)


class Signals:
    """While an agent runs, a stop request is only noted, so nothing can interrupt the clean-up."""
    quiet = asked = False

    @classmethod
    def handle(cls, *_):
        if cls.quiet:
            cls.asked = True
        else:
            raise KeyboardInterrupt

    @classmethod
    @contextlib.contextmanager
    def hold(cls):
        """Finish this step even if we are told to stop twice."""
        cls.quiet = True
        try:
            yield
        finally:
            cls.quiet = False


def save(path, value):
    temp = path.with_suffix(".tmp")
    temp.write_text(json.dumps(value, indent=2, sort_keys=True) + "\n", encoding="utf8")
    temp.replace(path)


def git(*args, cwd=None):
    env = {k: os.environ[k] for k in KEEP_ENV if k in os.environ}
    return subprocess.run(["git", "-c", "core.hooksPath=/dev/null", *map(str, args)], cwd=cwd, timeout=300,
                          env=dict(env, GIT_TERMINAL_PROMPT="0"), stdin=subprocess.DEVNULL,
                          capture_output=True, check=True).stdout


def checkout(cache, tree, base):
    """A clean copy of upstream at the exact commit of the assignment. No push address is set."""
    if not re.fullmatch("[0-9a-f]{40}", base):
        raise ValueError("Bad base commit in the assignment.")
    if not cache.exists():
        git("init", "-q", "--bare", cache)
    git("-C", cache, "worktree", "prune")
    git("-C", cache, "fetch", "-q", "--no-tags", UPSTREAM, base)
    git("-C", cache, "worktree", "add", "-q", "--detach", tree, base)


def pack(cache, tree, base, patch):
    """Save every change as one patch, then remove the copy. Ignored files hold game data and go too."""
    git("-c", "core.excludesFile=/dev/null", "add", "-A", cwd=tree)
    patch.write_bytes(git("diff", "--cached", "--binary", "--no-ext-diff", "--no-textconv", "--no-color",
                          base, cwd=tree))
    if any(line.startswith(b"160000") for line in git("ls-files", "-s", cwd=tree).splitlines()):
        raise ValueError("it holds another git repository.")
    seen = git("reflog", "show", "--format=%H", "HEAD", cwd=tree).decode().split()
    if git("rev-list", "-1", *seen, "--not", "HEAD", "--branches", cwd=tree):
        raise ValueError("it has commits that are on no branch.")
    git("-C", cache, "worktree", "remove", "--force", tree)


class Lease:
    """One assignment. Checks in on a side thread so the agent never has to stop for it."""

    def __init__(self, item, asked, send):
        self.item, self.send = item, send
        self.ends = asked + AGENT       # counted from before we asked, so never too late
        self.due = asked + RENEW
        self.lost, self.busy = "", False

    def request(self, op, **more):
        keep = {k: self.item[k] for k in ("worker", "run", "version")}
        return self.send(dict(keep, op=op, **more))

    def renew(self):
        asked = clock()
        try:
            if self.request("renew")["status"] != "granted":
                raise ValueError("Unexpected answer.")
            self.ends, self.due = asked + AGENT, asked + RENEW
        except Refused as e:
            self.lost = str(e)
        except Exception as e:   # no answer, or no network. The old end time still counts.
            say(f"Check-in failed, trying again: {e}")
            self.due = clock() + RETRY
        finally:
            self.busy = False

    def tick(self):
        """Returns a reason to stop working, or an empty string."""
        if self.lost:
            return "Claim lost: " + self.lost
        if clock() >= self.ends - MARGIN:
            return "No confirmed check-in for too long."
        if clock() >= self.due and not self.busy:
            self.busy = True
            threading.Thread(target=self.renew, daemon=True).start()
        return ""


def family(mark):
    """Every live process that inherited this job's own TEAM_RESULT, whatever group it moved to."""
    found = []
    for path in Path("/proc").glob("[0-9]*/environ"):
        with contextlib.suppress(OSError):
            if mark in path.read_bytes().split(b"\0"):
                found.append(int(path.parent.name))
    return found


def stop_all(proc, mark):
    """End the agent and everything it started."""
    for sig, wait in ((signal.SIGTERM, GRACE), (signal.SIGKILL, 10)):
        end = clock() + wait
        while True:
            with contextlib.suppress(ProcessLookupError):
                os.killpg(proc.pid, sig)
            left = family(mark)
            for pid in left:
                with contextlib.suppress(ProcessLookupError):
                    os.kill(pid, sig)
            if proc.poll() is not None and not left:
                return
            if clock() >= end:
                break
            time.sleep(0.05 if sig == signal.SIGKILL else 0.2)
    say(f"Could not stop every process of the agent: {family(mark)}")


def supervise(command, tree, env, lease, deadline, log):
    """Run the agent. Returns only if it finished by itself with status zero."""
    mark = b"TEAM_RESULT=" + os.fsencode(env["TEAM_RESULT"])
    Signals.asked, Signals.quiet = False, True
    try:
        with log.open("ab") as out:
            proc = subprocess.Popen(command, cwd=tree, env=env, stdin=subprocess.DEVNULL,
                                    stdout=out, stderr=out, start_new_session=True)
        try:
            while proc.poll() is None:
                if Signals.asked:
                    raise KeyboardInterrupt
                why = lease.tick() or ("Time is up." if clock() >= deadline else "")
                if why:
                    raise ValueError(why)
                time.sleep(POLL)
            if proc.returncode:
                raise ValueError(f"The agent exited with status {proc.returncode}. See {log}")
        finally:
            stop_all(proc, mark)
    finally:
        Signals.quiet = False
    if Signals.asked:
        raise KeyboardInterrupt


def outcome(path):
    """What the agent says it did. Read as data."""
    if not path.is_file() or path.stat().st_size > 8192:
        raise ValueError("The agent did not write a small TEAM_RESULT file.")
    data = json.loads(path.read_text(encoding="utf8"))
    if not isinstance(data, dict) or set(data) - {"summary", "pr"} or not data.get("summary"):
        raise ValueError("TEAM_RESULT needs a summary and optionally a pr number.")
    clean_summary(data["summary"])
    if "pr" in data and (type(data["pr"]) is not int or data["pr"] <= 0):
        raise ValueError("pr must be a positive number.")
    return data


def facts(tree, item, board):
    """Names in the range and what earlier workers said about it."""
    lines = (tree / f"{item['game']}-us/functions.txt").read_text(encoding="utf8").splitlines()
    names = []
    for line in lines:
        kind, addr, size, name = (line.split() + [""] * 4)[:4]
        if kind == "F" and int(addr, 16) < item["end"] and int(addr, 16) + max(2, int(size)) > item["start"]:
            names.append(name)
    earlier = [h["reason"] for h in board.get("history", []) if conflict(scope(h), scope(item))]
    return dict(worker=item["worker"], version=item["version"], game=item["game"], base=item["base"],
                start=f"{item['start']:08X}", end=f"{item['end']:08X}", functions=names, earlier=earlier,
                findings=for_assignment(board, item))


def hand_over(lease, data):
    """Submit a PR or give the range back. An unanswered submit is never followed by a release."""
    why = lease.tick()
    if why:
        raise ValueError(why)
    if "pr" not in data:
        return lease.request("release", summary=data["summary"])["status"]
    for _ in range(SUBMIT_TRIES):
        answer = lease.request("submit", pr=data["pr"])
        if answer["status"] == "submitted":
            return "submitted"
        say(answer.get("reason", "Waiting"))
        end = clock() + SUBMIT_WAIT
        while clock() < end:
            why = lease.tick()
            if why:
                raise ValueError(why)
            time.sleep(POLL)
    raise ValueError(f"PR #{data['pr']} was not accepted yet. Run submit by hand before the hour ends.")


def job(command, home, lease, deadline, client):
    """One assignment from checkout to handover. Files stay in `folder` whatever happens."""
    item = lease.item
    folder = home / "jobs" / (time.strftime("%Y%m%d-%H%M%S-") + item["version"])
    tree, cache, state = folder / "worktree", home / "base.git", dict(lease=item, status="working")
    say(f"{item['game'].upper()} {item['start']:08X}-{item['end']:08X}. Files: {folder}")
    env = {k: v for k, v in os.environ.items() if k in KEEP_ENV or k.startswith("TAXI_")}
    env.update(SHCWORK=str(home / "shc"), TEAM_INPUT=str(folder / "input.json"),
               TEAM_RESULT=str(folder / "result.json"))
    try:
        folder.mkdir(parents=True)
        save(folder / "checkpoint.json", state)
        checkout(cache, tree, item["base"])
        save(folder / "input.json", facts(tree, item, client.board()))
        supervise(command, tree, env, lease, deadline, folder / "agent.log")
        data = outcome(folder / "result.json")
    except BaseException as e:
        state.update(status="stopped", why=str(e) or type(e).__name__)
        if not lease.lost and clock() < lease.ends - MARGIN:
            try:
                say("Giving the range back. This can take a few minutes.")
                with Signals.hold():
                    lease.request("release")
                state["status"] = "stopped and released"
            except Exception as problem:
                say(f"Release not confirmed: {problem}. It ends by itself within the hour.")
        with contextlib.suppress(OSError):
            save(folder / "checkpoint.json", state)
        raise
    state.update(data, status="handing over")
    with contextlib.suppress(OSError):    # a full disk must not stop the handover
        save(folder / "checkpoint.json", state)
    state["status"] = hand_over(lease, data)
    with contextlib.suppress(OSError):
        save(folder / "checkpoint.json", state)
    try:
        pack(cache, tree, item["base"], folder / "work.patch")
    except (OSError, ValueError, subprocess.SubprocessError) as e:
        say(f"Kept the full copy in {tree}: {e}")
    say(f"{state['status']}: {data['summary']}")


def pause_file(worker):
    if not NAME.fullmatch(worker):
        raise ValueError("Use letters, digits, dots, dashes or underscores for the worker name.")
    return HOME / worker / "pause"


def pause(worker):
    path = pause_file(worker)
    if not path.parent.is_dir():
        raise ValueError(f"No worker loop named {worker} ran on this machine.")
    path.touch()
    say(f"{worker} finishes its current range, then stops.")


@contextlib.contextmanager
def only_one(home):
    import fcntl
    with (home / "lock").open("w") as f:
        try:
            fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            raise ValueError("This worker is already running here. Use another name.") from None
        yield


def run(worker, game, jobs, minutes, command, client):
    """Take work until a limit, a pause or a failure. A failure stops the loop so it cannot burn the queue."""
    if not hasattr(os, "killpg") or not hasattr(time, "CLOCK_BOOTTIME"):
        raise ValueError("The worker loop needs Linux or WSL.")
    program = shutil.which(command[0]) if command else None
    if not program or jobs < 1 or minutes <= 0:
        raise ValueError("Give positive limits and a program after --, for example -- tools/shcmatch/agent.sh claude -p")
    command = [os.path.abspath(program), *command[1:]]
    home = pause_file(worker).parent
    (home / "shc").mkdir(parents=True, exist_ok=True, mode=0o700)
    deadline = clock() + minutes * 60

    Signals.quiet = Signals.asked = False
    before = {s: signal.getsignal(s) for s in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP)}
    for s, old in before.items():
        if old != signal.SIG_IGN:      # nohup asks us to ignore a closing terminal
            signal.signal(s, Signals.handle)
    try:
        with only_one(home):
            pause_file(worker).unlink(missing_ok=True)
            done, nap, silent = 0, 60, 0
            while done < jobs and clock() < deadline and not pause_file(worker).exists():
                asked = clock()
                request = dict(op="next", worker=worker, run=uuid.uuid4().hex, game=game)
                try:
                    answer = client.send(request)
                    silent = 0
                except Refused:
                    raise
                except BaseException as e:
                    say("No answer. Making sure no range stays reserved for us.")
                    with Signals.hold():
                        client.abandon(request)
                    silent += 1
                    if silent > 5 or not isinstance(e, Exception):
                        raise
                    answer = dict(status="wait", reason=str(e))
                if answer["status"] == "granted":
                    job(command, home, Lease(answer["lease"], asked, client.send), deadline, client)
                    done, nap = done + 1, 60
                    continue
                say(f"Nothing to do: {answer.get('reason')}. Asking again in {nap} seconds.")
                until = min(clock() + nap, deadline)
                while clock() < until and not pause_file(worker).exists():
                    time.sleep(POLL)
                nap = min(nap * 2, 900)
            say(f"Finished. {done} ranges handled.")
            return 0
    finally:
        for s, old in before.items():
            signal.signal(s, old)
