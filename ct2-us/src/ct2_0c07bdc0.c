/* @unit 0C07BDC0-0C07D21C +r32 +res00 -extra=a=400 -macsave=1 */
typedef struct { int magic; int id; int size; } PACK;
typedef struct { int id; int base; int size; } PACKSLOT;    /* id -1: free */
typedef struct { signed char open; signed char playing; short bits; int buf[2]; int freq; int pos; int key; int mode; } STREAM;
typedef struct { int state; int words; int size; int left; int rest; char *src; char *dst; int dst0; } BGLOAD;
extern PACKSLOT D_0c2c21e8[8];
extern STREAM D_0c2c2108[8];
extern volatile int D_0c2c20b8;     /* request lock */
extern int D_0c2c20bc;
extern int D_0c2c20c0;
extern int D_0c2c20c4;              /* where packs start */
extern int D_0c2c20c8;
extern int D_0c2c20cc;              /* size of sound memory */
extern int D_0c2c20d0;              /* bytes used by packs */
extern unsigned int D_0c2c20e0;     /* version of the driver program */
extern BGLOAD D_0c2c20e4;
extern BGLOAD *D_0c2c2104;
extern char D_0c113318[];
extern char D_0c1132b4[];
extern char D_0c113294[];
int syG2Write();
int syG2Read();
int FUN_0c07c8be(int cmd);
int FUN_0c07b84a(void);

int FUN_0c07b6c0(int v, int adr)
{
    syG2Write(&v, adr, 4, 1, 0, 0);
    return 0;
}

int FUN_0c07b6e6(int adr)
{
    int v;

    syG2Read(adr, &v, 4, 1, 0, 0);
    return v;
}

int FUN_0c07b706(void)
{
    int i;

    for (i = 0; i < 0x400000; i++) {
        if (FUN_0c07c8be(0x18a0) == 0) return 0;
    }
    return -256;
}

int FUN_0c07b734(void)
{
    int i;

    for (i = 0; i < 0x400000; i++) {
        if (FUN_0c07b6e6(0xa08000b4) != 0) return 0;
    }
    return -256;
}

int FUN_0c07b760(void)
{
    int i;

    for (i = 0; i < 0x1000000; i++) {
        if (FUN_0c07b84a() == 0) return 0;
    }
    return -256;
}

int FUN_0c07b786(void)
{
    int i;

    FUN_0c07b6c0(1, 0xa08000b0);
    for (i = 0; i < 0x400000; i++) {
        if (FUN_0c07b6e6(0xa08000b4) == 0) goto ok;
    }
    return -256;
ok:
    FUN_0c07b6c0(0, 0xa08000b0);
    return 0;
}

int FUN_0c07b7e0(int src, int dst, int size)
{
    int i;

    FUN_0c07b6c0(src + 0x5f800000, 0xa0800090);
    FUN_0c07b6c0(dst + 0x5f800000, 0xa0800094);
    FUN_0c07b6c0(size, 0xa0800098);
    for (i = 0; i < 0x400000; i++) {
        if (FUN_0c07b6e6(0xa0800098) != 0) goto set;
    }
    return -256;
set:
    for (i = 0; i < 0x400000; i++) {
        if (FUN_0c07c8be(0x2000a0) == 0) goto ok;
    }
    return -256;
ok:
    return 0;
}

int FUN_0c07b84a(void)
{
    if (FUN_0c07b6e6(0xa0800098)) return 1;
    return 0;
}

int FUN_0c07b864(PACK *pack, int no, int room)
{
    int size, end, i;
    char *p, *s;

    if (no < 0 || no >= 8) return -1;
    p = (char *)pack;
    s = D_0c113318;
    for (i = 0; i < 4; i++) {
        if (*p++ != *s++) return -2;
    }
    if (D_0c2c21e8[no].id != -1) return -3;
    size = pack->size;
    end = FUN_0c07b6e6(0xa0800088);
    if (room) {
        if (room & 3) return -6;
        if (room < size) return -6;
        size = room;
    }
    if (size + D_0c2c20d0 > end) return -4;
    if (D_0c2c2104->state) return -5;
    return 0;
}

int FUN_0c07b91c(PACK *pack, int no)
{
    int i, size;
    char *p, *s;

    if (no < 0 || no >= 8) return -1;
    p = (char *)pack;
    s = D_0c113318;
    for (i = 0; i < 4; i++) {
        if (*p++ != *s++) return -2;
    }
    if (D_0c2c21e8[no].id == -1) return -3;
    size = pack->size;
    if (D_0c2c21e8[no].size < size) return -4;
    if (D_0c2c2104->state) return -5;
    return 0;
}

