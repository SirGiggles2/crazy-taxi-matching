# CT1 units from FrescoFlacko/power-stone-2

The C in this folder comes from [FrescoFlacko/power-stone-2](https://github.com/FrescoFlacko/power-stone-2/tree/dea4d1c). **All credit for it goes to FrescoFlacko.**
That code is under the MIT license. The copyright line and the full license text are in [`LICENSE`](LICENSE) beside this file.

What we changed: only the functions whose bytes are the same in Crazy Taxi are kept, the others are declared, and names we already had were put in. A row with two files is those two files joined into one.
No inline assembly was copied.

| Address | Original file |
|---|---|
| `0C14F73C-0C14F838` | [`src/sdk/adx/adx_subsystem_lifecycle.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/adx_subsystem_lifecycle.c) |
| `0C14F838-0C14FA44` | [`src/sdk/adx/adx_input_start.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/adx_input_start.c) |
| `0C150504-0C151234` | [`src/sdk/adx/adxf_disc_file_system.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/adxf_disc_file_system.c) |
| `0C16669C-0C166C7C` | [`src/sdk/adx/sofdec_adx_stream_reader.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/sofdec_adx_stream_reader.c) |
| `0C169868-0C169898` | [`src/sdk/adx/sj_split_chunk.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/sj_split_chunk.c) |
| `0C16C0B0-0C16C138` | [`src/sdk/shinobi/sdk_g2_completion.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/shinobi/sdk_g2_completion.c) |
| `0C16F5FC-0C16F98C` | [`src/sdk/adx/middleware_mw_rna_sound_port.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/middleware_mw_rna_sound_port.c) |
| `0C16F98C-0C1701C0` | [`src/sdk/adx/nlsnd_stream_and_sound_controls.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/nlsnd_stream_and_sound_controls.c) and [`src/sdk_c2c2992.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk_c2c2992.c) and [`src/gen_d.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/gen_d.c) and [`src/gen_cg.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/gen_cg.c) and [`src/gen_de.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/gen_de.c) and [`src/gen_db.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/gen_db.c) and [`src/sdk/adx/mwsnd_pcm_dma_transfer.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/mwsnd_pcm_dma_transfer.c) |
| `0C1701C0-0C170238` | [`src/sdk/adx/m8g_0c2dce0a.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/m8g_0c2dce0a.c) |
| `0C170530-0C170550` | [`src/sdk/shinobi/shinobi_g2_dma_suspend_register.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/shinobi/shinobi_g2_dma_suspend_register.c) |
