/* @unit 0C07BDC0-0C07E0C8 +r32 +res00 -extra=a=400 -macsave=1 */
extern int _builtin_get_imask(void);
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

/* ---- streams ---- */
typedef struct {                    /* the 64 bytes in front of a stream file */
    int size;
    short s4; unsigned char b6, size16;
    signed char type, chs; short sa;
    int len;
    char x10[14];
    signed char b1e, b1f;
    short s20;
    unsigned short pitch;
    char x24[6];
    unsigned short freq;
    char x2c[20];
} HDINFO;
typedef struct { int state; int src; int dst; int size; } G2DMA;    /* state: 1 open, 0x100 running, 0x200 waiting */
extern int D_0c2c20d4;     /* bytes in one stream buffer */
extern int D_0c2c20d8;              /* copy mode */
extern int D_0c2c20dc;
extern int D_0c145778;
extern char D_0c113254[];
extern G2DMA D_0c2c2248[16];
extern G2DMA *D_0c2c2348[16];       /* copies that wait, a ring */
extern G2DMA **D_0c2c2388;          /* next free place in the ring */
extern G2DMA **D_0c2c238c;          /* the copy that runs now */
extern int D_0c2c2390;
int FUN_0c07d616(int mode);
int FUN_0c07d68e(G2DMA *p);
int FUN_0c07d800(G2DMA *p);
int FUN_0c07d864(G2DMA *p);
int FUN_0c07d904(G2DMA *p);
int FUN_0c07d974(void);

int US_0c07d21c(int id)
{
    int adr, i, v, ret;

    adr = FUN_0c07b6e6(D_0c2c20c0 + 12) + 0xa0800000;
    for (i = 0; i < 16; i++) {
        v = FUN_0c07b6e6(adr) & 0xff;
        if (v & 0x80) {
            if (((unsigned int)FUN_0c07b6e6(adr) & 0xff0000) >> 16 == id) {
 ret = 0x100;
 if (v & 1) ret = 0x101;
 return ret;
}
        }
        adr += 48;
    }
    return 0;
}

int US_0c07d292(void)
{
    return FUN_0c07b6e6(0xa08000ec);
}

int US_0c07d29a(void)
{
    return FUN_0c07b6e6(0xa08000e8);
}

int FUN_0c07cba2(void)
{
    return FUN_0c07b6e6(0xa0800088) - D_0c2c20d0;
}

int FUN_0c07cbb6(void)
{
    return D_0c145778;
}

int FUN_0c07cbbc(short mono, short stereo, short mode)
{
    short n;
    unsigned int c;
    short i;
    short j;
    int total;
    int top;
    unsigned int k;
    unsigned int end;
    int size;

    if (mode) return -2;
    if ((n = stereo * 2 + mono) > 8) return -1;
    for (j = 0; j < 8; j++) {
        if (D_0c2c2108[j].open == 1) return -3;
    }
    FUN_0c07b6c0(mono, 0xa08000a0);
    FUN_0c07b6c0(stereo, 0xa08000a4);
    total = FUN_0c07b6e6(0xa080008c);
    if (n != 0) {
        if ((D_0c2c20d4 = (total - n * sizeof(HDINFO)) / n & 0x7fffffe0) > 0x4000) D_0c2c20d4 = 0x4000;
        size = D_0c2c20d4 + 64;
        if ((end = FUN_0c07b6e6(D_0c2c20c8)) % 32) end = (end & ~31) + 32;
        top = D_0c2c20cc - size - end;
        c = 0xa0800100;
    } else {
        D_0c2c20d4 = size = 0;
    }
    FUN_0c07b6c0(size, 0xa08000a8);
    for (i = 0; i < mono; i++) {
        D_0c2c2108[i].open = (D_0c2c2108[i].playing = 0);
        D_0c2c2108[i].mode = c;
        D_0c2c2108[i].buf[0] = top + 0xa0800000;
        FUN_0c07b6c0(top, c + 12);
        top -= size;
        *(unsigned int *)&D_0c2c2108[i].buf[1] = k = 0;
        FUN_0c07b6c0(k, c + 16);
        D_0c2c2108[i].pos = c + 20;
        D_0c2c2108[i].key = c + 4;
        c += 96;
    }
    for (; i < mono + stereo; i++) {
        D_0c2c2108[i].open = (D_0c2c2108[i].playing = 0);
        D_0c2c2108[i].mode = c;
        D_0c2c2108[i].buf[1] = top + 0xa0800000;
        FUN_0c07b6c0(top, c + 16);
        top -= size;
        D_0c2c2108[i].buf[0] = top + 0xa0800000;
        FUN_0c07b6c0(top, c + 12);
        top -= size;
        D_0c2c2108[i].pos = c + 20;
        D_0c2c2108[i].key = c + 4;
        c += 96;
    }
    for (; i < 8; i++) {
        D_0c2c2108[i].open = -1;
        D_0c2c2108[i].playing = 0;
        D_0c2c2108[i].buf[0] = D_0c2c2108[i].buf[1] = -1;
    }
    FUN_0c07c8be(0xa1);
    return 0;
}

