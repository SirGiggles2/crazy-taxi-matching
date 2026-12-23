/* @unit 0C07DB1C-0C07FDF8 +r32 -optimize=0 -extra=a=400 +abs=_D_0c2b4b88=0C2B4B88,_D_0c2b4b8c=0C2B4B8C */
/* Crazy Taxi 1 US 0C07DB1C-0C07FDF8: the Ninja sound driver on the SH4 side, compiled without the optimiser:
   packs in sound memory, control requests, streams, stream headers, copies to sound memory */
int nlsndSeqRequest(int cmd);

typedef struct {                    /* a stream channel, 24 bytes */
    signed char open;               /* 1 in use, 0 free, -1 not there */
    signed char playing;
    short bits;                     /* bits per sample */
    int buf[2];                     /* sound memory: left (or mono), right */
    int freq;
    int pos;                        /* address of the play position */
    int key;                        /* two addresses of sound registers, filled in by the driver */
} STREAM;
typedef struct {                    /* the 64 bytes in front of a stream file */
    char p0[7];
    unsigned char size;
    char type;                      /* 0: 16 bits, 1: 8 bits, 2 and 3: 4 bits */
    char chs;                       /* 0: 1 channel, 1: 2, 2: 4 */
    char pa[2];
    int len;
    char p10[6];
    unsigned short loop;
    char p18[6];
    unsigned char b1e;
    char b1f;
    char p20[2];
    unsigned short pitch;
    char p24[6];
    unsigned short freq;
    char p2c[4];
    struct { unsigned char gain, vol, pan, fx; } ch[4];
} HDINFO;
typedef struct { int open; int i4, i8, ic; } G2DMA;
extern STREAM D_0c2b4bc4[8];
extern G2DMA D_0c2b4ce4[16];
extern int D_0c2b4bbc;              /* 0: the CPU copies; 1: nothing is copied here */
extern int D_0c2b4b94;              /* address of the end of the loaded sound data */
extern int D_0c2b4b98;
extern int D_0c2b4b9c;
extern int D_0c2b4ba0;              /* bytes in one buffer */
extern char D_0c0d56d0[];
extern char D_0c0d56e9[];

extern int D_0c2b4b88;  /* request lock */
extern volatile int *volatile D_0c2b4b8c;  /* next ring slot */
/* ---- packs: what is loaded into sound memory ---- */
typedef struct { int id; int base; int size; } PACKSLOT;    /* id -1: free */
extern PACKSLOT D_0c2b4c84[8];
extern int D_0c2b4b90;              /* where packs start */
extern int D_0c2b4ba4;              /* what the background load is doing; the low byte is the step */
extern int D_0c2b4ba8;              /* words copied per call */
extern int D_0c2b4bac;              /* bytes still to copy */
extern int D_0c2b4bb0;              /* bytes of the packs behind */
extern int *D_0c2b4bb4;
extern int *D_0c2b4bb8;
extern unsigned int D_0c2b4bc0;     /* version of the driver program */
extern char D_0c0d56e4[];
int nlsndSeqRequest(int cmd);

int nlsndBlockMove(int src, int dst, int size)
{
    register int i;

    *(volatile int *)0xa0800090 = src + 0x5f800000;
    *(volatile int *)0xa0800094 = dst + 0x5f800000;
    *(volatile int *)0xa0800098 = size;
    for (i = 0; i < 0x400000; i++) {
        if (nlsndSeqRequest(0x2000a0) == 0) goto ok;
    }
    return -256;
ok:
    return 0;
}

int nlsndBlockMoveStatus(void)
{
    if (*(volatile int *)0xa0800098) return 1;
    return 0;
}

int nlsndCheckPackLoadError(int *pack, int no)
{
    int end, size, i, unused;
    char *p, *s;

    if (no < 0 || no >= 8) return -1;
    p = (char *)pack;
    s = D_0c0d56e4;
    for (i = 0; i < 4; i++) {
        if (*p++ != *s++) return -2;
    }
    if (D_0c2b4c84[no].id != -1) return -3;
    size = pack[2];
    end = *(volatile int *)0xa0800088;
    if (D_0c2b4b9c + size > end) return -4;
    if (D_0c2b4ba4) return -5;
    return 0;
}