int FUN_0c07b97e(int no, int id, int size, int *rest)
{
    int sum, i, addr;

    D_0c2c20d0 += size;
    D_0c2c21e8[no].size = size;
    D_0c2c21e8[no].id = id;
    FUN_0c07b6c0(id, no * 4 + 0xa0800060);
    addr = sum = 0;
    for (i = no - 1; i >= 0; i--) {
        if (D_0c2c21e8[i].id != -1) {
            addr = D_0c2c21e8[i].base + D_0c2c21e8[i].size;
            break;
        }
    }
    if (addr == 0) addr = D_0c2c20c4;
    D_0c2c21e8[no].base = addr;
    for (i = no + 1; i < 8; i++) {
        if (D_0c2c21e8[i].id != -1) {
            sum += D_0c2c21e8[i].size;
            D_0c2c21e8[i].base += size;
        }
    }
    *rest = sum;
    return addr;
}

int FUN_0c07ba56(int no)
{
    if (no < 0 || no >= 8) return -1;
    if (D_0c2c21e8[no].id == -1) return -2;
    if (D_0c2c2104->state) return -3;
    return 0;
}

int FUN_0c07bab0(int no, int size, int *rest)
{
    int sum, i, addr;

    D_0c2c20d0 -= size;
    D_0c2c21e8[no].id = -1;
    FUN_0c07b6c0(-1, no * 4 + 0xa0800060);
    addr = sum = 0;
    for (i = no + 1; i < 8; i++) {
        if (D_0c2c21e8[i].id != -1) {
            if (addr == 0) addr = D_0c2c21e8[i].base;
            sum += D_0c2c21e8[i].size;
            D_0c2c21e8[i].base -= size;
        }
    }
    *rest = sum;
    return addr;
}

int FUN_0c07bb42(int *prog, int mode)
{
    int i, v;
    unsigned int size, adr;

    D_0c2c20e0 = FUN_0c07b6e6((int)prog + 196);
    if (D_0c2c20e0 < 1780) return -1;
    if (mode == 0) {
        D_0c2c20cc = 0x200000;
    } else if (mode == 0x200) {
        D_0c2c20cc = 0x800000;
    } else {
        return -2;
    }
    v = FUN_0c07b6e6(0xa0702c00);
    v = v & 0xfffe | 1;
    FUN_0c07b6c0(v, 0xa0702c00);
    FUN_0c07b6c0(mode, 0xa0702800);
    v = FUN_0c07b6e6(0xa0702c00);
    v = v & 0xfffe | 1;
    FUN_0c07b6c0(v, 0xa0702c00);
    size = FUN_0c07b6e6((int)prog + 84);
    syG2Write(prog, 0xa0800000, 4, size / 4, 1, 1);
    FUN_0c07b6c0(mode, 0xa0800050);
    adr = 0xa0800060;
    for (i = 8; i; i--) {
        FUN_0c07b6c0(-1, adr);
        adr += 4;
    }
    v = FUN_0c07b6e6(0xa0702c00);
    v = v & 0xfffe;
    FUN_0c07b6c0(v, 0xa0702c00);
    for (i = 0; i < 8; i++) {
        D_0c2c21e8[i].id = -1;
        D_0c2c21e8[i].base = 0;
        D_0c2c21e8[i].size = 0;
    }
    for (i = 0; i < 8; i++) {
        D_0c2c2108[i].open = -1;
        D_0c2c2108[i].playing = 0;
        D_0c2c2108[i].buf[0] = D_0c2c2108[i].buf[1] = -1;
    }
    D_0c2c20c4 = 0xa0800000 + prog[33];
    D_0c2c20c8 = *(int *)((char *)prog + 128) + 0xa0800010;
    D_0c2c20c0 = *(int *)((int)prog + 200) + 0xa0800000;
    D_0c2c20bc = 0xa0800400;
    D_0c2c20d0 = 0;
    D_0c2c20b8 = 0;
    D_0c2c2104 = &D_0c2c20e4;
    D_0c2c2104->state = 0;
    for (i = 0; i < 0x400000; i++) {
        if (FUN_0c07b6e6(0xa080005c) != 0) goto ok;
    }
    return -256;
ok:
    v = FUN_0c07b6e6(0xa070289c);
    v &= 0x7f7;
    FUN_0c07b6c0(v, 0xa070289c);
    if (FUN_0c07d598()) return -128;
    return 0;
}

