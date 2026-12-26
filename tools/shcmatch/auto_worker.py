#!/usr/bin/env python3
"""Plan offline by default. --dispatch posts public coordinator requests, never pushes."""
import argparse
import collections
import concurrent.futures
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import signal
import subprocess
import sys
import time
import uuid

ROOT = Path(__file__).resolve().parents[2]
TOOLS = Path("tools/shcmatch")
sys.path.insert(0, str(ROOT / TOOLS))
import asmjobs
import ct2exact
import team_ranges as ranges
from learn.history import compiler_key
from team_client import Client, locked, read, write
from team_state import scope

PY = sys.executable


def span(row):
    return "%08X-%08X" % (row["start"], row["end"])


def sources(root, game, locked_names):
    units, partials = [], {}
    for path in sorted((root / (game + "-us/src")).glob("*.c")):
        with path.open(encoding="latin1") as f:
            line = f.readline()
        match = re.match(r"/\* (@unit|Partial[^:]*:) ([0-9a-fA-F]{8})-([0-9a-fA-F]{8})", line)
        if not match or "+asmfunc" in line or "@data" in line:
            continue
        if locked_names.intersection(re.findall(r"\w+", path.read_text(encoding="latin1"))):
            continue
        lo, hi = int(match[2], 16), int(match[3], 16)
        if match[1] == "@unit":
            units.append((lo, hi, path.relative_to(root)))
        else:
            partials[lo, hi] = path.relative_to(root)
    return units, partials


def jobs(root, game, history, sort_first=False):
    """Only full queue ranges with a usable C starting point."""
    locks = read(root / TOOLS / "learn/benchmark.json")["functions"]
    names = set().union(*locks.values())
    other = "ct2" if game == "ct1" else "ct1"
    units, _ = sources(root, other, names)
    _, partials = sources(root, game, names)
    twins = collections.defaultdict(list)
    for pair in ranges._rows(root / "docs/findings/shared-code.tsv"):
        if pair["class"] in ("same", "moved"):
            addr = int(pair[other + "_addr"], 16)
            for lo, hi, path in units:
                if lo <= addr < hi:
                    twins[int(pair[game + "_addr"], 16)].append(path)
    found = list(asmjobs.discover(root, game)) if sort_first else []
    queue = ranges.candidates(root)
    listed = {scope(row) for row in queue}
    for (lo, hi), src in partials.items():
        if (game, lo, hi) in listed or ranges.blocked(root, game, lo, hi):
            continue
        # The coordinator accepts explicit whole-file ranges even when the TSV lags.
        functions = [p[3] for line in (root / (game + "-us/functions.txt")).read_text().splitlines()
                     if line.startswith("F ") and (p := line.split()) and lo <= int(p[1], 16) < hi]
        if functions:
            queue.append(dict(game=game, start=lo, end=hi, lane="partial", priority="queue",
                              names=" ".join(functions)))
    for row in queue:
        g, lo, hi = scope(row)
        if g != game or hi - lo > 16384 or names.intersection(row["names"].split()):
            continue
        partial = partials.get((lo, hi))
        donors = collections.Counter(p for a in twins if lo <= a < hi for p in twins[a])
        if not partial and not donors:
            continue
        src = partial or donors.most_common(1)[0][0]
        target = partial or Path(f"{game}-us/src/{game}_{lo:08x}.c")
        if not partial and ((root / target).exists() or any(a < hi and lo < b for a, b in partials)):
            continue
        kind = "partial" if partial else "twin"
        tier = row["priority"]
        stats = history.get((game, kind, row["lane"]), (0, 0))
        rate = stats[0] / stats[1] if stats[1] else 0
        found.append(dict(row, source=str(src), target=str(target), kind=kind,
                          reason=f"{tier}, {kind}, {len(donors)} donors, {rate:.3g} linked bytes/try",
                          rate=rate))
    return sorted(found, key=lambda j: (["ready", "shared", "queue"].index(j["priority"]), -j["rate"]))


def plan_id(root, row, budget, guided, sort_first=False):
    digest = hashlib.sha256(f"{budget}/{guided}/{sort_first}/{span(row)}/{row['names']}".encode())
    if row["kind"] == "kept":
        digest.update((root / TOOLS / "asmjobs.py").read_bytes())
    for path in [row["source"], TOOLS / "reword.py", TOOLS / "twinport.py",
                 TOOLS / "auto_worker.py", TOOLS / "port.py", TOOLS / "sortfirst.py",
                 row["game"] + "-us/functions.txt", row["game"] + "-us/symbols.txt"]:
        digest.update((root / path).read_bytes())
    tree = root / (row["game"] + "-us")
    if (tree / ".env").exists():
        header = (root / row["source"]).read_text(encoding="latin1").splitlines()[0]
        if row["kind"] == "twin":
            header = "+r01" if row["game"] == "ct1" else "+res00"
        digest.update(compiler_key(tree, header).encode())
    return row["game"] + "-" + digest.hexdigest()


