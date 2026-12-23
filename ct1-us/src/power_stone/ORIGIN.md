# CT1 units cut from FrescoFlacko/power-stone

The C in this folder comes from [FrescoFlacko/power-stone](https://github.com/FrescoFlacko/power-stone/tree/cdc9f53). **All credit for it goes to FrescoFlacko.**
That code has no open license. The owner of this repo has permission to copy it as long as credit is given; ask the author before you copy it elsewhere.

What we changed: only the functions whose bytes are the same in Crazy Taxi are kept, the others are declared, and names we already had were put in.
No inline assembly was copied.

Files with more changes, because Crazy Taxi has another version of the library:

- `nl_texture_manager_0c072b10.c`: the texture load asks a callback for other data first, and there is one new function that sets this callback.
- `nl_text_printer_0c0754a0.c`: the unused number printing functions are gone, `dbg_text_set_z` and `dbg_text_set_tile_clip` are new, the depth is a variable, and `dbg_set_cursor_cell` adds the screen position and handles a turned screen.
- `nl_project_viewport_0c078760.c`: only the first four functions.

The `libc_*` units are built with `-pic=1`.

| Address | Original file |
|---|---|
| `0C072B10-0C0731F4` | [`src/lib/sdk/nl_texture_manager.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_texture_manager.c) |
| `0C073200-0C07345C` | [`src/lib/sdk/nl_palette.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_palette.c) |
| `0C0754A0-0C075ACC` | [`src/lib/naomi/nl_text_printer.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_text_printer.c) |
| `0C075AD0-0C075BB4` | [`src/lib/sdk/nl_fog.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_fog.c) |
| `0C0761E0-0C07621C` | [`src/lib/naomi/nl_calc_points.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_calc_points.c) |
| `0C076240-0C076328` | [`src/lib/naomi/nl_matrix_copy.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_copy.c) |
| `0C0764B0-0C076590` | [`src/lib/naomi/nl_matrix_get.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_get.c) |
| `0C0765A0-0C076648` | [`src/lib/naomi/nl_matrix_init.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_init.c) |
| `0C0773F0-0C077430` | [`src/lib/naomi/nl_rotate_axis.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_rotate_axis.c) |
| `0C077490-0C077574` | [`src/lib/naomi/nl_rotate_axe.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_rotate_axe.c) |
| `0C077E40-0C07875C` | [`src/lib/naomi/nl_perspective.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_perspective.c) |
| `0C078760-0C078A88` | [`src/lib/sdk/nl_project_viewport.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_project_viewport.c) |
| `0C080C34-0C080C48` | [`src/lib/libc/libc_strcpy.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_strcpy.c) |
| `0C080CA0-0C080D78` | [`src/lib/sdk/nl_material_bits.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_material_bits.c) |
| `0C0875A4-0C0875F4` | [`src/lib/libc/libc_acosf.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_acosf.c) |
| `0C087638-0C087730` | [`src/lib/libc/libc_in_coss.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_in_coss.c) |
| `0C087730-0C087E9C` | [`src/lib/libc/libc_xtostr.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_xtostr.c) |
| `0C08808C-0C0881C0` | [`src/lib/libc/libc_its.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_its.c) |
| `0C0881C0-0C0884EC` | [`src/lib/libc/libc_xti.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_xti.c) |
| `0C0885E8-0C0886EC` | [`src/lib/libc/libc_calcnpw.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_calcnpw.c) |
| `0C0886EC-0C0889D4` | [`src/lib/libc/libc_log10.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_log10.c) |
| `0C088B50-0C088C64` | [`src/lib/libc/libc_unpack.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_unpack.c) |
| `0C088CB4-0C088E58` | [`src/lib/libc/libc_div64.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_div64.c) |
| `0C088EEC-0C088F5C` | [`src/lib/libc/libc_mult64.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_mult64.c) |
| `0C088F7C-0C0890DC` | [`src/lib/libc/libc_power.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_power.c) |
| `0C0890DC-0C0891BC` | [`src/lib/libc/libc_rnd.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_rnd.c) |
| `0C089238-0C08927C` | [`src/lib/libc/libc_add.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_add.c) |
| `0C08927C-0C08934C` | [`src/lib/libc/libc_mult.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_mult.c) |
| `0C08934C-0C0893E4` | [`src/lib/libc/libc_pow10.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/libc_pow10.c) |
| `0C1654EC-0C165554` | [`src/lib/adx/kb_cfg_ini.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/adx/kb_cfg_ini.c) |
| `0C16C138-0C16C204` | [`src/lib/libc/sy_g2_dma_reset.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/libc/sy_g2_dma_reset.c) |
| `0C16DF44-0C16DF54` | [`src/lib/katana/vmsfs_memcpyl.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/katana/vmsfs_memcpyl.c) |
