# Credits

- **[consolesplayingconsoles](https://github.com/consolesplayingconsoles)** made
  [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff) and
  [crazy-taxi-decomp](https://github.com/consolesplayingconsoles/crazy-taxi-decomp). The build and compare tools and the generated C in
  `ct1-us/` and `ct2-us/` come from there; we changed many of them. This project could not exist without that work. The author has not reviewed or
  endorsed this repo. If you are the author and want something changed or removed, open an issue and we will do it.
- **reshaped (Kyle Mayer)** and contributors made the matching decomps of
  [Sonic Adventure](https://github.com/reshaped/sonic-adventure),
  [Sonic Adventure 2](https://github.com/reshaped/sonic-adventure-2) and
  [Jet Set Radio](https://github.com/reshaped/jet-set-radio). They solved most of Sega's library code, and wrote down many
  compiler facts we use. **Their library C is copied here**: `sdk_sa1/`, `sdk_sa2/` and `sdk_jsr/` in both game folders, unchanged unless the
  `ORIGIN.md` beside it says so. All credit for it is theirs. See each ORIGIN.md for adapted units.
  Their assembly files are in `src/jsr_asm/` and `src/sa2_asm/`.
  More of it is in `ct1-us/src/jsr_cut/` and `ct2-us/src/sa2_cut/`, with small changes listed there.
- **[gibletto](https://github.com/gibletto/mvc2-naomi-dc)** and contributors decompiled Marvel vs. Capcom 2. Their work showed that parts
  of Sega's graphics library are assembly, where each file starts and what the routines are called. **Some of their files are
  copied here**, `nlintr.c`, `nlstrip.c` and the headers they need, with our changes, in `ct1-us/src/gibletto/` and `ct2-us/src/gibletto/`. These stay under
  their license, the GNU AGPL-3.0. See the `LICENSE` and `ORIGIN.md` beside them.
- **[FrescoFlacko](https://github.com/FrescoFlacko)** made the matching decomps of
  [Power Stone](https://github.com/FrescoFlacko/power-stone), [Power Stone 2](https://github.com/FrescoFlacko/power-stone-2) and
  [SoulCalibur](https://github.com/FrescoFlacko/soulcalibur). **Library C from the first two is copied here**: `src/power_stone/` and
  `src/power_stone2/` in both game folders. All credit for it is theirs. The `ORIGIN.md` in each folder lists every piece.
  Power Stone 2 is under the MIT license, whose text is in each `src/power_stone2/LICENSE`.
- **[decomp.me](https://decomp.me)** and **[decompals/wibo](https://github.com/decompals/wibo)**: the compiler archive and the
  program that runs it on Linux.
- **[Ghidra](https://github.com/NationalSecurityAgency/ghidra)**, for first drafts.

Crazy Taxi belongs to Sega. The work named above keeps its authors' rights; our [LICENSE](LICENSE) does not cover it.
