# CT2 units from reshaped/sonic-adventure-2

The C in this folder comes from [reshaped/sonic-adventure-2](https://github.com/reshaped/sonic-adventure-2/tree/b57ac30). **All credit for it goes to reshaped and contributors.**
That code has no open license. The owner of this repo has permission to copy it as long as credit is given; ask the author before you copy it elsewhere.

What we changed: `#define` lines at the top give functions the names this repo already uses. Also:

- `adx_fs.c`: `adxf_stop_partition_load` is not in this version, so it is removed.
- `adx_stmc.c`: the three open functions have no file name length check here, and one error text says `OpenFnameRang`.

No inline assembly was copied.

| Address | Original file |
|---|---|
| `0C14D3F8-0C14E78C` | [`sdk/sofdec/adx_fs.c`](https://github.com/reshaped/sonic-adventure-2/blob/b57ac30/sdk/sofdec/adx_fs.c) |
| `0C1601BC-0C1608AC` | [`sdk/sofdec/adx_stmc.c`](https://github.com/reshaped/sonic-adventure-2/blob/b57ac30/sdk/sofdec/adx_stmc.c) |