int FUN_0c07bd10(void)
{
    FUN_0c07c5b8(0, 0x100a0, 0);
    FUN_0c07c5b8(0, 0x400a0, 0);
    if (FUN_0c07d5da()) return -128;
    return 0;
}

int FUN_0c07bd84(PACK *pack, int no)
{
    int addr, size, id, err, rest;

    if ((err = FUN_0c07b864(pack, no, 0)) != 0) return err;
    size = pack->size;
    id = pack->id;
    addr = FUN_0c07b97e(no, id, size, &rest);
    if ((err = FUN_0c07b706()) != 0) return err;
    if ((err = FUN_0c07b734()) != 0) return err;
    if (rest) {
        if ((err = FUN_0c07b7e0(addr, addr + size, rest)) != 0) return err;
        if ((err = FUN_0c07b760()) != 0) return err;
    }
    syG2Write(pack, addr, 4, (unsigned int)size / 4, 1, 1);
    if ((err = FUN_0c07b786()) != 0) return err;
    return 0;
}

int FUN_0c07be0e(PACK *pack, int no, int room)
{
    int size, addr, err, rest;

    if (room == 0) return -6;
    if ((err = FUN_0c07b864(pack, no, room)) != 0) return err;
    size = pack->size;
    addr = FUN_0c07b97e(no, pack->id, room, &rest);
    if ((err = FUN_0c07b706()) != 0) return err;
    if ((err = FUN_0c07b734()) != 0) return err;
    if (rest) {
        if ((err = FUN_0c07b7e0(addr, addr + room, rest)) != 0) return err;
        if ((err = FUN_0c07b760()) != 0) return err;
    }
    syG2Write(pack, addr, 4, (unsigned int)size / 4, 1, 1);
    FUN_0c07b6c0(room, addr + 8);
    if ((err = FUN_0c07b786()) != 0) return err;
    return 0;
}

int FUN_0c07beb4(PACK *pack, int no)
{
    int i, size, id, err;

    if ((err = FUN_0c07b91c(pack, no)) != 0) return err;
    for (i = 0; i < 0x400000; i++) {
        if (FUN_0c07c5b8(no, 0x1100a0, 0) == 0) goto ok;
    }
    return -256;
ok:
    size = pack->size;
    id = pack->id;
    if (D_0c2c21e8[no].id == id) id |= 0x80000000;
    D_0c2c21e8[no].id = id;
    FUN_0c07b6c0(id, no * 4 + 0xa0800060);
    if ((err = FUN_0c07b706()) != 0) return err;
    if ((err = FUN_0c07b734()) != 0) return err;
    syG2Write(pack, D_0c2c21e8[no].base, 4, (unsigned int)size / 4, 1, 1);
    FUN_0c07b6c0(D_0c2c21e8[no].size, D_0c2c21e8[no].base + 8);
    if ((err = FUN_0c07b786()) != 0) return err;
    return 0;
}

int FUN_0c07bf7a(PACK *pack, int no, int words)
{
    int size, id, err, rest;

    if ((err = FUN_0c07b864(pack, no, 0)) != 0) return err;
    size = pack->size;
    id = pack->id;
    D_0c2c2104->dst = (char *)(D_0c2c2104->dst0 = FUN_0c07b97e(no, id, size, &rest));
    D_0c2c2104->src = (char *)pack;
    D_0c2c2104->state = 1;
    D_0c2c2104->words = words;
    D_0c2c2104->size = D_0c2c2104->left = size;
    D_0c2c2104->rest = rest;
    return 0;
}

int FUN_0c07c006(PACK *pack, int no, int words, int room)
{
    int id, err, rest;

    if (room == 0) return -6;
    if ((err = FUN_0c07b864(pack, no, room)) != 0) return err;
    id = pack->id;
    D_0c2c2104->dst = (char *)(D_0c2c2104->dst0 = FUN_0c07b97e(no, id, room, &rest));
    D_0c2c2104->src = (char *)pack;
    D_0c2c2104->state = 0x8001;
    D_0c2c2104->words = words;
    D_0c2c2104->size = room;
    D_0c2c2104->left = pack->size;
    D_0c2c2104->rest = rest;
    return 0;
}