HDINFO *FUN_0c07cdf4(HDINFO *hd, int *size)
{
    *size = hd->size16 * 16;
    return hd;
}

void FUN_0c07ce10(short ch, HDINFO *hd)
{
    short type;
    int *src, *dst;

    if (D_0c2c2108[ch].open != 1) return;
    if (D_0c2c2108[ch].playing) return;
    src = (int *)hd;
    dst = (int *)(ch * 96 + 0xa0800100) + 8;
    syG2Write(src, dst, 4, 16, 1, 1);
    D_0c2c2108[ch].freq = hd->freq;
    type = (unsigned char)hd->type;
    switch (type) {
    case 0:
        D_0c2c2108[ch].bits = 16;
        break;
    case 1:
        D_0c2c2108[ch].bits = 8;
        break;
    case 2:
    case 3:
        D_0c2c2108[ch].bits = 4;
        break;
    }
}

int FUN_0c07ceac(short ch, short side, int *size)
{
    if (D_0c2c2108[ch].open != 1) return 0;
    *size = D_0c2c20d4;
    return D_0c2c2108[ch].buf[side];
}

int FUN_0c07ced8(short ch)
{
    if (D_0c2c2108[ch].open != 1) return 0;
    return D_0c2c2108[ch].freq;
}

int FUN_0c07cef8(short ch)
{
    if (D_0c2c2108[ch].open != 1) return 0;
    return D_0c2c2108[ch].bits;
}

int FUN_0c07cf18(short ch)
{
    int pos;

    if (D_0c2c2108[ch].open != 1) return 0;
    if (!D_0c2c2108[ch].playing) return 0;
    pos = FUN_0c07b6e6(D_0c2c2108[ch].pos);
    return pos;
}

short FUN_0c07cf48(short type)
{
    short i, found;

    found = 0;
    if (type == 1) {
        for (i = 0; i < 8; i++) {
            if (D_0c2c2108[i].open == 0 && D_0c2c2108[i].buf[1] == 0) {
                found = 1;
                break;
            }
        }
        if (!found) return -1;
    } else if (type == 2) {
        for (i = 0; i < 8; i++) {
            if (D_0c2c2108[i].open == 0 && D_0c2c2108[i].buf[1] != 0) {
                found = 1;
                break;
            }
        }
        if (!found) return -1;
    } else {
        return -1;
    }
    D_0c2c2108[i].open = 1;
    return i;
}

void FUN_0c07cfd0(short ch)
{
    if (D_0c2c2108[ch].open != 1) return;
    if (D_0c2c2108[ch].playing) return;
    D_0c2c2108[ch].open = 0;
}

void FUN_0c07d00c(short ch)
{
    int cmd;

    if (D_0c2c2108[ch].open != 1) return;
    if (D_0c2c2108[ch].playing) return;
    cmd = (ch << 12) + 0x1a1;
    FUN_0c07c8be(cmd);
    D_0c2c2108[ch].playing = 1;
}

