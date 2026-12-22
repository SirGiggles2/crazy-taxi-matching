# Sonic library scan and shared ports

Start with the 146 one-sided pairs from `adfb127`. By `1a1e52e` contributors
had already covered 91. This pass covers another 36 in CT1 and 4 in CT2.
All 131 covered targets fit fully inside matching units. Running
`python3 tools/shcmatch/shared.py` now shows 31 candidates because new
solutions also reveal new twins.

| US build | Exact bytes at 1a1e52e | Exact bytes after | Gain |
|---|---:|---:|---:|
| CT1 | 160,868 | 164,124 | 3,256 |
| CT2 | 215,318 | 216,456 | 1,138 |
| Both | 376,186 | 380,580 | 4,394 |

Run `bash start.sh /path/to/ct1/1ST_READ.BIN /path/to/ct2/1ST_READ.BIN`.
Both full images must report MATCH. The gains include library and game code.
Count a range only once even when several sources reproduce it.

## What the scan covered

See the two games' `sdk_sa1/ORIGIN.md` and `sdk_sa2/ORIGIN.md` for credit
and revisions. We searched 3,119 Sonic Adventure and 3,186 Sonic Adventure 2
objects. For each code section, search for the longest fixed run, resolve
references consistently and compare the entire relocated section. For runs
under 24 bytes require a matching function name and start address. This
can miss renamed functions and partial matches. Standalone assembly was outside
the scan. SA1's `njModelS` failed assembly and `syIntCtrl` used an unsupported
relocation. Three long runs from each listing had no hits in either game.

* CT1 and CT2 can use SA1's `_i_fmds` with R32. Compare duplicate runtime
  implementations by address before adding a second wrapper.
* Keep only the C portion of `kmcopy_kamui_lib.c`. The C loop matches
  16 bytes in each game. Leave the assembly paths and `mpasm.c` out.
* CT1's SJUNI suffix starts two bytes past a longword boundary. See
  [the SHC notes](../../skills/decomp-king/dk-idioms/SKILL.md) for the pool alignment
  option and the MIDI unit's zero-instruction placement hints.

## The 15 original targets still open

* CT1 has nine SJMEM/SJUNI functions and two Kamui hardware functions
  that share calls or pools with locked neighbors. Leave the benchmarks alone.
* CT1 `PutAdvLogoSprite` matches in isolation, but the full unit with
  `gdc_SpriteSetAdv` is four bytes too long. Check the two calls to
  `gdc_CourseTexFree`. The `thunk_nlCloseEvent` branch shares a pool with sprite code.
* CT2 US `0C070460` and `0C052CD2` have six-byte lookalikes. Check the
  referenced addresses before using donor names. Neither enclosing unit matched.
