# CT1 units from reshaped/jet-set-radio

The C in this folder comes from [reshaped/jet-set-radio](https://github.com/reshaped/jet-set-radio/tree/fed6789). **All credit for it goes to reshaped and contributors.**
That code has no open license. The owner of this repo has permission to copy it as long as credit is given; ask the author before you copy it elsewhere.

What we changed: `#define` lines at the top give functions the names this repo already uses. Also:

- `rfiber.c`: the FPSCR value while fibers run is `0x40001`, not `0x40000`; the game calls `memmove` where the original calls `memcpy`, so one `#define` maps it.

No inline assembly was copied.

The C runtime units (`_fmtout.c`, `_pow5.c`, `_setsbit.c`) are built with `-pic=1`. They need three more headers of the same commit, unchanged:
`sdk/include/ctype.h`, `sdk/include/errno.h` and `sdk/runtime/print.h` in `sdk_jsr/`.

| Address | Original file |
|---|---|
| `0C086BD8-0C0875A4` | [`sdk/runtime/_fmtout.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/runtime/_fmtout.c) |
| `0C088A24-0C088A48` | [`sdk/runtime/_pow5.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/runtime/_pow5.c) |
| `0C0891BC-0C089238` | [`sdk/runtime/_setsbit.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/runtime/_setsbit.c) |
| `0C170578-0C170980` | [`sdk/shinobi/rfiber.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/shinobi/rfiber.c) |
