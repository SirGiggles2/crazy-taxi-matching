# Crazy Taxi 1 + 2 matching decomp

We are rewriting **Crazy Taxi 1 and 2** (Dreamcast, US) in C that Sega's own compiler turns back into the **exact same bytes**.
Both games are in one repo because they share a lot of code: solve a piece once and it often solves the other game too.
The work is set up so you can point an AI agent at it.

**There is no game in here.** You need your own US disc of at least one of the games. This is a fan project, not connected to Sega.

## Start

You need Linux x86_64 or WSL, Python 3, `curl` and your discs.

```bash
bash start.sh /path/to/ct1/1ST_READ.BIN /path/to/ct2/1ST_READ.BIN      # or the .gdi files; one game alone works too
```

It checks your files, downloads the Hitachi compiler from the public decomp.me archive, and builds. Each game must end with `MATCH`.

Then tell your agent: **"Read AGENTS.md and take one file from the queue."**

## Where we are

| | Exact bytes | Done |
|---|---|---|
| Crazy Taxi 1 (1,468,208 bytes) | 150,836 | 10.3% |
| Crazy Taxi 2 (1,452,148 bytes) | 209,990 | 14.5% |
| Both | 360,826 | 12.4% |

Your builds print these numbers. Most of it so far is Sega's library code, solved by reshaped's
[Sonic Adventure 2](https://github.com/reshaped/sonic-adventure-2) and [Jet Set Radio](https://github.com/reshaped/jet-set-radio)
decomps and used here with credit. The games' own code is mostly still open. That is where you come in.

## How to help

1. Pick a file from the [Crazy Taxi 1 queue](docs/findings/ct1-queue.tsv) or the [Crazy Taxi 2 queue](docs/findings/ct2-queue.tsv).
   Best picks: code that is [in both games](docs/findings/shared-code.tsv). `python3 tools/shcmatch/shared.py` lists what is solved in
   one game and still open in the other.
2. Open an issue named `claim CT1 0Cxxxxxx` or `claim CT2 0Cxxxxxx` so two people don't do the same one.
3. Write it, get `MATCH`, send a pull request with only your files. Partly finished files are welcome too: say so in the title.
4. Someone else rebuilds it before it counts.

Already taken, all in Crazy Taxi 2: `0C02BE74`, `0C02F6F4`, `0C03AF3C`, `0C03CBA2`, `0C0424C0`, `0C044748`, `0C0459B4`, `0C06291C`.

Never post game files, disassembly, or tables of bytes copied from the game. Pull requests with them are closed.

Thanks to everyone in [CREDITS.md](CREDITS.md). The parts we made are under the MIT license; [LICENSE](LICENSE) says which.
