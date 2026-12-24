# CT2 units from reshaped/jet-set-radio

The C in this folder comes from [reshaped/jet-set-radio](https://github.com/reshaped/jet-set-radio/tree/fed6789). **All credit for it goes to reshaped and contributors.**
That code has no open license. The owner of this repo has permission to copy it as long as credit is given; ask the author before you copy it elsewhere.

What we changed: only the functions whose bytes are the same in Crazy Taxi are kept, the others are declared, and names we already had were put in.
No inline assembly was copied.

All units here are parts of the C runtime and are built with `-pic=1`. They need five more headers of the same commit, unchanged:
`sdk/include/ctype.h`, `errno.h`, `stdarg.h`, `stdio.h` and `sdk/runtime/print.h` in `sdk_jsr/`.

| Address | Original file |
|---|---|
| `0C093D08-0C0946DC` | [`sdk/runtime/_fmtout.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/runtime/_fmtout.c) |
| `0C095924-0C095C58` | [`sdk/runtime/_xti.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/runtime/_xti.c) |
| `0C095E58-0C096144` | [`sdk/runtime/_log10.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/runtime/_log10.c) |
| `0C0962B8-0C0963CC` | [`sdk/runtime/_unpack.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/runtime/_unpack.c) |
| `0C0966D8-0C096838` | [`sdk/runtime/_power.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/runtime/_power.c) |
| `0C096AC4-0C096B5C` | [`sdk/runtime/_pow10.c`](https://github.com/reshaped/jet-set-radio/blob/fed6789/sdk/runtime/_pow10.c) |
