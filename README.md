# Crazy Taxi 1 + 2 matching decomp

We are rebuilding the **original source code** of **Crazy Taxi 1 and 2** (Dreamcast, US): **C where it was C, assembly where it was assembly**.
Sega's own compiler and assembler must turn it back into the **exact same bytes**.
Most of the game was C. Small parts, mostly library math, were most likely written in assembly, so they stay assembly here.
Both games are in one repo because they share a lot of code: solve a piece once and it often solves the other game too.
The work is set up so you can point an AI agent at it.

> **Current priority: focus on Crazy Taxi 1 (`ct1-us`) first.** Pick CT1 files first (or shared files starting from CT1, then porting to CT2).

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
| Crazy Taxi 1 (1,468,208 bytes) | 469,900 | 32.0% |
| Crazy Taxi 2 (1,452,148 bytes) | 425,734 | 29.3% |
| Both | 895,634 | 30.7% |

Your builds print these numbers. Most of it so far is Sega's library code, solved by reshaped's
[Sonic Adventure](https://github.com/reshaped/sonic-adventure),
[Sonic Adventure 2](https://github.com/reshaped/sonic-adventure-2) and [Jet Set Radio](https://github.com/reshaped/jet-set-radio)
decomps and used here with credit. 158 library files (72,168 bytes, mostly matrix math and model drawing) hold assembly, where the original was most likely assembly too; each says so at the top. The games' own code is mostly still open. That is where you come in.

## How to help

See [automatic workers](docs/automatic-workers.md) for bounded local searches and [verified progress](docs/progress.md) for post-merge reports.

1. **Focus on Crazy Taxi 1 (`ct1-us`) first.** Pick a file from the [Crazy Taxi 1 queue](docs/findings/ct1-queue.tsv) (or a CT1 file that is also [in both games](docs/findings/shared-code.tsv); `python3 tools/shcmatch/shared.py` lists what is solved in one game and still open in the other). Check existing `@unit` ranges in `ct1-us/src/` before starting, as the queue may lag recent merges.
2. **[Claim the full range](docs/coordination.md)** before editing. Run `python3 tools/shcmatch/team.py board` to see active work and `team.py free ct1` for open files.
   Search earlier wins and failures with `python3 tools/shcmatch/team.py learn FUNCTION --live`.
3. Write it, get `MATCH`, send a pull request with only your files. Partly finished files are welcome too: say so in the title.
4. Someone else rebuilds it before it counts.

Already taken: `0C03AF3C-0C03CB40`, `0C03CBA2-0C03F584` in Crazy Taxi 2.

Never post game files, disassembly (except the assembly parts that `AGENTS.md` allows), or tables of bytes copied from the game. Pull requests with them are closed.

Thanks to everyone in [CREDITS.md](CREDITS.md). The parts we made are under the MIT license; [LICENSE](LICENSE) says which. The files in `src/gibletto/` are under the GNU AGPL-3.0.