int FUN_0c07c080(PACK *pack, int no, int words)
{
    int i, id, err;

    if ((err = FUN_0c07b91c(pack, no)) != 0) return err;
    for (i = 0; i < 0x400000; i++) {
        if (FUN_0c07c5b8(no, 0x1100a0, 0) == 0) goto ok;
    }
    return -256;
ok:
    id = pack->id;
    if (D_0c2c21e8[no].id == id) id |= 0x80000000;
    D_0c2c21e8[no].id = id;
    FUN_0c07b6c0(id, no * 4 + 0xa0800060);
    D_0c2c2104->dst = (char *)(D_0c2c2104->dst0 = D_0c2c21e8[no].base);
    D_0c2c2104->src = (char *)pack;
    D_0c2c2104->state = 0x8001;
    D_0c2c2104->words = words;
    D_0c2c2104->size = D_0c2c21e8[no].size;
    D_0c2c2104->left = pack->size;
    D_0c2c2104->rest = 0;
    return 0;
}

int FUN_0c07c142(PACK *pack, int no, int words)
{
    int err;

    if ((err = FUN_0c07bf7a(pack, no, words)) != 0) return err;
    D_0c2c2104->state = 0x1001;
    return 0;
}

int FUN_0c07c164(PACK *pack, int no, int words, int room)
{
    int err;

    if ((err = FUN_0c07c006(pack, no, words, room)) != 0) return err;
    D_0c2c2104->state = 0x9001;
    return 0;
}

int FUN_0c07c184(PACK *pack, int no, int words)
{
    int err;

    if ((err = FUN_0c07c080(pack, no, words)) != 0) return err;
    D_0c2c2104->state = 0x9001;
    return 0;
}

int FUN_0c07c1a6(int src)
{
    int n;
    BGLOAD *p;

    p = D_0c2c2104;
    if ((p->state & 0x10ff) != 0x1004) return -1;
    if (p->left < p->words * 4) n = (unsigned int)p->left / 4;
    else n = p->words;
    syG2Write(src, p->dst, 4, n, 1, 1);
    if ((D_0c2c2104->left -= n * 4) == 0) {
        if (D_0c2c2104->state & 0x8000) FUN_0c07b6c0(D_0c2c2104->size, D_0c2c2104->dst0 + 8);
        FUN_0c07b6c0(1, 0xa08000b0);
        D_0c2c2104->state++;
        return 0;
    }
    D_0c2c2104->dst += n * 4;
    return 1;
}

int FUN_0c07c950(void)
{
    BGLOAD *p;

    p = D_0c2c2104;
    if ((p->state & 0x10ff) != 0x1004) return 0;
    return (int)p->dst;
}

int FUN_0c07c96a(void)
{
    BGLOAD *p;

    p = D_0c2c2104;
    if ((p->state & 0x10ff) != 0x1004) return -1;
    return p->left;
}

int FUN_0c07c984(void)
{
    BGLOAD *p;

    p = D_0c2c2104;
    if ((p->state & 0x10ff) != 0x1004) return -1;
    if (p->state & 0x8000) FUN_0c07b6c0(p->size, p->dst0 + 8);
    FUN_0c07b6c0(1, 0xa08000b0);
    D_0c2c2104->state++;
    return 0;
}

int FUN_0c07c9c8(int words)
{
    if (words == 0) return -1;
    D_0c2c2104->words = words;
    return 0;
}

int US_0c07c9f0(void)
{
    int mode;
    unsigned int n;

    switch ((unsigned char)D_0c2c2104->state) {
    case 0:
        return -1;
    case 1:
        if (FUN_0c07b706()) return 1;
        goto next;
    case 2:
        if (FUN_0c07b6e6(0xa08000b4) == 0) return 1;
        if (D_0c2c2104->rest) FUN_0c07b7e0((int)D_0c2c2104->dst, (int)D_0c2c2104->dst + D_0c2c2104->size, D_0c2c2104->rest);
        goto next;
    case 3:
        if (FUN_0c07b84a()) return 1;
        else D_0c2c2104->state++;
    case 4:
        mode = D_0c2c2104->state & 0x7f00;
        if (mode == 0) {
            if (D_0c2c2104->left < D_0c2c2104->words * 4) n = (unsigned int)D_0c2c2104->left / 4;
            else n = D_0c2c2104->words;
            syG2Write(D_0c2c2104->src, D_0c2c2104->dst, 4, n, 1, 1);
            if ((D_0c2c2104->left -= n * 4) == 0) {
                if (D_0c2c2104->state & 0x8000) FUN_0c07b6c0(D_0c2c2104->size, D_0c2c2104->dst0 + 8);
                FUN_0c07b6c0(1, 0xa08000b0);
                next: D_0c2c2104->state++;
                return 1;
            }
            D_0c2c2104->dst += n * 4;
            D_0c2c2104->src += n * 4;
        } else if (mode == 0x100) {
            FUN_0c07b6c0(1, 0xa08000b0);
            D_0c2c2104->state++;
        } else return 0;
        return 1;
    case 5:
        if (FUN_0c07b6e6(0xa08000b4)) return 1;
        FUN_0c07b6c0(0, 0xa08000b0);
        D_0c2c2104->state = 0;
        return 0;
    default:
        return -1;
    }
}