void FUN_0c07d050(short ch)
{
    int mode;
    int p;
    register int b;
    register int vb;
    register int va;
    unsigned int j;
    unsigned int i;
    int cmd;
    register int a;

    if (D_0c2c2108[ch].open != 1) return;
    if (!D_0c2c2108[ch].playing) return;
    mode = ch * 96 + 0xa0800128;
    cmd = (ch << 12) + 0x2a1;
    p = D_0c2c2108[ch].key;
    for (i = 0; i < 0x40000; i++) {
        if (FUN_0c07b6e6(p)) goto ok;
    }
    goto end;
ok:
    a = FUN_0c07b6e6(p);
    a |= 0xa0000000;
    va = FUN_0c07b6e6(a);
    va = va & 0x7ff;
    FUN_0c07b6c0(va, a);
    if ((FUN_0c07b6e6(mode) & 0x300) == 0x100) {
        p = D_0c2c2108[ch].key + 4;
        for (j = 0; j < 0x40000; j++) {
            if (FUN_0c07b6e6(p)) goto ok2;
        }
        goto end;
ok2:
        b = FUN_0c07b6e6(p);
        b |= 0xa0000000;
        vb = FUN_0c07b6e6(b);
        vb &= 0x7ff;
        FUN_0c07b6c0(vb, b);
    }
    va |= 0x8000;
    FUN_0c07b6c0(va, a);
end:
    FUN_0c07c8be(cmd);
    D_0c2c2108[ch].playing = 0;
}

int FUN_0c07d17e(short ch)
{
    volatile int v;

if (D_0c2c2108[ch].open == 1) {
if (D_0c2c2108[ch].playing) return 1;
else {
v = FUN_0c07b6e6(D_0c2c2108[ch].mode);
if (v & 64) return 2;
if (v & 128) return 1;
}
}
return 0;
}

void US_0c07d8c6(short ch)              /* does nothing */
{
}

void US_0c07d8ca(short ch)              /* does nothing */
{
}

void FUN_0c07d1ce(char *hd)
{
    char *d, *s;
    int i;

    s = D_0c113254;
    d = hd;
    for (i = 0; i < 64; i++) *d++ = *s++;
}

void FUN_0c07d1e4(HDINFO *hd, short oct, short fns)
{
    *(short *)((char *)hd + 34) = (oct << 11) | fns;
}

void FUN_0c07d1f4(char *hd, short chs)
{
    hd += 9;
    switch (chs) {
    case 1:
        *hd = *hd & 0x80;
        break;
    case 2:
        *hd = *hd & 0x80 | 1;
        break;
    case 4:
        *hd = *hd & 0x80 | 2;
        break;
    }
    return;
}

void FUN_0c07d222(char *hd, short ch, char vol)
{
    *(ch * 4 + hd + 49) = vol;
}

void FUN_0c07d22e(char *hd, short ch, char pan)
{
    *(ch * 4 + hd + 50) = pan;
}

void FUN_0c07d254(char *file, short bits)
{
    char *hd;

    hd = file;
    switch (bits) {
    case 4:
        hd[8] = 3;
        break;
    case 8:
        hd[8] = 1;
        break;
    case 16:
        hd[8] = 0;
        break;
    }
    return;
}

void FUN_0c07d27e(char *hd, short ch, short level)
{
    char *p;
    int i, v;

    p = hd + 51;
    v = (level << 4) | ch;
    for (i = 0; i < 4; i++) {
        *p = v;
        p += 4;
    }
}

void FUN_0c07d298(char *hd, char gain)
{
    char *p;
    int i;

    p = hd + 48;
    for (i = 0; i < 4; i++) {
        *p = gain;
        p += 4;
    }
}

