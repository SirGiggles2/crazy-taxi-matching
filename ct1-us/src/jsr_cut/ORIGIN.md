# CT1 units from reshaped/jet-set-radio

The C in this folder comes from [reshaped/jet-set-radio](https://github.com/reshaped/jet-set-radio/tree/fed6789). **All credit for it goes to reshaped and contributors.**
That code has no open license. The owner of this repo has permission to copy it as long as credit is given; ask the author before you copy it elsewhere.

What we changed: `#define` lines at the top give functions the names this repo already uses. Also:

- `rfiber.c`: the FPSCR value while fibers run is `0x40001`, not `0x40000`; the game calls `memmove` where the original calls `memcpy`, so one `#define` maps it.

No inline assembly was copied.

| Address | Original file |
|---|---|
| `0C170578-0C170980` | [`sdk/shinobi/rfiber.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/shinobi/rfiber.c) |