int FUN_0c07c44e(void)
{
    int mode;
    BGLOAD *p;

    p = D_0c2c2104;
    if (p->state == 0) return -1;
    if ((unsigned char)p->state == 4) {
        mode = p->state & 0x7f00;
        if (mode == 0x100) return -1;
        else {
            syG2Write(D_0c1132b4, p->dst0, 4, 25, 1, 1);
            FUN_0c07b6c0(D_0c2c2104->size, D_0c2c2104->dst0 + 8);
            FUN_0c07b6c0(1, 0xa08000b0);
            D_0c2c2104->state++;
            return 0;
        }
    }
    return 1;
}

int FUN_0c07c4d0(int no)
{
    int size, addr, err, rest;

    if ((err = FUN_0c07ba56(no)) != 0) return err;
    size = D_0c2c21e8[no].size;
    addr = FUN_0c07bab0(no, size, &rest);
    if ((err = FUN_0c07b706()) != 0) return err;
    if ((err = FUN_0c07b734()) != 0) return err;
    if (addr) {
        if ((err = FUN_0c07b7e0(addr, addr - size, rest)) != 0) return err;
        if ((err = FUN_0c07b760()) != 0) return err;
    }
    if ((err = FUN_0c07b786()) != 0) return err;
    return 0;
}

int FUN_0c07c546(int no)
{
    int size, err, rest;

    if ((err = FUN_0c07ba56(no)) != 0) return err;
    size = D_0c2c21e8[no].size;
    D_0c2c2104->dst = (char *)FUN_0c07bab0(no, size, &rest);
    D_0c2c2104->state = 0x101;
    D_0c2c2104->size = -size;
    D_0c2c2104->rest = rest;
    return 0;
}

char *FUN_0c07c5a2(void)
{
    return D_0c1132b4;
}

int FUN_0c07c5b8(unsigned short ch, int cmd, int val)
{
    int d;

    d = (ch & 15) << 24;
    d += cmd;
    if (cmd & 0xff00) {
        switch (cmd) {
        case 0x1a0: case 0x4a0: case 0x9a0: case 0xaa0: case 0x10a0: case 0x19a0: case 0x1ca0:
            d += (val & 127) << 16;
            break;
        case 0x2a0: case 0x3a0:
            break;
        case 0x5a0: case 0x6a0: case 0x7a0: case 0x11a0:
            d += ((val + 64) & 127) << 16;
            break;
        case 0x1ba0:
            d += (val & 15) << 16;
            break;
        case 0x28a0: case 0x29a0: case 0x30a0:
            d += ((val - 1) & 15) << 16;
            break;
        default:
            return -2;
        }
    }
    return FUN_0c07c8be(d);
}

