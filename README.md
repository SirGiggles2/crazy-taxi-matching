# Crazy Taxi matching decomp

We are rewriting **Crazy Taxi 2** (Dreamcast, US) in C that Sega's own compiler turns back into the **exact same bytes**.
Crazy Taxi 1 comes after. The work is set up so you can point an AI agent at it.

**There is no game in here.** You need your own Crazy Taxi 2 US disc. This is a fan project, not connected to Sega.

## Start

You need Linux x86_64 or WSL, Python 3, `curl` and your disc.

```bash
bash start.sh /path/to/1ST_READ.BIN      # or your disc's .gdi
```

It checks your file, downloads the Hitachi compiler from the public decomp.me archive, and builds. It must end with `MATCH`.

Then tell your agent: **"Read AGENTS.md and take one file from the queue."**

## Where we are

| Crazy Taxi 2 (US), 1,452,148 bytes | Exact bytes | Done |
|---|---|---|
| Solved in this repo | 14,520 | 1.0% |
| Solved with SDK library code from other decomps | 187,050 | 12.9% |
| Together | 201,570 | 13.9% |

Your build counts the first row. We left out the units made from Sega's SDK library code; those pieces of the game are built from
the assembly on your machine instead, so the build still says `MATCH`. Do not work on them: they are already solved in
[reshaped's Sonic Adventure 2](https://github.com/reshaped/sonic-adventure-2) and
[Jet Set Radio](https://github.com/reshaped/jet-set-radio) decomps. The ranges are listed [here](docs/findings/sa2-sdk-vs-ct2.md) and
[here](docs/findings/jsr-scan.md).

## How to help

1. Pick a file from [the queue](docs/findings/ct2-queue.tsv). Open an issue named `claim 0Cxxxxxx` so two people don't do the same one.
2. Write it, get `MATCH`, send a pull request with only your files. Partly finished files are welcome too: say so in the title.
3. Someone else rebuilds it before it counts.

Already taken: `0C03CBA2`, `0C048FE0`, `0C06291C`. Finished: `0C066234`.

Never post game files, disassembly, or tables of bytes copied from the game. Pull requests with them are closed.

Thanks to everyone in [CREDITS.md](CREDITS.md). The parts we made are under the MIT license; [LICENSE](LICENSE) says which.
