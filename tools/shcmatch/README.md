# shcmatch: how many of our functions match Sega's compiler output

Compiles our C with Hitachi SHC (the compiler Sega used) and compares each function with the US
`1ST_READ.BIN`, instruction by instruction, addresses masked. It uses the repo's own `tools/fcmp.py`.
Run in WSL or Linux x86_64, from the repo root. Nothing is written inside the repo.

```
bash tools/shcmatch/fetch.sh            # download SHC releases and wibo, check SHA256SUMS
bash tools/shcmatch/workspace.sh ct1    # or ct2
bash tools/shcmatch/sweep.sh ct1        # all releases in parallel; optional: name releases
bash tools/shcmatch/summary.sh ct1
```

Work folder: `$SHCWORK` (default `~/shcmatch-work`).

## Status per file

| status | meaning |
|---|---|
| ok | compared; counted in match and differs |
| empty | no code in the file |
| no-table | its functions are not in the function table (hand-written or new code) |
| asm-reject | SHC compiled it, but every SHC release's assembler rejects `FSRRA` or `FSCA` |
| error | anything else that failed (none at the last run) |

## Results 2026-12-09 (one flag set, no tuning)

| Game | SHC release | match | differs | match % |
|---|---|---|---|---|
| CT1 US | 5.1r03 and later | 123 | 892 | 12.1% |
| CT1 US | 5.0r31, 5.0r32 | 118 | 897 | 11.6% |
| CT2 US | 5.1r03 | 271 | 2,410 | 10.1% |
| CT2 US | 5.0r31 | 265 | 2,416 | 9.9% |
| CT2 US | 5.1r13 | 213 | 2,217 | 8.8% |

Not measured: literal pools, data, function order, SDK library code.

## Limits

- SHC 5.0r10 cannot build our flags (`-fpu`), so it is left out of the sweep.
- The SHC archives publish no hashes. `SHA256SUMS` holds the hashes seen at first download.
- Workspace copy strips two GCC-only `__attribute__` forms so SHC can parse the files. Repo C is unchanged.
- The function table is the high-confidence rows of the EU-to-US map. CT1 uses the Europe decomp's C
  (`crazy-taxi-decomp/`) with US addresses.

## Exact CT1 US ranges

Run from the project root in WSL. Use the existing `SHCWORK` setup and your CT1 US v1.004 `1ST_READ.BIN`.

```bash
set -e
for recipe in tools/shcmatch/exact/ct1/*.json; do
  python3 -I -B tools/shcmatch/verify_ct1_unit.py "$recipe"
done
```

Use `--image` if your executable is elsewhere. The verifier pins Sega's US executable hash. It compiles the source
named in the manifest, fills the unit using the existing layout code, and links at the measured US addresses. The
SDK twin recipes need the sibling `ct2-us` checkout at `ed6b3ed` or later for source, flags and headers. The
`vsprintf` recipe needs its CT2 source from `33680ed`. The verifier
checks entries and section bounds in the link map before comparing the full ranges. With `--out`, the flat binary
starts at the lowest listed address. Apply only the listed ranges when using it in a build.

Verified 2026-12-09 with SHC 5.1r03 and `crazy-taxi-decomp` commit `86f40067e462bbee6824d4975eb1dcc4b6574a5c`.
The full ranges include instructions, literal pools, and padding. The passenger unit also has a separate table range.
The manifest addresses come from the US disassembly and the US map.

| Unit | Verified range | Exact bytes | SHA-256 |
|---|---|---:|---|
| Palette code and pool | `0C073460–0C0734E0` | 128 | `4f6d495d46a4a0b8f85f055a539fa048e794824ecda34f0c95f3d4f9c17db7ca` |
| Passenger code and pool | `0C06A3D4–0C06A8F8` | 1,316 | `18e6202da8733120edefc523af20c51cd4a051f779ec563c295a6d451040e02e` |
| Passenger constant tables | `0C0D48F8–0C0D4990` | 152 | `351e4ae81dcd8df3d6a64561685fc7700e416cd7ddd8bb9451c1c20a20aa1599` |

The [SDK wave](../../docs/findings/dk-ct1-sdk-wave.md) adds eight functions and 100 bytes to those two units.
Wave 8 adds InitHomingAngle (0C035848-0C035884, 60 bytes, `exact/ct1/init-homing-angle.json`).
The [wave 2](../../docs/findings/dk-ct2-wave2.md#ct1-twins) and [wave 3](../../docs/findings/dk-ct2-wave3.md#ct1-twins)
twin replays add 20 functions and 898 bytes. Total is **37 functions and 2,654 exact bytes** across 25 disjoint
ranges (0.1808% of the US executable).
Deliberately changing one palette pointer and one passenger table pointer made the verifier reject both builds at
`0C0734C8` and `0C0D4984`, respectively.