int nlsndPackLoadInit(int no, int id, int size, int *rest)
{
    int sum, i, addr;

    D_0c2b4b9c += size;
    D_0c2b4c84[no].id = id;
    D_0c2b4c84[no].size = size;
    *(volatile int *)(no * 4 + 0xa0800060) = id;
    addr = sum = 0;
    for (i = no - 1; i >= 0; i--) {
        if (D_0c2b4c84[i].id != -1) {
            addr = D_0c2b4c84[i].base + D_0c2b4c84[i].size;
            break;
        }
    }
    if (addr == 0) addr = D_0c2b4b90;
    D_0c2b4c84[no].base = addr;
    for (i = no + 1; i < 8; i++) {
        if (D_0c2b4c84[i].id != -1) {
            sum += D_0c2b4c84[i].size;
            D_0c2b4c84[i].base += size;
        }
    }
    *rest = sum;
    return addr;
}

int nlsndCheckPackFreeError(int no)
{
    if (no < 0 || no >= 8) return -1;
    if (D_0c2b4c84[no].id == -1) return -2;
    return 0;
}

int nlsndPackFreeInit(int no, int size, int *rest)
{
    int sum, i, addr;

    D_0c2b4b9c -= size;
    D_0c2b4c84[no].id = -1;
    *(volatile int *)(no * 4 + 0xa0800060) = -1;
    addr = sum = 0;
    for (i = no + 1; i < 8; i++) {
        if (D_0c2b4c84[i].id != -1) {
            if (addr == 0) addr = D_0c2b4c84[i].base;
            sum += D_0c2b4c84[i].size;
            D_0c2b4c84[i].base -= size;
        }
    }
    *rest = sum;
    return addr;
}

int nlsndInit(int *prog, int mode)
{
    register unsigned int i, v;
    register int *src;
    register volatile int *dst;
    int unused1, unused2;

    D_0c2b4bc0 = prog[49];
    if (D_0c2b4bc0 < 1700) return -1;
    if (mode == 0) {
        D_0c2b4b98 = 0x200000;
    } else if (mode == 0x200) {
        D_0c2b4b98 = 0x800000;
    } else {
        return -2;
    }
    *(volatile int *)0xa0702800 = mode;
    v = *(volatile int *)0xa0702c00;
    v = v & 0xfffe | 1;
    *(volatile int *)0xa0702c00 = v;
    src = prog;
    dst = (int *)0xa0800000;
    v = *(int *)((int)prog + 84);
    for (i = 0; i < v / 4; i++) *dst++ = *src++;
    *(volatile int *)0xa0800050 = mode;
    dst = (int *)0xa0800060;
    for (i = 0; i < 8; i++) {
        do {
            *dst = -1;
        } while (*dst != -1);
        dst++;
    }
    v = *(volatile int *)0xa0702c00;
    v &= 0xfffe;
    *(volatile int *)0xa0702c00 = v;
    for (i = 0; i < 8; i++) {
        D_0c2b4c84[i].id = -1;
        D_0c2b4c84[i].base = 0;
        D_0c2b4c84[i].size = 0;
    }
    for (i = 0; i < 8; i++) {
        D_0c2b4bc4[i].open = -1;
        D_0c2b4bc4[i].playing = 0;
        D_0c2b4bc4[i].buf[0] = D_0c2b4bc4[i].buf[1] = -1;
    }
    D_0c2b4b90 = *(int *)((int)prog + 132) + 0xa0800000;
    D_0c2b4b94 = *(int *)((int)prog + 128) + 0xa0800010;
    D_0c2b4b8c = (int *)0xa0800400;
    D_0c2b4b9c = 0;
    D_0c2b4ba4 = 0;
    D_0c2b4b88 = 0;
    while (*(volatile int *)0xa080005c == 0) ;
    return 0;
}

