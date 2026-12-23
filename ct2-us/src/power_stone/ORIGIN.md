# CT2 units cut from FrescoFlacko/power-stone

The C in this folder comes from [FrescoFlacko/power-stone](https://github.com/FrescoFlacko/power-stone/tree/cdc9f53). **All credit for it goes to FrescoFlacko.**
That code has no open license. The owner of this repo has permission to copy it as long as credit is given; ask the author before you copy it elsewhere.

What we changed: only the functions whose bytes are the same in Crazy Taxi are kept, the others are declared, and names we already had were put in.
No inline assembly was copied.

Files with more changes, because Crazy Taxi 2 has another version of the library:

- `nl_display_0c06f8c0.c`: three small functions were added at the start and four later in the file (`gfx_init_display_mode_1`, `FUN_0c06f840`, `gfx_get_metrics_time_5`, `gfx_get_metrics_time_3`), some functions were rewritten to do what this version does (display set-up, frame time weights, metrics, the fatal error stop), and several fields and addresses are different.
- `nl_texture_manager_0c06ef10.c`: the texture load asks a callback for other data first, and there is one new function that sets this callback. Built with SHC 5.1 R03.
- `nl_text_printer_0c071a80.c`: the unused number printing functions are gone, `dbg_text_set_z` and `dbg_text_set_tile_clip` are new, the depth is a variable, and `dbg_set_cursor_cell` adds the screen position and handles a turned screen. The first word of a glyph packet is 0xF0000000.
- `nl_project_viewport_0c074eb0.c`: only the first four functions; in `nlMakeProjConvMat` the names of the two screen centers were swapped.

The `libc_*` units are built with `-pic=1`.

| Address | Original file |
|---|---|
| `0C06EF10-0C06F5E4` | [`src/lib/sdk/nl_texture_manager.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_texture_manager.c) |
| `0C06F8C0-0C070CC0` | [`src/lib/naomi/nl_display.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_display.c) |
| `0C071A80-0C0720AC` | [`src/lib/naomi/nl_text_printer.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_text_printer.c) |
| `0C072950-0C07298C` | [`src/lib/naomi/nl_calc_points.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_calc_points.c) |
| `0C0729B0-0C072A98` | [`src/lib/naomi/nl_matrix_copy.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_copy.c) |
| `0C072C20-0C072D00` | [`src/lib/naomi/nl_matrix_get.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_get.c) |
| `0C072D10-0C072DB8` | [`src/lib/naomi/nl_matrix_init.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_init.c) |
| `0C073B60-0C073BA0` | [`src/lib/naomi/nl_rotate_axis.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_rotate_axis.c) |
| `0C073C00-0C073CE4` | [`src/lib/naomi/nl_rotate_axe.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_rotate_axe.c) |
| `0C0745B0-0C074EA4` | [`src/lib/naomi/nl_perspective.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_perspective.c) |
| `0C074EB0-0C0751D4` | [`src/lib/sdk/nl_project_viewport.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_project_viewport.c) |
| `0C0946DC-0C09472C` | [`src/lib/libc/libc_acosf.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_acosf.c) |
| `0C094E24-0C094F1C` | [`src/lib/libc/libc_in_coss.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_in_coss.c) |
| `0C094F1C-0C095688` | [`src/lib/libc/libc_xtostr.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_xtostr.c) |
| `0C0957F0-0C095924` | [`src/lib/libc/libc_its.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_its.c) |
| `0C095D54-0C095E58` | [`src/lib/libc/libc_calcnpw.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_calcnpw.c) |
| `0C09641C-0C0965C0` | [`src/lib/libc/libc_div64.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_div64.c) |
| `0C09664C-0C0966BC` | [`src/lib/libc/libc_mult64.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_mult64.c) |
| `0C096838-0C096928` | [`src/lib/libc/libc_rnd.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_rnd.c) |
| `0C096928-0C0969AC` | [`src/lib/libc/libc_setsbit.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_setsbit.c) |
| `0C0969AC-0C0969F4` | [`src/lib/libc/libc_add.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_add.c) |
| `0C0969F4-0C096AC4` | [`src/lib/libc/libc_mult.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_mult.c) |
| `0C16856C-0C16857C` | [`src/lib/katana/vmsfs_memcpyl.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/katana/vmsfs_memcpyl.c) |