def verify(lease, board, base, now):
    current = board["leases"].get(lease["version"])
    if (not current or current["expires"] <= now or "pr" in current or
            board["main"] != base or lease["base"] != base or
            any(current[k] != lease[k] for k in ("actor", "worker", "run", "game", "start", "end"))):
        raise RuntimeError("Lost claim or changed main. Preserving scratch files.")


def command(args, cwd, log, check, timeout=900):
    """Keep subprocesses in a private process group so loss of ownership stops compilers."""
    with log.open("wb") as out, log.with_suffix(".err").open("wb") as err:
        check()
        with subprocess.Popen(args, cwd=cwd, stdout=out, stderr=err, start_new_session=True) as p:
            end = time.monotonic() + timeout
            try:
                while p.poll() is None:
                    try:
                        p.wait(timeout=min(5, max(0.01, end - time.monotonic())))
                    except subprocess.TimeoutExpired:
                        check()
                        if time.monotonic() >= end:
                            raise TimeoutError(str(args[0]))
                check()
                return p.returncode
            finally:
                if p.poll() is None:
                    os.killpg(p.pid, signal.SIGKILL)


def linked(path, row):
    output = path.read_text(errors="replace")
    return (f"at {span(row)}, 0 halfwords differ" in output
            and not any(x in output for x in ("disagrees", "several addresses", "not written",
                                              "fixed address", "no address found")))


