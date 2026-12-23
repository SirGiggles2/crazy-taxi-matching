/* Partial, not a build unit yet: 0C073200-0C073460, options +r32 -align16 -macsave=1 -round=zero. */
/* Crazy Taxi 1 US 0C073200-0C073460: the nl library's palettes, 8 byte entries that own runs of 16 colours in a 64 bit map.
   Exact alone: nlFreePaletteAll, nlFreePalette, nlGetPaletteID, nlReloadPalette8888.
   Open: nlInitPalette (7), nlReloadPalette (8), nlSearchPalette (90), nlSetPaletteMap (10). */

typedef struct { short start; signed char bank; unsigned char num; short ref, id; } PALETTE;
typedef struct { char mode, table; short pad; short num; char pad2[16]; PALETTE *pal; } PALETTES;

extern PALETTES D_0c2b5060;
extern short D_0c2ac168[4];         /* one bit for each run of 16 colours in use */
int nlSetPaletteData(int first, void *data, int num);

void nlInitPalette(PALETTE *p, int n)
{
    int i;

    D_0c2b5060.pal = p;
    D_0c2b5060.num = n;
    while (n-- != 0) {
        p->id = -1;
        p->start = -1;
        p->bank = -1;
        p->ref = 0;
        p->num = 0;
        p++;
    }
    for (i = 0; i < 4; i++) D_0c2ac168[i] = 0;
}

void nlFreePaletteAll(void)
{
    nlInitPalette(D_0c2b5060.pal, D_0c2b5060.num);
}

void nlFreePalette(int no)
{
    register PALETTE *p;
    register short *map;
    register int one;
    int lim, n, start, bit, i;

    one = 1;
    p = D_0c2b5060.pal;
    p += no;
    if (p->ref > one) {
        p->ref--;
    } else {
        lim = 0x10000;
        n = p->num;
        start = p->start;
        p->id = -1;
        p->start = -1;
        p->bank = -1;
        p->ref = 0;
        bit = one << (start & 15);
        i = start >> 4;
        map = &D_0c2ac168[i];
        while (n-- > 0) {
            *map &= ~bit;
            bit += bit;
            if (bit == lim) {
                bit = one;
                map++;
            }
        }
    }
}

int nlGetPaletteID(int no)
{
    return D_0c2b5060.pal[no].start;
}

void nlReloadPalette(int no, void *data)
{
    PALETTE *p;
    int start, num;

    p = D_0c2b5060.pal;
    p += no;
    if (p->ref != 0) {
        start = p->start;
        num = p->num;
        nlSetPaletteData(start << 4, data, num << 4);
    }
}

void nlReloadPalette8888(int no, void *data)
{
    nlReloadPalette(no, data);
}

int nlSearchPalette(int type, int num)
{
    int i, j, bit, run, found;
    short *map = D_0c2ac168;

    num = (num + 15) >> 4;
    found = -1;
    run = 0;
    if (type == 16) {
        for (i = 0; i < 4; i++) {
            bit = 1;
            for (j = 0; j < 16; j++) {
                if (!(map[i] & bit)) {
                    if (run++ == 0) found = i * 16 + j;
                    if (run >= num) break;
                } else {
                    run = 0;
                }
                bit += bit;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (!(map[i] & ((1 << num) - 1))) {
                found = i * 16;
                run = num;
                break;
            }
        }
    }
    if (run < num) found = -1;
    return found;
}

void nlSetPaletteMap(int start, int num)
{
    register int n;
    register int bit;
    int i, lim;
    register short *map;

    n = num;
    lim = 0x10000;
    i = start >> 4;
    bit = 1 << (start & 15);
    n += 15;
    n >>= 4;
    map = &D_0c2ac168[i];
    while (n-- > 0) {
        *map |= bit;
        bit += bit;
        if (bit >= lim) {
            map++;
            bit = 1;
        }
    }
}
