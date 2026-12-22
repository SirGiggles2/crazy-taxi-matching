# Matching pilot 1: ten AI workers, one function each (2026-12-09)

Question: can a worker rewrite one generated function so SHC 5.1r03 gives Sega's instructions, and at what cost?
Setup: CT2 US. Ten functions from `tools/shcmatch/score.sh` results, five near (score 5 to 20) and five typical
(score 21 or more, 25 to 60 instructions), every k-th from the list, no `libs_` or `hand_` files. Each worker got its own
copy of one file, `tools/shcmatch` style compare (`fcmp.py -v --score`), a limit of 30 compile tries, and a list of known
SHC habits. Model: Sonnet. I re-ran the compare on every claimed match myself and checked what else changed in the file.

| Worker | Function | Size | Start | Best | Tries | Result |
|---|---|---|---|---|---|---|
| w1 | mwlRnaAddFlshPos | 24 | 9 | 0 | 9 | MATCH (verified, 9 lines changed) |
| w2 | FUN_0c062258 | 12 | 11 | 11 | 12 | no: same instructions, other registers |
| w3 | FUN_0c010092 | 10 | 17 | 8 | 4 | not counted: written as inline assembly, compare tool cannot score it, bytes unverified |
| w4 | cvFsClose | 25 | 12 | 9 | 2 | no: Sega uses `bra` to same-file callees |
| w5 | FUN_0c14b460 | 12 | 17 | 0 | 1 | MATCH (verified, 10 lines changed) |
| w6 | FUN_0c030eee | 60 | 100 | 58 | 18 | no: SHC shares 0.0 and 1.0 across three clamps, Sega reloads them |
| w7 | FUN_0c16b442 | 36 | 65 | 39 | 6 | no: `bsr` call changes register use |
| w8 | SJUNI_Create | 53 | 61 | 0 | 3 | MATCH (verified; only line endings and the function changed) |
| w9 | FUN_0c0777e8 | 50 | 48 | 32 | 8 | no: empty slot after every call; cause unproven (`-optimize=0` made it worse) |
| w10 | FUN_0c01c134 | 59 | 27 | 0 | 3 | MATCH (verified, 17 lines changed) |

Verified matches: 4 of 10 (40%): 2 of 5 near, 2 of 5 typical. Tries to match: 1, 3, 3, 9. Each worker used about 63k to
98k tokens (average about 76k) and 30 seconds to 3 minutes. Small sample, chosen by position in a list: a rough rate.

## What made the difference (reusable recipes)

- Put a call inside the `return` expression so SHC emits a tail call (`jmp`): `return ((int (*)(void))p->fn)();` (w5).
- Write floats as float literals so SHC puts them in the function's own pool. The generated C read them from a
  wrong address (w10).
- Take globals through named pointer locals when Sega loads the addresses first, in order (w10).
- `a += b` instead of `a = a + b` can change load order. A zero stored through a local `z = 0` can move `mov #0,rN`
  earlier (w1).
- A local struct type with the exact size (48 bytes) gave the base-register addressing; a 56-byte guess made SHC use
  `mul.l` (w8).
- Plain signed `/ 2` instead of an unsigned shift trick matched the `shar/addc` sequence (w7).

## Causes that C inside the function cannot fix

- Same-file calls (`bsr`, and `bra` for tail calls): 2 of 10 (w4, w7). Needs the function compiled together with its
  file group (`tools/shcmatch/groups.py`).
- Register choice (w2) and constant sharing (w6): not solved in 12 and 18 tries.
- A routine called with arguments in r0 to r2 (w3): probably written in assembly by Sega.
- Possibly per-file compiler options (w9): `-optimize=0|1`, `-speed|-size`, `-loop`, `-inline`, `-rtnext`, `-case`,
  `-abs16`, `-align16` are the options SHC 5.1r03 lists. Not searched yet.

## Verified matched C (CT2 US, our own code)

```c
int mwlRnaAddFlshPos(int a4)
{
    int z;
    (((struct o50_uint *)(a4))->v) = ((int)((int)(((((struct o50_int *)(a4))->v)) + ((((struct o58_int *)(a4))->v))) % (int)(*(int *)((a4 + 0x28)))));
    z = 0;
    (((struct o54_int *)(a4))->v) += (((struct o58_int *)(a4))->v);
    (((struct o58_uint *)(a4))->v) = z;
    return 0x58;
}

int FUN_0c14b460(void)
{
    int t0;

    t0 = *(int *)0xC1737F8;
    if (t0 != 0) {
        return ((int (*)(void))(((struct o54_int *)(t0))->v))();
    }
    return 0x0;
}

int FUN_0c01c134(int a4, int a5, int a6, int a7)
{
    unsigned int *pa = (unsigned int *)0xC1EC744;
    unsigned int *pb = (unsigned int *)0xC1EC74C;
    unsigned int *pc = (unsigned int *)0xC1EC840;
    *pa = *pa + 1;
    *pb = 0;
    *pc = 0x11;
    nlInitEvent();
    FUN_0c01e6f0();
    FUN_0c058e82();
    mpvvlc_InitMbai();
    FUN_0c03386a(0x0);
    FUN_0c03393c(0.05f);
    FUN_0c033942(0.1f);
    *(unsigned int *)0xC1ECC94 = 0x0;
    FUN_0c05305e(0x0, 0x0);
    if ((int)(*(int *)0xC11D044) > 0) {
        *(unsigned int *)0xC11D044 = 0x384;
        FUN_0c058f64(0xC11D02C, 0x0, 0x78, 0x0);
    }
    FUN_0c02024c();
    return gdc_FileLoadInit();
}

int SJUNI_Create(int a4, int a5, int a6)
{
    struct sj { unsigned int f0; signed char b4; unsigned char b5; unsigned char p6[2]; unsigned int f8; unsigned int fc; unsigned int f10; unsigned int p14[5]; unsigned int f28; unsigned int f2c; };
    register int t0;
    struct sj *p;

    for (t0 = 0; t0 < 0x40; t0++) {
        if (((struct sj *)0xC3061E8)[t0].b4 == 0) break;
    }
    if (t0 == 64) {
        return 0x0;
    }
    p = &((struct sj *)0xC3061E8)[t0];
    p->b4 = 0x1;
    p->b5 = a4;
    p->f0 = 0xC1743A4;
    p->b5 = a4;
    p->f8 = 0xC17185C;
    p->fc = a5;
    p->f10 = ((unsigned int)((unsigned int)a6 >> 2) >> 2);
    p->f28 = 0xC1652D2;
    p->f2c = (unsigned int)p;
    SJUNI_Reset((int)p);
    return (int)p;
}
```

Not yet put into `src/`. They match under single-file compile with the harness flags. Whether the whole executable
still prints `MATCH` with them in place has not been tested.