def attempt(repo, folder, row, check, budget, guided, sort_first=False):
    """All drafts and build outputs stay in this worker's private checkout."""
    if row["kind"] == "kept":
        if not sort_first:
            return "sort-first disabled"
        return asmjobs.attempt(repo, folder, row, check, budget, guided, command)
    game = row["game"]
    tree = repo / (game + "-us")
    target = repo / row["target"]
    log = folder / "port.log"
    def run(tool, *args, out):
        return command([PY, TOOLS / tool, *args], repo, folder / out, check)

    if row["kind"] == "twin":
        if run("twinport.py", row["source"], span(row), out="draft.c"):
            return "draft failed"
        if re.search("unsure |not found in the code", (folder / "draft.err").read_text(errors="replace")):
            return "unmapped addresses"
        check()
        shutil.copyfile(folder / "draft.c", target)
    else:
        text = target.read_text(encoding="latin1")
        header = re.sub(r"^/\* Partial[^:]*: (\w+-\w+)(?:, options)?", r"/* @unit \1", text)
        header = header.split("\n", 1)[0].replace(". */", " */") + "\n" + header.partition("\n")[2]
        check()
        target.write_text(header, encoding="latin1")

    def score():
        if run("port.py", tree, target, "-q", out="port.log") or not linked(log, row):
            return False
        return not run("port.py", tree, target, "-q", "-w", out="save.log") and linked(folder / "save.log", row)

    exact = score()
    if not exact and sort_first:
        best = folder / "best.c"
        run("sortfirst.py", game, target, "-o", best, "--budget", str(budget),
            *(["--history", folder / "tries.jsonl"] if guided else []), out="sortfirst.log")
        if best.exists():
            check()
            shutil.copyfile(best, target)
            exact = score()
        if not exact:
            return "no exact link"
    if not exact:
        functions = [n for n in row["names"].split() if re.fullmatch(r"\w+", n)
                     and re.search(r"\b" + re.escape(n) + r"\s*\(", target.read_text(encoding="latin1"))]
        for i, name in enumerate(functions[:budget // 4]):
            best = folder / f"best-{i}.c"
            options = [] if guided else ["--baseline"]
            code = run("reword.py", game, target, name, "-o", best, "-j", "1", "--seed", str(i + 1),
                "--history", folder / "tries.jsonl", "--max-compiles",
                str(budget // min(len(functions), budget // 4)), *options, out=f"rewrite-{i}.log")
            if not code and best.exists():
                check()
                shutil.copyfile(best, target)
                if score():
                    break
        else:
            return "no exact link"
    if run("addunit.py", target, out="add.log"):
        return "unit failed"
    if command(["bash", "build.sh"], tree, folder / "build.log", check, 1800):
        return "build failed"
    if run("ct2exact.py", "--game", game, tree, out="proof.log"):
        return "proof failed"
    return "review"


def git(*args, cwd=ROOT):
    return subprocess.check_output(["git", *args], cwd=cwd, text=True).strip()


def guard(client, lease, base):
    """Poll during long builds and renew early enough for the mailbox round trip."""
    last = 0
    renewal = time.monotonic() + max(0, min(840, lease["expires"] - time.time() - 2700))
    def check(force=False):
        nonlocal last, renewal
        now = time.monotonic()
        if force or now >= last:
            verify(lease, client.board(0), base, time.time())
            if now >= renewal:
                if renewal:
                    result = client.send(dict(op="renew", worker=lease["worker"],
                                              version=lease["version"], run=lease["run"]))
                    if result["status"] != "granted":
                        raise RuntimeError("Renewal failed")
                    verify(lease, client.board(0), base, time.time())
                renewal = now + 840
            last = now + 60
    return check


def record_stats(state):
    stats = collections.defaultdict(lambda: [0, 0])
    for path in state.glob("*/result.json"):
        item = read(path)
        key = (item["game"], item["kind"], item["lane"])
        stats[key][0] += item["linked_bytes"]
        stats[key][1] += item["tries"]
    return stats


def seed_history(folder):
    """Copy only original attempts, never previously imported rows."""
    with (folder / "tries.jsonl").open("wb") as dest:
        for result in sorted(folder.parent.glob("*/result.json")):
            path = result.with_name("tries.jsonl")
            if path.is_file() and result.parent != folder:
                with path.open("rb") as src:
                    src.seek(read(result).get("offset", 0))
                    shutil.copyfileobj(src, dest)
        return dest.tell()


def process(row, folder, args, base, worker):
    client = Client()
    game, start, end = scope(row)
    if client.api.call("commits/main")["sha"] != base:
        raise RuntimeError("Refresh main before dispatch")
    saved = folder / "lease.json"
    if saved.exists() and read(saved)["version"] not in client.board(0)["leases"]:
        # Old claims cannot be renewed. Preserve all old work under a unique name.
        old = folder / ("interrupted-" + uuid.uuid4().hex)
        old.mkdir()
        for path in folder.iterdir():
            if path.name in ("lock", "work") or path.is_dir():
                continue
            path.rename(old / path.name)
        if (folder / "work").exists():
            git("worktree", "move", str(folder / "work"), str(old / "work"))
    if saved.exists():
        lease = read(saved)
        if lease["actor"] != client.actor or lease["worker"] != worker or scope(lease) != scope(row):
            raise RuntimeError("Resume with the same account, range and worker")
    else:
        result = client.send(dict(op="claim", worker=worker, run=uuid.uuid4().hex,
                                  game=game, start=start, end=end, human=False))
        if result["status"] != "granted":
            return result.get("reason", "waiting")
        lease = result["lease"]
        if scope(lease) != scope(row) or lease["worker"] != worker or lease["actor"] != client.actor:
            raise RuntimeError("Unexpected assignment")
        write(saved, lease)
    check = guard(client, lease, base)
    check(True)
    if ranges.blocked(ROOT, game, start, end):
        raise RuntimeError("Range now blocked")
    repo = folder / "work"
    if repo.exists():
        if git("rev-parse", "HEAD", cwd=repo) != base:
            raise RuntimeError(f"Review interrupted commit at {repo}")
        backup = folder / ("interrupted-" + uuid.uuid4().hex)
        backup.mkdir()
        git("worktree", "move", str(repo), str(backup / "work"))
        for path in folder.iterdir():
            if path.is_file() and path.name not in ("lock", "lease.json"):
                path.rename(backup / path.name)
    branch = "auto/" + lease["version"] + "-" + uuid.uuid4().hex[:8]
    git("worktree", "add", "-b", branch, str(repo), base)
    for g in ("ct1-us", "ct2-us"):
        for name in ("1ST_READ.BIN", ".env"):
            if (ROOT / g / name).is_file():
                shutil.copyfile(ROOT / g / name, repo / g / name)
    offset = seed_history(folder) if args.guided else 0
    try:
        status = attempt(repo, folder, row, check, args.budget, args.guided, args.sort_first)
    except TimeoutError:
        status = "timed out"
    check(True)
    tries = folder / "tries.jsonl"
    count = 0
    if tries.exists():
        with tries.open("rb") as stream:
            stream.seek(offset)
            count = sum(1 for _ in stream)
    report = dict(game=game, span=span(row), base=base, kind=row["kind"], lane=row["lane"],
                  worker=worker, offset=offset, status=status, linked_bytes=0, tries=count + 1)
    if args.sort_first and (folder / "sortfirst.log").exists():
        total = re.search(rb"^compiles (\d+) of ", (folder / "sortfirst.log").read_bytes(), re.M)
        if total:
            report["tries"] = int(total[1])
    if offset:
        # Retain only this run's rows. Do not grow storage quadratically.
        with tries.open("rb") as src, tries.with_suffix(".new").open("wb") as dest:
            src.seek(offset)
            shutil.copyfileobj(src, dest)
        tries.with_suffix(".new").replace(tries)
        report["offset"] = 0
    if status == "review":
        paths = [row["target"], game + "-us/functions.txt", game + "-us/symbols.txt"]
        if not git("status", "--porcelain", "--", *paths, cwd=repo):
            raise RuntimeError("No changes to review")
        check(True)
        git("add", "--", *paths, cwd=repo)
        git("commit", "-m", f"{game}: {span(row)} for independent review", "--", *paths, cwd=repo)
        gained = end - start
        if row["kind"] == "kept":
            # Literal pools may be shared with other kept functions.
            def exact_bytes(root):
                return sum(ct2exact.count(ct2exact.units(root / (game + "-us"))))
            gained = exact_bytes(repo) - exact_bytes(ROOT)
        report.update(commit=git("rev-parse", "HEAD", cwd=repo), linked_bytes=gained)
    else:
        answer = client.send(dict(op="release", version=lease["version"], worker=worker,
                                  run=lease["run"], summary=f"Automatic draft stopped: {status}."))
        if answer["status"] != "released":
            raise RuntimeError("Check assignment before retrying")
    write(folder / "result.json", report)
    if status != "review":
        # Only discard our isolated build after preserving the draft and all logs.
        if (repo / row["target"]).exists():
            shutil.copyfile(repo / row["target"], folder / "last.c")
        git("worktree", "remove", "--force", str(repo))
        git("branch", "-d", branch)
    return status


def pending_jobs(rows, folder_for):
    """Give each source header to at most one worker per dispatch."""
    selected = set()
    for row in rows:
        if row["target"] in selected:
            continue
        folder = folder_for(row)
        if not (folder / "result.json").exists():
            selected.add(row["target"])
            yield row, folder


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--game", choices=["ct1", "ct2", "both"], default="ct1")
    p.add_argument("--state", type=Path, default=Path.home() / ".local/state/crazy-taxi/auto")
    p.add_argument("--dispatch", metavar="WORKER", help="post public claims, renewals and releases")
    p.add_argument("--guided", action="store_true")
    p.add_argument("--sort-first", action="store_true", help="sort, set the file up, then search (sortfirst.py)")
    p.add_argument("--workers", type=int, default=1)
    p.add_argument("--limit", type=int, default=1)
    p.add_argument("--budget", type=int, default=25)
    args = p.parse_args()
    if not (1 <= args.workers <= 8 and 1 <= args.limit <= 32 and 4 <= args.budget <= 1000):
        p.error("workers 1..8, limit 1..32, budget 4..1000")
    state = args.state.resolve()
    if state == ROOT or ROOT in state.parents:
        p.error("Use a private state directory outside the repository")
    stats = record_stats(state)
    games = ("ct1", "ct2") if args.game == "both" else (args.game,)
    rows = [row for game in games for row in jobs(ROOT, game, stats, args.sort_first)]
    def folder_for(row):
        return state / plan_id(ROOT, row, args.budget, args.guided, args.sort_first)
    pending = list(pending_jobs(rows, folder_for))
    if args.dispatch is None:
        for row, _ in pending[:args.limit]:
            print(row["game"], span(row), row["source"], row["reason"])
        print(len(pending), "eligible local drafts. Live claims checked only at dispatch.")
        return
    if not re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9_.-]{0,60}", args.dispatch):
        p.error("Use a short public worker name")
    if sys.platform != "linux" or git("status", "--porcelain"):
        p.error("Dispatch from clean Linux/WSL main")
    base = git("rev-parse", "HEAD")
    def lane(index):
        worker = f"{args.dispatch}-{index+1}"
        for row, folder in pending[:args.limit][index::args.workers]:
            tree = ROOT / (row["game"] + "-us")
            if not (tree / ".env").is_file() or not (tree / "1ST_READ.BIN").is_file():
                p.error("Run start.sh before dispatch")
            if row["kind"] == "twin" and not (ROOT / Path(row["source"]).parts[0] / "1ST_READ.BIN").is_file():
                p.error("Twin drafts require both discs")
            folder.mkdir(mode=0o700, parents=True, exist_ok=True)
            with locked(folder / "lock"):
                if (folder / "result.json").exists():
                    continue
                result = process(row, folder, args, base, worker)
                print(worker, span(row), result, folder, flush=True)
                if result == "review":
                    return
    with concurrent.futures.ThreadPoolExecutor(args.workers) as pool:
        list(pool.map(lane, range(args.workers)))


if __name__ == "__main__":
    main()