int FUN_0c07d2aa(char *hd, int what, short ch)
{
    char *q;
    register int chs;
    int len;
    register int bits;
    int k;

    len = ((int *)hd)[3];
    switch (hd[9] & 3) {
    case 0:
        chs = 1;
        break;
    case 1:
        chs = 2;
        break;
    case 2:
        chs = 4;
        break;
    }
    switch (hd[8]) {
    case 0:
        bits = 16;
        break;
    case 1:
        bits = 8;
        break;
    case 2:
    case 3:
        bits = 4;
        break;
    }
    k = ch * 4;
    q = hd + 51;
    k += (int)hd;
    switch (what) {
    case 0:
        return *(unsigned short *)(hd + 42);
    case 1:
        return bits;
    case 2:
        return len * 8 / bits / chs;
    case 3:
        return len;
    case 4:
        return chs;
    case 5:
        return *(unsigned char *)(ch * 4 + hd + 49);
    case 6:
        return *(unsigned char *)&hd[ch * 4 + 50];
    case 7:
        return ((unsigned char *)hd)[51] & 15;
    case 8:
        return (((unsigned char *)hd)[51] & 0xf0) >> 4;
    case 9:
        if (((unsigned char *)hd)[31]) return 0;
        len = ((unsigned short *)hd)[11] >> 6;
        if (len == 0) return 1;
        return len;
    case 10:
        return *(unsigned char *)(hd + 30);
    default:
        return -1;
    }
}

void FUN_0c07d3be(short ch, short side, short vol)
{
    int cmd;

    if (D_0c2c2108[ch].open != 1) return;
    cmd = ((ch << 12) | (vol << 16) | 0xa2) + (side << 11);
    FUN_0c07c8be(cmd);
}

void US_0c07dafc(short ch, short bias)
{
    int cmd;

    if (D_0c2c2108[ch].open != 1) return;
    cmd = ((bias + 64) << 16) | (ch << 12) | 0xca1;
    FUN_0c07c8be(cmd);
}

void FUN_0c07d42a(short ch, short side, short pan)
{
    int cmd;

    if (D_0c2c2108[ch].open != 1) return;
    cmd = ((ch << 12) | (pan << 16) | 0x1a2) + (side << 11);
    FUN_0c07c8be(cmd);
}

void FUN_0c07d460(short ch, short n)
{
    int cmd;

    if (D_0c2c2108[ch].open != 1) return;
    cmd = ((n + 64) << 16) | (ch << 12) | 0x8a1;
    FUN_0c07c8be(cmd);
}

void FUN_0c07d48e(short ch, short n)
{
    int cmd;

    if (D_0c2c2108[ch].open != 1) return;
    cmd = ((n + 64) << 16) | (ch << 12) | 0x9a1;
    FUN_0c07c8be(cmd);
}

void FUN_0c07d4bc(short ch, short fx, short level)
{
    int cmd, cmd2;

    if (D_0c2c2108[ch].open != 1) return;
    cmd = (ch << 12) | (level << 16) | 0x2a2;
    FUN_0c07c8be(cmd);
    cmd2 = (ch << 12) | (fx << 16) | 0x3a2;
    FUN_0c07c8be(cmd2);
    if (D_0c2c2108[ch].buf[1]) {
        cmd += 0x800;
        FUN_0c07c8be(cmd);
        cmd2 += 0x800;
        FUN_0c07c8be(cmd2);
    }
}

void FUN_0c07d54c(short ch, short a, short b)
{
    int cmd;

    if (D_0c2c2108[ch].open != 1) return;
    cmd = (ch << 12) | (a << 16) | 0xaa1;
    FUN_0c07c8be(cmd);
    cmd = (ch << 12) | (b << 16) | 0xba1;
    FUN_0c07c8be(cmd);
}

/* ---- copies to sound memory ---- */
int FUN_0c07d598(void)
{
    int i;
    G2DMA *p;
    int *q;

    D_0c2c20dc = i = 0;
    p = D_0c2c2248;
    q = (int *)D_0c2c2348;
    for (i = 0; i < 16; i++) {
        p->state = 0;
        p++;
        *q = 0;
        q++;
    }
    FUN_0c07d616(1);
    D_0c2c2388 = D_0c2c238c = D_0c2c2348;
    if (syG2DmaOpen(&D_0c2c2390, 0)) return -1;
    return 0;
}

int FUN_0c07d5da(void)
{
    int i;
    G2DMA *p;

    p = D_0c2c2248;
    for (i = 0; i < 16; i++) {
        if (p->state & 1) {
            while (FUN_0c07d68e(p)) ;
        }
    }
    if (syG2DmaClose(D_0c2c2390)) return -1;
    return 0;
}

int FUN_0c07d616(int mode)
{
    switch (mode) {
    case 0:
    case 1:
        D_0c2c20d8 = mode;
        return 0;
    }
    return -1;
}

