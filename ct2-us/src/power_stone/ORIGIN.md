# CT2 units cut from FrescoFlacko/power-stone

The C in this folder comes from [FrescoFlacko/power-stone](https://github.com/FrescoFlacko/power-stone/tree/cdc9f53). **All credit for it goes to FrescoFlacko.**
That code has no open license. The owner of this repo has permission to copy it as long as credit is given; ask the author before you copy it elsewhere.

What we changed: only the functions whose bytes are the same in Crazy Taxi are kept, the others are declared, and names we already had were put in.
Files with an `ASM:` line at the top hold inline assembly (matrix and FPU bank instructions) from the source linked below, except `nl_model_visible_0c0769a0.c` (see there). We believe Sega's code was assembly there, because of how it uses the registers and banks.
The small ones also end the way the compiler ends inline assembly (`tools/shcmatch/asmhint.py`). It is not proven; C that matches is welcome.
`FSRRA` and `FSCA` are written as `.DATA.W`, because the old assembler does not know them. The other files have no inline assembly.


Files with more changes, because Crazy Taxi 2 has another version of the library:

- `nl_display_0c06f8c0.c`: three small functions were added at the start and four later in the file (`gfx_init_display_mode_1`, `FUN_0c06f840`, `gfx_get_metrics_time_5`, `gfx_get_metrics_time_3`), some functions were rewritten to do what this version does (display set-up, frame time weights, metrics, the fatal error stop), and several fields and addresses are different.
- `nl_texture_manager_0c06ef10.c`: the texture load asks a callback for other data first, and there is one new function that sets this callback. Built with SHC 5.1 R03.
- `nl_model_visible_0c0769a0.c`: `nl_model_is_visible` is rewritten for this version (it also subtracts the screen shift). `nl_set_cull_range` (assembly, copied from our own listing: it writes routine addresses into two pointer tables), `nlInvLightVector` and `nlInvLightVectorUseViewMatrix` are new, written from our own listing.
- `nl_text_printer_0c071a80.c`: the unused number printing functions are gone, `dbg_text_set_z` and `dbg_text_set_tile_clip` are new, the depth is a variable, and `nlLocate` adds the screen position and handles a turned screen. The first word of a glyph packet is 0xF0000000.
- `nl_project_viewport_0c074eb0.c`: the window function doubles the height values for low screens, the clip rectangle is limited to the screen and scaled for some TV modes, and the matrix product is its own function, which `nlMakeFastModelProjectMatrix` jumps to. In `nlMakeProjConvMat` and the window function the names of the two screen centers were swapped.
- `nl_objput_0c076690.c`: rewritten for this version. The model is read as `int *`. New here: the build date, the separate setters for fade base and offset, and the blend mode. The two constants of the light table differ slightly from Crazy Taxi 1.
- `nl_texture_bind_0c0756f0.c`: The load, set and free functions have one more argument: with 1 the texture number is first looked up in the table of the caller. The free function works in steps: it stops after each texture it freed and hands back where to go on. Dead lines (`if (0U)`) were added to get the registers right.
- `nl_fog_0c0720b0.c`: all five functions of the file, with our names. `FUN_0c071a20` was added here.

The `libc_*` units are built with `-pic=1`.

| Address | Original file |
|---|---|
| `0C06EF10-0C06F5E4` | [`src/lib/sdk/nl_texture_manager.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_texture_manager.c) |
| `0C06F5F0-0C06F83C` | [`src/lib/sdk/nl_palette.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_palette.c) |
| `0C06F8C0-0C070CC0` | [`src/lib/naomi/nl_display.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_display.c) |
| `0C071A80-0C0720AC` | [`src/lib/naomi/nl_text_printer.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_text_printer.c) |
| `0C0720B0-0C0721D8` | [`src/lib/sdk/nl_fog.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_fog.c) |
| `0C0728A0-0C072928` | [`src/lib/sdk/nl_matrix_add.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_add.c) |
| `0C072930-0C072948` | [`src/lib/sdk/nl_calc_point.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_calc_point.c) |
| `0C072950-0C07298C` | [`src/lib/naomi/nl_calc_points.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_calc_points.c) |
| `0C072990-0C0729A8` | [`src/lib/sdk/nl_calc_vector.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_calc_vector.c) |
| `0C0729B0-0C072A98` | [`src/lib/naomi/nl_matrix_copy.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_copy.c) |
| `0C072AA0-0C072AFC` | [`src/lib/sdk/nl_matrix_invert_ortho.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_invert_ortho.c) |
| `0C072BF0-0C072C1C` | [`src/lib/sdk/nl_matrix_store8.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_store8.c) |
| `0C072C20-0C072D00` | [`src/lib/naomi/nl_matrix_get.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_get.c) |
| `0C072D10-0C072DB8` | [`src/lib/naomi/nl_matrix_init.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_matrix_init.c) |
| `0C072DC0-0C073008` | [`src/lib/sdk/nl_matrix_invert.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_invert.c) |
| `0C073010-0C0732CC` | [`src/lib/sdk/nl_look_at.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_look_at.c) |
| `0C0732D0-0C0732F8` | [`src/lib/sdk/nl_matrix_load8.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_load8.c) |
| `0C073620-0C073654` | [`src/lib/sdk/nl_matrix_multiply8.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_multiply8.c) |
| `0C073660-0C073694` | [`src/lib/sdk/nl_matrix_multiply_rev8.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_multiply_rev8.c) |
| `0C0736A0-0C0736E0` | [`src/lib/sdk/nl_matrix_multiply_rev.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_multiply_rev.c) |
| `0C073A90-0C073B60` | [`src/lib/sdk/nl_matrix_invert_rigid.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_invert_rigid.c) |
| `0C073B60-0C073BA0` | [`src/lib/naomi/nl_rotate_axis.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_rotate_axis.c) |
| `0C073BA0-0C073BCC` | [`src/lib/sdk/nl_rotate_ax.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_ax.c) |
| `0C073BD0-0C073BF8` | [`src/lib/sdk/nl_rotate_x_sc.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_x_sc.c) |
| `0C073C00-0C073CE4` | [`src/lib/naomi/nl_rotate_axe.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_rotate_axe.c) |
| `0C073D50-0C073D78` | [`src/lib/sdk/nl_rotate_ay.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_ay.c) |
| `0C073D80-0C073DD8` | [`src/lib/sdk/nl_rotate_y_sc.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_y_sc.c) |
| `0C073E10-0C073E38` | [`src/lib/sdk/nl_rotate_az.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_rotate_az.c) |
| `0C074040-0C07409C` | [`src/lib/sdk/nl_scale.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_scale.c) |
| `0C0740A0-0C0740B0` | [`src/lib/sdk/nl_matrix_subtract.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_subtract.c) |
| `0C074100-0C07412C` | [`src/lib/sdk/nl_matrix_transpose.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_transpose.c) |
| `0C074130-0C074140` | [`src/lib/sdk/nl_translate.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_translate.c) |
| `0C074180-0C0741CC` | [`src/lib/sdk/nl_matrix_unit.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_matrix_unit.c) |
| `0C074240-0C074258` | [`src/lib/sdk/nl_vec3_dot.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_vec3_dot.c) |
| `0C074260-0C074280` | [`src/lib/sdk/nl_vec3_distance.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_vec3_distance.c) |
| `0C074360-0C074390` | [`src/lib/sdk/nl_vec3_length.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_vec3_length.c) |
| `0C0743D0-0C0745AC` | [`src/lib/sdk/nl_vec3_normal.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_vec3_normal.c) |
| `0C0745B0-0C074EA4` | [`src/lib/naomi/nl_perspective.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_perspective.c) |
| `0C074EB0-0C0755E8` | [`src/lib/sdk/nl_project_viewport.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_project_viewport.c) |
| `0C075650-0C075688` | [`src/lib/sdk/nl_projected_basis.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_projected_basis.c) |
| `0C0756F0-0C075E00` | [`src/lib/sdk/nl_model_bind.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_model_bind.c) |
| `0C076690-0C07699C` | [`src/lib/naomi/nl_objput.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/naomi/nl_objput.c) |
| `0C0769A0-0C076D90` | [`src/lib/sdk/nl_model_visible.c`](https://github.com/FrescoFlacko/power-stone/blob/cdc9f53/src/lib/sdk/nl_model_visible.c) |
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
