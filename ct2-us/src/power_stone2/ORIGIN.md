# CT2 units from FrescoFlacko/power-stone-2

The C in this folder comes from [FrescoFlacko/power-stone-2](https://github.com/FrescoFlacko/power-stone-2/tree/dea4d1c). **All credit for it goes to FrescoFlacko.**
That code is under the MIT license. The copyright line and the full license text are in [`LICENSE`](LICENSE) beside this file.

What we changed: only the functions whose bytes are the same in Crazy Taxi are kept, the others are declared, and names we already had were put in. A row with two files is those two files joined into one.
No inline assembly was copied.

| Address | Original file |
|---|---|
| `0C168ED8-0C169950` | [`src/sdk/adx/middleware_mw_rna_sound_port.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/middleware_mw_rna_sound_port.c), [`src/sdk/adx/nlsnd_stream_and_sound_controls.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/nlsnd_stream_and_sound_controls.c); changed: loops over the channels, version string read in `mwSbInit` |
| `0C169950-0C169AD0` | [`src/sdk/adx/mwsnd_pcm_dma_transfer.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/mwsnd_pcm_dma_transfer.c) |
| `0C169AD0-0C169B48` | [`src/sdk/adx/m8g_0c2dce0a.c`](https://github.com/FrescoFlacko/power-stone-2/blob/dea4d1c/src/sdk/adx/m8g_0c2dce0a.c) |