int FUN_0c07c688(int ch, int num, int cmd, int val)
{
    int d;

    d = (ch & 15) << 24;
    d += (num - 1) & 15;
    d += cmd;
    switch (cmd) {
    case 0x1b0: case 0x2b0: case 0x7b0: case 0x27b0: case 0x40b0: case 0x41b0:
        d += (val & 127) << 16;
        break;
    case 0xab0: case 0x2ab0:
        d += ((val + 64) & 127) << 16;
        break;
    case 0xcb0: case 0xdb0: case 0x2cb0: case 0x2db0:
        d += (val & 15) << 16;
        break;
    case 0x78b0: case 0x7bb0:
        break;
    default:
        return -2;
    }
    return FUN_0c07c8be(d);
}
int FUN_0c07c738(int ch, int cmd, int val)
{
    int d, c, ret;

    d = c = (ch & 15) << 8;
    d += cmd;
    switch (cmd) {
    case 0xa5:
        d = c + ((val & 0x7f00) << 8) + 0x70a5;
        if ((ret = FUN_0c07c8be(d)) != 0) return ret;
        else {
            d = c;
            d = d + ((val & 127) << 16);
            d = d + 0xa5;
            break;
        }
    case 0x10a5:
        d = d + ((val & 127) << 16);
        break;
    case 0xa7: case 0x10a7: case 0x20a5: case 0x30a5: case 0x40a5:
        d += ((val + 64) & 127) << 16;
        break;
    case 0x50a5:
        d = d + ((val & 15) << 16);
        break;
    case 0xa6:
        d = d + ((val & 127) << 16) + ((val & 128) << 5);
        break;
    default:
        return -2;
    }
    return FUN_0c07c8be(d);
}

int FUN_0c07c804(int ch, int cmd, int val)
{
    int d, ret;

    d = ((ch & 15) << 8) + cmd;
    switch (cmd) {
    case 0xa4:
        d = ((val & 0x7f00) << 8) + 0x70a4;
        if ((ret = FUN_0c07c8be(d)) != 0) return ret;
        d = ((val & 127) << 16) + 0xa4;
        break;
    case 0x10a4:
        d += (val & 15) << 16;
        break;
    case 0x20a4:
        d += ((val + 64) & 127) << 16;
        break;
    default:
        return -2;
    }
    return FUN_0c07c8be(d);
}

int FUN_0c07c87e(int cmd, int val)
{
    int d, ret;

    d = cmd;
    switch (cmd) {
    case 0xa3:
        d += (val & 15) << 16;
        if ((ret = FUN_0c07c8be(d)) != 0) return ret;
        d += 0x100;
        return FUN_0c07c8be(d);
    default:
        return -2;
    }
}

int FUN_0c07c8be(int cmd)
{
    register int result;

    result = 0;
    if (D_0c2c20b8) return -3;
    D_0c2c20b8 = -1;
    if (!(cmd & 0x80)) {
        result = -2;
        goto done;
    }
    if (FUN_0c07b6e6(D_0c2c20bc)) {
        result = -1;
        goto done;
    }
    FUN_0c07b6c0(cmd, D_0c2c20bc);
    D_0c2c20bc += 4;
    if (D_0c2c20bc == 0xa0800500) D_0c2c20bc = 0xa0800400;
done:
    D_0c2c20b8 = 0;
    return result;
}

int FUN_0c07c93e(unsigned int port, int cmd)
{
    int adr;

    if (port >= 8) return -128;
    adr = FUN_0c07b6e6(D_0c2c20c0) + 0xa0800000;
    adr += (port * 8 + 5) * 4;
    switch (cmd) {
    case 0x4a0:
        return FUN_0c07b6e6(adr) & 127;
    case 0x10a0:
        return (FUN_0c07b6e6(adr) & 0x7f00) >> 8;
    }
    return -128;
}

int FUN_0c07c9a4(unsigned int port, int num, int cmd)
{
    int n, adr;

    if (port >= 8) return -128;
    n = num - 1;
    if (n < 0 || n >= 16) return -128;
    adr = FUN_0c07b6e6(D_0c2c20c0 + 4) + 0xa0800000;
    adr += (port * 16 + n) * 4;
    if ((port = FUN_0c07b6e6(adr) & 0xff) == 0xff) return -129;
    adr = FUN_0c07b6e6(D_0c2c20c0 + 8) + 0xa0800000;
    adr += (port & 63) * 64;
    switch (cmd) {
    case 0x1b0:
        return FUN_0c07b6e6(adr + 20) & 127;
    case 0x2b0:
        return (FUN_0c07b6e6(adr + 20) & 0x7f00) >> 8;
    case 0x27b0:
        return (FUN_0c07b6e6(adr + 8) & 0x7f0000) >> 16;
    case 0x2ab0:
        n = (FUN_0c07b6e6(adr + 8) & 0x1f000000) >> 24;
        return D_0c113294[n];
    }
    return -128;
}

int FUN_0c07cacc(void)
{
    int adr, v;

    adr = D_0c2c20c0 + 16;
    if ((v = FUN_0c07b6e6(adr)) != 0) FUN_0c07b6c0(0, adr);
    return v;
}
