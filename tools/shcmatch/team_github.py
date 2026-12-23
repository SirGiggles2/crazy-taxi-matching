"""Small GitHub client with a request budget. It moves data and never runs it."""
import json
import shutil
import subprocess
import sys

REPO = "SirGiggles2/crazy-taxi-matching"
REF = "coordination"
INBOX = "Taxi requests "


class Gone(ValueError):
    """GitHub says this issue or PR no longer exists."""


class GitHub:
    def __init__(self, limit):
        self.left = limit
        self.gh = shutil.which("gh") or shutil.which("gh.exe")
        if not self.gh:
            raise ValueError("Install GitHub CLI and sign in with gh auth login.")

    def call(self, path, method="GET", data=None, raw=False):
        if self.left <= 0:
            raise ValueError("Request budget reached. Try again later.")
        self.left -= 1
        url = path if path.startswith("/") else f"repos/{REPO}/{path}".rstrip("/")
        args = [self.gh, "api", url, "--method", method]
        if raw:
            args += ["-H", "Accept: application/vnd.github.raw+json"]
        if data is not None:
            args += ["--input", "-"]
        # Always give gh its own input. Otherwise it eats the rest of a script piped into bash.
        done = subprocess.run(args, input=json.dumps(data).encode() if data is not None else b"",
                              capture_output=True, timeout=35)
        if done.returncode:
            error = done.stderr.decode("utf8", "replace")
            if "(HTTP 404)" in error or "(HTTP 410)" in error:
                raise Gone("GitHub has no " + path.split("?")[0])
            print(error.strip()[:300], file=sys.stderr)
            done.check_returncode()
        return json.loads(done.stdout) if done.stdout.strip() else {}

    def pages(self, path, cap=30):
        sep = "&" if "?" in path else "?"
        for i in range(1, cap + 1):
            page = self.call(f"{path}{sep}per_page=100&page={i}")
            yield from page
            if len(page) < 100:
                return
        raise ValueError("Incomplete GitHub list.")

    def tip(self):
        """The coordination branch, or None before the first run."""
        refs = self.call("git/matching-refs/heads/" + REF)
        return next((r["object"]["sha"] for r in refs if r["ref"] == "refs/heads/" + REF), None)

    def snapshot(self, ref=REF):
        board = self.call(f"contents/board.json?ref={ref}", raw=True)
        if board.get("schema") != 1:
            raise ValueError("Unsupported queue schema. Update your checkout.")
        return board