int nlsndPackLoad(int *pack, int no)
{
    register int i;
    register int *src, *dst;
    int addr;
    unsigned int size;
    int id, err, rest;

    if ((err = nlsndCheckPackLoadError(pack, no)) != 0) return err;
    size = pack[2];
    id = pack[1];
    addr = nlsndPackLoadInit(no, id, size, &rest);
    for (i = 0; i < 0x400000; i++) {
        if (nlsndSeqRequest(0x18a0) == 0) goto sent;
    }
    return -256;
sent:
    for (i = 0; i < 0x400000; i++) {
        if (*(volatile int *)0xa08000b4 != 0) goto stopped;
    }
    return -256;
stopped:
    if (rest) {
        if ((err = nlsndBlockMove(addr, addr + size, rest)) != 0) return err;
        while (nlsndBlockMoveStatus()) ;
    }
    src = (int *)pack;
    dst = (int *)addr;
    for (i = 0; i < size / 4; i++) *dst++ = *src++;
    *(volatile int *)0xa08000b0 = 1;
    for (i = 0; i < 0x400000; i++) {
        if (*(volatile int *)0xa08000b4 == 0) goto done;
    }
    return -256;
done:
    *(volatile int *)0xa08000b0 = 0;
    return 0;
}

int nlsndPackLoadBG(int *pack, int no, int words)
{
    int size, id, err, rest;

    if ((err = nlsndCheckPackLoadError(pack, no)) != 0) return err;
    size = pack[2];
    id = pack[1];
    D_0c2b4bb8 = (int *)nlsndPackLoadInit(no, id, size, &rest);
    D_0c2b4bb4 = (int *)pack;
    D_0c2b4ba4 = 1;
    D_0c2b4ba8 = words;
    D_0c2b4bac = size;
    D_0c2b4bb0 = rest;
    return 0;
}

int nlsndPackLoadLockBG(int *pack, int no, int words)
{
    int size, id, err, rest;

    if ((err = nlsndCheckPackLoadError(pack, no)) != 0) return err;
    size = pack[2];
    id = pack[1];
    D_0c2b4bb8 = (int *)nlsndPackLoadInit(no, id, size, &rest);
    D_0c2b4ba4 = 0x1001;
    D_0c2b4ba8 = words;
    D_0c2b4bac = size;
    D_0c2b4bb0 = rest;
    return 0;
}

int nlsndPackLoad_Write(int *src)
{
    int i;
    int *p;

    if (D_0c2b4ba4 != 0x1004) return -1;
    p = src;
    for (i = 0; i < D_0c2b4ba8; i++) {
        *D_0c2b4bb8++ = *p++;
        if ((D_0c2b4bac -= 4) == 0) {
            *(volatile int *)0xa08000b0 = 1;
            D_0c2b4ba4++;
            return 0;
        }
    }
    return 1;
}

int nlsndPackLoadStatus(void)
{
    int i, mode;

    switch ((unsigned char)D_0c2b4ba4) {
    case 0:
        return -1;
    case 1:
        while (nlsndSeqRequest(0x18a0) == -1) ;
        D_0c2b4ba4++;
        return 1;
    case 2:
        if (*(volatile int *)0xa08000b4 == 0) return 1;
        if (D_0c2b4bb0) nlsndBlockMove((int)D_0c2b4bb8, (int)D_0c2b4bb8 + D_0c2b4bac, D_0c2b4bb0);
        D_0c2b4ba4++;
        return 1;
    case 3:
        if (nlsndBlockMoveStatus()) return 1;
        D_0c2b4ba4++;
    case 4:
        if ((mode = D_0c2b4ba4 & 0xff00) == 0) {
            for (i = 0; i < D_0c2b4ba8; i++) {
                *D_0c2b4bb8++ = *D_0c2b4bb4++;
                if ((D_0c2b4bac -= 4) == 0) {
                    *(volatile int *)0xa08000b0 = 1;
                    D_0c2b4ba4++;
                    return 1;
                }
            }
        } else if (mode == 0x100) {
            *(volatile int *)0xa08000b0 = 1;
            D_0c2b4ba4++;
        } else {
            return 0;
        }
        return 1;
    case 5:
        if (*(volatile int *)0xa08000b4) return 1;
        *(volatile int *)0xa08000b0 = 0;
        D_0c2b4ba4 = 0;
        return 0;
    }
}