int FUN_0c07d634(void)
{
    return D_0c2c20d8;
}

G2DMA *FUN_0c07d668(void)
{
    int i;
    G2DMA *p;

    p = D_0c2c2248;
    for (i = 0; i < 16; i++) {
        if (p->state == 0) {
            p->state |= 1;
            return p;
        }
        p++;
    }
    return 0;
}

int FUN_0c07d68e(G2DMA *p)
{
    G2DMA **q, **r;

    if (!(p->state & 1)) return -1;
    if (FUN_0c07d864(p) != 0x100) {
        if (p->state & 0x100) {
            FUN_0c07d800(p);
        } else if (p->state & 0x200) {
            q = D_0c2c238c;
            while (*q != p) {
                q++;
                if (q == &D_0c2c2348[16]) q = D_0c2c2348;
            }
            r = q + 1;
            if (r == &D_0c2c2348[16]) r = D_0c2c2348;
            while (r != D_0c2c2388) {
                *q = *r++;
                if (r == &D_0c2c2348[16]) r = D_0c2c2348;
                q++;
                if (q == &D_0c2c2348[16]) q = D_0c2c2348;
            }
            D_0c2c2388 = q;
        } else {
            return -128;
        }
    }
    p->state = 0;
    return 0;
}

int FUN_0c07d728(G2DMA *p, int src, int dst, unsigned int size)
{
    if (!(p->state & 1)) return -1;
    if (src & 31) return -2;
    if (dst & 31) return -3;
    if (size & 31) return -4;
    if (D_0c2c20d8 == 0) {
        syG2Write(src, dst, 4, size / 4, 1, 1);
        p->state &= ~0x300;
    } else if (D_0c2c20d8 == 1) {
        if (FUN_0c07d864(p) != 0x100) return -5;
        p->src = src;
        p->dst = dst;
        p->size = size;
        p->state |= 0x200;
        *D_0c2c2388 = p;
        if (D_0c2c2388 == D_0c2c238c) FUN_0c07d904(p);
        if (++D_0c2c2388 == &D_0c2c2348[16]) D_0c2c2388 = D_0c2c2348;
    } else {
        return -128;
    }
    return 0;
}

int FUN_0c07d800(G2DMA *p)
{
    if (!(p->state & 1)) return -1;
    if (!(p->state & 0x100)) return -2;
    if (FUN_0c07d864(p) != 0x101) return -3;
    data_0c15c5cc(D_0c2c2390);
    FUN_0c07d974();
    return 0;
}

int FUN_0c07d864(G2DMA *p)
{
    int busy, mask, ret;

    if (D_0c2c20d8 == 0) return 0x100;
    else if (D_0c2c20d8 == 1) {
        mask = _builtin_get_imask();
        syG2DmaIsBusy(D_0c2c2390, &busy);
        if (!(p->state & 1)) ret = -1;
        else if (p->state & 0x100) {
            if (busy == 1) ret = 0x101;
            else ret = 0x100;
        } else if (p->state & 0x200) ret = 0x101;
        else ret = 0x100;
        if (busy == 0 && D_0c2c2388 != D_0c2c238c) {
            if (mask == 0) FUN_0c07d974();
            else syG2DmaEndIntrruptHandler(D_0c2c2390);
        }
        return ret;
    }
    return -128;
}

int US_0c07e0aa(void);

int FUN_0c07d904(G2DMA *p)
{
    syG2DmaSetPrm(D_0c2c2390, p->dst, p->src, p->size, 0, 0, 1, US_0c07e0aa, 0);
    p->state |= 0x100;
    syG2DmaTrigger(D_0c2c2390, 0);
    return 0;
}

int FUN_0c07d974(void)
{
    (*D_0c2c238c)->state &= ~0x300;
    if (++D_0c2c238c == &D_0c2c2348[16]) D_0c2c238c = D_0c2c2348;
    if (D_0c2c2388 != D_0c2c238c) return FUN_0c07d904(*D_0c2c238c);
}

int US_0c07e0aa(void)                   /* called when a copy is done */
{
    if (D_0c2c2388 != D_0c2c238c) return FUN_0c07d974();
}
