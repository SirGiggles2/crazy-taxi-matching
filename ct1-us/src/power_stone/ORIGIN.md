# CT1 units cut from FrescoFlacko/power-stone

The C in this folder comes from [FrescoFlacko/power-stone](https://github.com/FrescoFlacko/power-stone/tree/cdc9f53). **All credit for it goes to FrescoFlacko.**
That code has no open license. The owner of this repo has permission to copy it as long as credit is given; ask the author before you copy it elsewhere.

What we changed: only the functions whose bytes are the same in Crazy Taxi are kept, the others are declared, and names we already had were put in.
Files with an `ASM:` line at the top hold inline assembly (matrix and FPU bank instructions) from the source linked below, except `nl_model_visible_0c0791d0.c` (see there). We believe Sega's code was assembly there, because of how it uses the registers and banks.
The small ones also end the way the compiler ends inline assembly (`tools/shcmatch/asmhint.py`). It is not proven; C that matches is welcome.
`FSRRA` and `FSCA` are written as `.DATA.W`, because the old assembler does not know them. The other files have no inline assembly.


Files with more changes, because Crazy Taxi has another version of the library:

- `nl_texture_manager_0c072b10.c`: the texture load asks a callback for other data first, and there is one new function that sets this callback.
- `nl_model_visible_0c0791d0.c`: `nl_model_is_visible` is rewritten for this version (it also subtracts the screen shift). `nl_set_cull_range` (assembly, copied from our own listing: it writes routine addresses into two pointer tables), `nlInvLightVector` and `nlInvLightVectorUseViewMatrix` are new, written from our own listing.
- `nl_text_printer_0c0754a0.c`: the unused number printing functions are gone, `nlPrintSetZ` and `nlPrintTileClipMode` are new, the depth is a variable, and `nlLocate` adds the screen position and handles a turned screen.
- `nl_project_viewport_0c078760.c`: the window function doubles the height values for low screens, the clip rectangle is limited to the screen, and the matrix product is its own function, which `nlMakeFastModelProjectMatrix` jumps to. The names of the two screen centers are swapped in the whole file, because Crazy Taxi 1 mixes them up in `nlProjectScreen`.
- `nl_objput_0c078ec0.c`: rewritten for this version. The model is read as `int *`. New here: the build date, the separate setters for fade base and offset, and the blend mode.
- `nl_texture_bind_0c079720.c`: The load, set and free functions have one more argument: with 1 the texture number is first looked up in the table of the caller. Dead lines (`if (0U)`) were added to get the registers right.

The `libc_*` units are built with `-pic=1`.

| Address | Original file |
|---|---|
| `0C072B10-0C0731F4` | [`src/lib/sdk/nl_texture_manager.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_texture_manager.c) |
| `0C073200-0C07345C` | [`src/lib/sdk/nl_palette.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_palette.c) |
| `0C0754A0-0C075ACC` | [`src/lib/naomi/nl_text_printer.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_text_printer.c) |
| `0C075AD0-0C075BB4` | [`src/lib/sdk/nl_fog.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_fog.c) |
| `0C076130-0C0761B8` | [`src/lib/sdk/nl_matrix_add.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_add.c) |
| `0C0761C0-0C0761D8` | [`src/lib/sdk/nl_calc_point.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_calc_point.c) |
| `0C0761E0-0C07621C` | [`src/lib/naomi/nl_calc_points.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_calc_points.c) |
| `0C076220-0C076238` | [`src/lib/sdk/nl_calc_vector.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_calc_vector.c) |
| `0C076240-0C076328` | [`src/lib/naomi/nl_matrix_copy.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_copy.c) |
| `0C076480-0C0764AC` | [`src/lib/sdk/nl_matrix_store8.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_store8.c) |
| `0C0764B0-0C076590` | [`src/lib/naomi/nl_matrix_get.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_get.c) |
| `0C076590-0C0765A0` | [`src/lib/sdk/nl_get_translate.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_get_translate.c) |
| `0C0765A0-0C076648` | [`src/lib/naomi/nl_matrix_init.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_init.c) |
| `0C076650-0C076898` | [`src/lib/sdk/nl_matrix_invert.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_invert.c) |
| `0C0768A0-0C076B5C` | [`src/lib/sdk/nl_look_at.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_look_at.c) |
| `0C076B60-0C076B88` | [`src/lib/sdk/nl_matrix_load8.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_load8.c) |
| `0C076B90-0C076EA4` | [`src/lib/sdk/nl_matrix_multiply.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_multiply.c) |
| `0C076EB0-0C076EE4` | [`src/lib/sdk/nl_matrix_multiply8.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_multiply8.c) |
| `0C076EF0-0C076F24` | [`src/lib/sdk/nl_matrix_multiply_rev8.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_multiply_rev8.c) |
| `0C076F30-0C076F70` | [`src/lib/sdk/nl_matrix_multiply_rev.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_multiply_rev.c) |
| `0C077320-0C0773F0` | [`src/lib/sdk/nl_matrix_invert_rigid.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_invert_rigid.c) |
| `0C0773F0-0C077430` | [`src/lib/naomi/nl_rotate_axis.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_rotate_axis.c) |
| `0C077430-0C07745C` | [`src/lib/sdk/nl_rotate_ax.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_ax.c) |
| `0C077460-0C077488` | [`src/lib/sdk/nl_rotate_x_sc.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_x_sc.c) |
| `0C077490-0C077574` | [`src/lib/naomi/nl_rotate_axe.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_rotate_axe.c) |
| `0C077580-0C0775D4` | [`src/lib/sdk/nl_rotate_yz.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_yz.c) |
| `0C0775E0-0C077608` | [`src/lib/sdk/nl_rotate_ay.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_ay.c) |
| `0C077610-0C077668` | [`src/lib/sdk/nl_rotate_y_sc.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_y_sc.c) |
| `0C077670-0C077694` | [`src/lib/sdk/nl_rotate_xz.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_xz.c) |
| `0C0776A0-0C0776C8` | [`src/lib/sdk/nl_rotate_az.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_az.c) |
| `0C0776D0-0C077728` | [`src/lib/sdk/nl_rotate_xy.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_xy.c) |
| `0C077730-0C077754` | [`src/lib/sdk/nl_rotate_z_sc.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_z_sc.c) |
| `0C0778D0-0C07792C` | [`src/lib/sdk/nl_scale.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_scale.c) |
| `0C077930-0C077990` | [`src/lib/sdk/nl_matrix_subtract.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_subtract.c) |
| `0C077990-0C0779BC` | [`src/lib/sdk/nl_matrix_transpose.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_transpose.c) |
| `0C0779C0-0C0779D0` | [`src/lib/sdk/nl_translate.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_translate.c) |
| `0C077A10-0C077A5C` | [`src/lib/sdk/nl_matrix_unit.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_unit.c) |
| `0C077AD0-0C077AE8` | [`src/lib/sdk/nl_vec3_dot.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_vec3_dot.c) |
| `0C077AF0-0C077B10` | [`src/lib/sdk/nl_vec3_distance.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_vec3_distance.c) |
| `0C077BF0-0C077C20` | [`src/lib/sdk/nl_vec3_length.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_vec3_length.c) |
| `0C077C60-0C077E3C` | [`src/lib/sdk/nl_vec3_normal.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_vec3_normal.c) |
| `0C077E40-0C07875C` | [`src/lib/naomi/nl_perspective.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_perspective.c) |
| `0C078760-0C078DB8` | [`src/lib/sdk/nl_project_viewport.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_project_viewport.c) |
| `0C078E20-0C078E58` | [`src/lib/sdk/nl_projected_basis.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_projected_basis.c) |
| `0C078EC0-0C0791CC` | [`src/lib/naomi/nl_objput.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_objput.c) |
| `0C0791D0-0C0795C0` | [`src/lib/sdk/nl_model_visible.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_model_visible.c) |
| `0C079720-0C079D80` | [`src/lib/sdk/nl_model_bind.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_model_bind.c) |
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