int nlsndPackFree(int no)
{
    int addr, i, rest, size, err;

    if ((err = nlsndCheckPackFreeError(no)) != 0) return err;
    size = D_0c2b4c84[no].size;
    addr = nlsndPackFreeInit(no, size, &rest);
    for (i = 0; i < 0x400000; i++) {
        if (nlsndSeqRequest(0x18a0) == 0) goto sent;
    }
    return -256;
sent:
    for (i = 0; i < 0x400000; i++) {
        if (*(volatile int *)0xa08000b4 != 0) goto stopped;
    }
    return -256;
stopped:
    if (addr) {
        if ((err = nlsndBlockMove(addr, addr - size, rest)) != 0) return err;
        while (nlsndBlockMoveStatus()) ;
    }
    *(volatile int *)0xa08000b0 = 1;
    for (i = 0; i < 0x400000; i++) {
        if (*(volatile int *)0xa08000b4 == 0) goto done;
    }
    return -256;
done:
    *(volatile int *)0xa08000b0 = 0;
    return 0;
}

int nlsndPackFreeBG(int no)
{
    int size, err, rest;

    if ((err = nlsndCheckPackFreeError(no)) != 0) return err;
    size = D_0c2b4c84[no].size;
    D_0c2b4bb8 = (int *)nlsndPackFreeInit(no, size, &rest);
    D_0c2b4ba4 = 0x101;
    D_0c2b4bac = -size;
    D_0c2b4bb0 = rest;
    return 0;
}
int nlsndSystemControl(unsigned short ch, int cmd, int val)
{
    register int d;

    d = (ch & 15) << 24;
    d += cmd;
    if (cmd & 0xff00) {
        switch (cmd) {
        case 0x1a0: case 0x4a0: case 0x9a0: case 0xaa0: case 0x10a0:
            d += (val & 127) << 16;
            break;
        case 0x5a0: case 0x6a0: case 0x7a0: case 0x11a0:
            d += ((val + 64) & 127) << 16;
            break;
        case 0x1ba0:
            d += (val & 15) << 16;
            break;
        case 0x30a0:
            d += ((val - 1) & 15) << 16;
            break;
        }
    }
    return nlsndSeqRequest(d);
}

int nlsndControlChange(int ch, int num, int cmd, int val)
{
    register int d;

    d = (num - 1) & 15;
    d += (ch & 15) << 24;
    d += cmd;
    switch (cmd) {
    case 0x1b0: case 0x2b0: case 0x7b0: case 0x27b0:
        d += (val & 127) << 16;
        break;
    case 0xab0: case 0x2ab0:
        d += ((val + 64) & 127) << 16;
        break;
    default:
        return -2;
    }
    return nlsndSeqRequest(d);
}

int nlsndIcsControl(int ch, int cmd, int val)
{
    register int d, ret;

    d = cmd + ((ch & 15) << 8);
    switch (cmd) {
    case 0xa5:
        d = ((ch & 15) << 8) + ((val & 0x7f00) << 8) + 0x70a5;
        if ((ret = nlsndSeqRequest(d)) != 0) return ret;
        d = ((ch & 15) << 8) + ((val & 127) << 16) + 0xa5;
        break;
    case 0x10a5:
        d += (val & 127) << 16;
        break;
    case 0xa7: case 0x10a7: case 0x20a5: case 0x30a5: case 0x40a5:
        d += ((val + 64) & 127) << 16;
        break;
    case 0x50a5:
        d += (val & 15) << 16;
        break;
    case 0xa6:
        d += ((val & 127) << 16) + ((val & 128) << 5);
        break;
    default:
        return -2;
    }
    return nlsndSeqRequest(d);
}

