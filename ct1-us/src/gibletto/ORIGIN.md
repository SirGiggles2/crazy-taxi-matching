# From gibletto's Marvel vs. Capcom 2 decomp

Credit goes to gibletto and the contributors to
[mvc2-naomi-dc](https://github.com/gibletto/mvc2-naomi-dc/tree/4eb9c53e6a96fbdb6899400871bcbbb4602bfaed), revision `4eb9c53e`.
They rebuilt the C of Sega's NAOMI graphics library, which this game also uses.

The files in this folder are under their license, the GNU AGPL-3.0 (`LICENSE`), including our changes to them. The MIT license of
the repo root does not cover them. Their notice says the license covers only what their contributors wrote, as far as they hold
rights in it. It gives no rights to Sega's library.

| File | US range | From | Built with |
|---|---|---|---|
| `nlintr.c` | `0C07A4A0-0C07A8A0` | `src/lib/libintr/nlintr.c` | SHC 5.1 R13, `-macsave=1`, `-align16`, `-extra=a=400` |
| `nlstrip.c` | `0C07FDF8-0C080684` | `src/lib/libstrip/nlstrip.c` | SHC 5.1 R13, `-macsave=1`, `-extra=a=400` |
| `nlstrip.h` | | `src/lib/libstrip/nlstrip.h`, with parts of `include/nl.h` and `include/vec.h` | |
| `types.h` | | `include/types.h`, unchanged below our notice | |

Changes, 2026-12-24:

- The data tables and the version strings are not copied. The files name the tables, and line 1 gives their addresses in the game.
- `nlintr.c`: the interrupt handlers are left out. The functions that the tables point to are not `static`.
- `nlstrip.c` and `nlstrip.h`: `nl_or_GP` is a struct, `kmSetVertexRenderState` takes one argument, and the two queue registers are set one by one.
- `nlstrip.c`: this game has an older version. Its strip headers do not take `nl_or_GP`.
- `nlstrip.c` reads `nl_vertex_buffer` through a `volatile` view.
- `nldispstripSub`, `nldispstripTexSub` and `nldispstripTexOfsSub` do not match yet. The C has the right instructions in another
  order, so the build keeps the original instructions (`+asmfunc`) and `ct2exact.py` does not count them.