int nlsndFxControl(int ch, int cmd, int val)
{
    register int d, ret;

    d = cmd + ((ch & 15) << 8);
    switch (cmd) {
    case 0xa4:
        d = ((val & 0x7f00) << 8) + 0x70a4;
        if ((ret = nlsndSeqRequest(d)) != 0) return ret;
        d = 0xa4 + ((val & 127) << 16);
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
    return nlsndSeqRequest(d);
}

int nlsndGdControl(int cmd, int val)
{
    register int d, ret;

    d = cmd;
    switch (d) {
    case 0xa3:
        d += (val & 15) << 16;
        if ((ret = nlsndSeqRequest(d)) != 0) return ret;
        d += 0x100;
        return nlsndSeqRequest(d);
    default:
        return -2;
    }
}


int nlsndSeqRequest(int cmd)
{
    int result;

    result = 0;
    if (D_0c2b4b88)
        return -3;
    D_0c2b4b88 = -1;

    if (!(cmd & 0x80)) {
        result = -2;
        goto done;
    }
    if (*D_0c2b4b8c) {
        result = -1;
        goto done;
    }
    *D_0c2b4b8c++ = cmd;
    if (D_0c2b4b8c == (int *)0xa0800500)
        D_0c2b4b8c = (int *)0xa0800400;
done:
    D_0c2b4b88 = 0;
    return result;
}

int nlsndDriverMidiReqNum(void)
{
    return *(volatile int *)0xa08000ec;
}

/* ---- streams ---- */
int nlsndDriverStatus(void)
{
    return *(volatile int *)0xa08000e8;
}

int nlsndRemainMem(void)
{
    return *(volatile int *)0xa0800088 - D_0c2b4b9c;
}

char *nlsndVersion(void)
{
    return D_0c0d56d0;
}

int nlsndStreamInit(short mono, short stereo, short mode)
{
    int total, size, top;
    int c;
    int end;
    short i, n;

    if (mode) return -2;
    n = stereo * 2 + mono;
    if (n > 8) return -1;
    for (i = 0; i < 8; i++) {
        if (D_0c2b4bc4[i].open == 1) return -3;
    }
    *(volatile int *)0xa08000a0 = mono;
    *(volatile int *)0xa08000a4 = stereo;
    total = *(volatile int *)0xa080008c;
    if (n) {
        if ((D_0c2b4ba0 = (unsigned int)(total - n * 64) / n & 0x7fffffe0) > 0x4000) D_0c2b4ba0 = 0x4000;
        size = D_0c2b4ba0 + 64;
        if ((end = *(int *)D_0c2b4b94) & 31) end = (end & ~31) + 32;
        top = D_0c2b4b98 - size - end;
        c = 0xa0800100;
    } else {
        size = 0;
        D_0c2b4ba0 = 0;
    }
    *(volatile int *)0xa08000a8 = size;
    for (i = 0; i < mono; i++) {
        D_0c2b4bc4[i].open = D_0c2b4bc4[i].playing = 0;
        D_0c2b4bc4[i].buf[0] = top + 0xa0800000;
        *(int *)(c + 12) = top;
        top -= size;
        D_0c2b4bc4[i].buf[1] = 0;
        *(int *)(c + 16) = 0;
        D_0c2b4bc4[i].pos = c + 20;
        D_0c2b4bc4[i].key = c + 4;
        c += 96;
    }
    for (; i < mono + stereo; i++) {
        D_0c2b4bc4[i].open = D_0c2b4bc4[i].playing = 0;
        D_0c2b4bc4[i].buf[1] = top + 0xa0800000;
        *(int *)(c + 16) = top;
        top -= size;
        D_0c2b4bc4[i].buf[0] = top + 0xa0800000;
        *(int *)(c + 12) = top;
        top -= size;
        D_0c2b4bc4[i].pos = c + 20;
        D_0c2b4bc4[i].key = c + 4;
        c += 96;
    }
    for (; i < 8; i++) {
        D_0c2b4bc4[i].open = -1;
        D_0c2b4bc4[i].playing = 0;
        D_0c2b4bc4[i].buf[0] = D_0c2b4bc4[i].buf[1] = -1;
    }
    nlsndSeqRequest(0xa1);
    return 0;
}

HDINFO *nlsndStreamGetHdInfo(void *file, int *size)
{
    HDINFO *hd;

    hd = file;
    *size = hd->size * 16;
    return hd;
}

void nlsndStreamSetHdInfo(short ch, HDINFO *hd)
{
    short i, type;
    int *src, *dst;

    if (D_0c2b4bc4[ch].open != 1) return;
    if (D_0c2b4bc4[ch].playing) return;
    src = (int *)hd;
    dst = (int *)(ch * 96 + 0xa0800100) + 8;
    for (i = 0; i < 64 / sizeof(int); i++) *dst++ = *src++;
    D_0c2b4bc4[ch].freq = hd->freq;
    type = ((unsigned char *)hd)[8];
    switch (type) {
    case 0:
        D_0c2b4bc4[ch].bits = 16;
        break;
    case 1:
        D_0c2b4bc4[ch].bits = 8;
        break;
    case 2:
    case 3:
        D_0c2b4bc4[ch].bits = 4;
        break;
    }
    return;
}

int nlsndStreamGetBufInfo(short ch, short side, int *size)
{
    if (D_0c2b4bc4[ch].open != 1) return 0;
    *size = D_0c2b4ba0;
    return D_0c2b4bc4[ch].buf[side];
}

int nlsndStreamGetFreq(short ch)
{
    if (D_0c2b4bc4[ch].open != 1) return 0;
    return D_0c2b4bc4[ch].freq;
}

int nlsndStreamGetBitSize(short ch)
{
    if (D_0c2b4bc4[ch].open != 1) return 0;
    return D_0c2b4bc4[ch].bits;
}

int nlsndStreamGetPlayPos(short ch)
{
    int pos;

    if (D_0c2b4bc4[ch].open != 1) return 0;
    if (!D_0c2b4bc4[ch].playing) return 0;
    pos = *(volatile int *)D_0c2b4bc4[ch].pos;
    return pos;
}

int nlsndStreamOpen(short type)
{
    int unused;
    short i, found;

    found = 0;
    if (type == 1) {
        for (i = 0; i < 8; i++) {
            if (D_0c2b4bc4[i].open == 0 && D_0c2b4bc4[i].buf[1] == 0) {
                found = 1;
                break;
            }
        }
        if (!found) return -1;
    } else if (type == 2) {
        for (i = 0; i < 8; i++) {
            if (D_0c2b4bc4[i].open == 0 && D_0c2b4bc4[i].buf[1] != 0) {
                found = 1;
                break;
            }
        }
        if (!found) return -1;
    } else {
        return -1;
    }
    D_0c2b4bc4[i].open = 1;
    return i;
}

void nlsndStreamClose(short ch)
{
    if (D_0c2b4bc4[ch].open != 1) return;
    if (D_0c2b4bc4[ch].playing) return;
    D_0c2b4bc4[ch].open = 0;
    return;
}

void nlsndStreamStart(short ch)
{
    int cmd;

    if (D_0c2b4bc4[ch].open != 1) return;
    if (D_0c2b4bc4[ch].playing) return;
    cmd = (ch << 12) + 0x1a1;
    nlsndSeqRequest(cmd);
    D_0c2b4bc4[ch].playing = 1;
    return;
}

void nlsndStreamStop(short ch)
{
    register volatile int *a, *b;
    register int va, vb;
    int cmd;
    volatile int *mode;

    if (D_0c2b4bc4[ch].open != 1) return;
    if (!D_0c2b4bc4[ch].playing) return;
    mode = (int *)(ch * 96 + 0xa0800128);
    cmd = (ch << 12) + 0x2a1;
    while ((a = *(int *volatile *)D_0c2b4bc4[ch].key) == 0) ;
    a = (int *)((int)a | 0xa0000000);
    va = *a;
    va &= 0x7ff;
    *a = va;
    if ((*mode & 0x300) == 0x100) {
        while ((b = *(int *volatile *)(D_0c2b4bc4[ch].key + 4)) == 0) ;
        b = (int *)((int)b | 0xa0000000);
        vb = *b;
        vb &= 0x7ff;
        *b = vb;
    }
    va |= 0x8000;
    *a = va;
    nlsndSeqRequest(cmd);
    D_0c2b4bc4[ch].playing = 0;
    return;
    return;
}

void FUN_0c07f502(short ch)                 /* does nothing */
{
    return;
}

void FUN_0c07f528(short ch)                 /* does nothing */
{
    return;
}

void nlsndStreamGenerateHdInfo(char *hd)
{
    char *d, *s;
    int i;

    s = D_0c0d56e9;
    d = hd;
    for (i = 0; i < 64; i++) *d++ = *s++;
    return;
}

void nlsndStreamSetHdOctFns(HDINFO *file, short oct, short fns)
{
    HDINFO *hd;

    hd = file;
    hd->pitch = (oct << 11) | fns;
    return;
}

void nlsndStreamSetHdChs(HDINFO *file, short chs)
{
    char *p;

    p = (char *)file + 9;
    switch (chs) {
    case 1:
        *p = *p & 0x80;
        break;
    case 2:
        *p = *p & 0x80 | 1;
        break;
    case 4:
        *p = *p & 0x80 | 2;
        break;
    }
    return;
}

void nlsndStreamSetHdVol(char *file, short ch, short vol)
{
    char *hd;

    hd = file;
    *(ch * 4 + hd + 49) = vol;
    return;
}

void nlsndStreamSetHdPan(char *file, short ch, short pan)
{
    char *hd;

    hd = file;
    *(ch * 4 + hd + 50) = pan;
    return;
}

void nlsndStreamSetHdBitSize(HDINFO *file, short bits)
{
    HDINFO *hd;

    hd = file;
    switch (bits) {
    case 4:
        hd->type = 3;
        break;
    case 8:
        hd->type = 1;
        break;
    case 16:
        hd->type = 0;
        break;
    }
    return;
}

void nlsndStreamSetHdFx(char *file, short level, short ch)
{
    char *p;
    int i, v;

    p = file + 51;
    v = (level << 4) | ch;
    for (i = 0; i < 4; i++) {
        *p = v;
        p += 4;
    }
    return;
}

void nlsndStreamSetHdGain(char *file, short gain)
{
    char *p;
    int i;

    p = file + 48;
    for (i = 0; i < 4; i++) {
        *p = gain;
        p += 4;
    }
    return;
}

int nlsndStreamGetParam(char *hd, int what, short ch)
{
    register int len, chs, bits;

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
    switch (what) {
    case 0:
        return ((unsigned short *)hd)[21];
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
        return *(unsigned char *)(ch * 4 + hd + 50);
    case 7:
        return ((unsigned char *)hd)[51] & 15;
    case 8:
        return (((unsigned char *)hd)[51] & 0xf0) >> 4;
    case 9:
        if (hd[31]) {
            return 0;
        } else {
            len = ((unsigned short *)hd)[11] >> 6;
            if (len == 0) {
                return 1;
            } else {
                return len;
            }
        }
    case 10:
        return ((unsigned char *)hd)[30];
    default:
        return -1;
    }
}

void nlsndStreamChgVol(short ch, short side, short vol)
{
    register int cmd;

    if (D_0c2b4bc4[ch].open != 1) return;
    cmd = 0xa2 | ((ch << 12) | (vol << 16));
    cmd += side << 11;
    nlsndSeqRequest(cmd);
    return;
}

void nlsndStreamChgVolBias(short ch, short bias)
{
    register int cmd;

    if (D_0c2b4bc4[ch].open != 1) return;
    cmd = ((bias + 64) << 16) | (ch << 12) | 0xca1;
    nlsndSeqRequest(cmd);
    return;
}

void nlsndStreamChgPan(short ch, short side, short pan)
{
    register int cmd;

    if (D_0c2b4bc4[ch].open != 1) return;
    cmd = (ch << 12) | (pan << 16) | 0x1a2;
    cmd += side << 11;
    nlsndSeqRequest(cmd);
    return;
}

void nlsndStreamTranspose(short ch, short n)
{
    register int cmd;

    if (D_0c2b4bc4[ch].open != 1) return;
    cmd = ((n + 64) << 16) | (ch << 12) | 0x8a1;
    nlsndSeqRequest(cmd);
    return;
}

void nlsndStreamDetune(short ch, short n)
{
    register int cmd;

    if (D_0c2b4bc4[ch].open != 1) return;
    cmd = ((n + 64) << 16) | (ch << 12) | 0x9a1;
    nlsndSeqRequest(cmd);
    return;
}

void nlsndStreamChgFx(short ch, short fx, short level)
{
    register int cmd, cmd2;

    if (D_0c2b4bc4[ch].open != 1) return;
    cmd = (ch << 12) | (level << 16) | 0x2a2;
    nlsndSeqRequest(cmd);
    cmd2 = (ch << 12) | (fx << 16) | 0x3a2;
    nlsndSeqRequest(cmd2);
    if (D_0c2b4bc4[ch].buf[1]) {
        cmd += 0x800;
        nlsndSeqRequest(cmd);
        cmd2 += 0x800;
        nlsndSeqRequest(cmd2);
    }
    return;
}

void nlsndStreamChgFilter(short ch, short a, short b)
{
    register int cmd;

    if (D_0c2b4bc4[ch].open != 1) return;
    cmd = (ch << 12) | (a << 16) | 0xaa1;
    nlsndSeqRequest(cmd);
    cmd = (ch << 12) | (b << 16) | 0xba1;
    nlsndSeqRequest(cmd);
    return;
}

/* ---- copies to sound memory ---- */
void nlsndG2DmaInit(void)
{
    register int i;
    G2DMA *p;

    p = D_0c2b4ce4;
    for (i = 0; i < 16; i++) {
        p->open = 0;
        p++;
    }
    D_0c2b4bbc = 0;
    return;
}

void nlsndSetG2TransMode(int mode)
{
    if (mode) return;
    D_0c2b4bbc = mode;
    return;
}

int nlsndGetG2TransMode(void)
{
    return D_0c2b4bbc;
}

G2DMA *nlsndG2DmaHandleOpen(void)
{
    register int i;
    G2DMA *p;

    p = D_0c2b4ce4;
    for (i = 0; i < 16; i++) {
        if (p->open == 0) {
            p->open = 1;
            return p;
        }
        p++;
    }
    return 0;
}

int nlsndG2DmaHandleClose(G2DMA *p)
{
    if (p->open == 1) {
        p->open = 0;
        return 0;
    }
    return -1;
}

int nlsndG2DmaRequest(G2DMA *p, int *src, int *dst, unsigned int size)
{
    register int i;
    register int *d, *s;

    if (p->open != 1) return -1;
    if ((int)src & 31) return -2;
    if ((int)dst & 31) return -3;
    if (size & 31) return -4;
    if (D_0c2b4bbc == 0) {
        s = src;
        d = dst;
        for (i = 0; i < size / 4; i++) *d++ = *s++;
    } else if (D_0c2b4bbc == 1) {
    } else {
        return -5;
    }
    return 0;
}

int nlsndG2DmaGetStatus(G2DMA *p)
{
    if (p->open != 1) return -1;
    if (D_0c2b4bbc == 0) {
        return 0x100;
    } else if (D_0c2b4bbc == 1) {
    } else {
        return -5;
    }
    return 0;
}
