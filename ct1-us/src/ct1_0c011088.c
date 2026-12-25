/* @unit 0C011088-0C011B7C -pic=1 -macsave=1 +r01 +resfffd +asmfunc=bootDevRead16:0C0111E8,bootDevRecv:0C0112C6,bootDevSend:0C01138C,bootDevSetReg:0C0115B8,bootSerialReady:0C0119A4,bootSerialEnd:+0C011A90,bootSerialInit:0C011AEA,bootSerialGetByte:0C011B2C,bootSerialPutByte:+0C011B7C */
/* The boot code, last part: the debug device (one byte register every four bytes) and the serial port SCIF. */
#define P2 0xa0000000                       /* the uncached area */
#define CALL(f) ((int (*)())((unsigned int)(f) | P2))

/* the debug device: one byte register every four bytes */
typedef struct { volatile char r0, p0[3], r4, p4[3], r8, p8[3], r12, p12[3], r16, p16[3], r20, p20[3], r24, p24[3], r28, p28[3],
                 r32, p32[3], r36, p36[3], r40, p40[3], r44, p44[3], r48, p48[3], r52, p52[3], r56, p56[3], r60, p60[3]; } REG;
typedef struct { volatile char v; char pad[3]; } CELL;
extern REG *D_ac00f728, *D_ac00f72c, *D_ac00f730;
extern int D_ac00f718;                      /* which device */
extern CELL *D_ac00f734;
#define R(o) D_ac00f728->r##o
#define RD(o) D_ac00f72c->r##o
#define RC(o) D_ac00f730->r##o
extern void *D_ac00f704;                    /* a text about this program */

void bootDevInit(void), bootDevCommand(void);
int bootDevCheckStatus(void);
void bootDevRead16(), bootDevRecv(), bootDevSend(), bootDevReset(void), bootParsePacket(), bootDevSetReg(), bootInitTables(void);
int bootDevWaitReady(), bootDevWaitNotBusy(), bootDevWaitBusy(), bootSerialReady();
void bootNop(void), bootSerialRecvHeader(), bootSerialRecv(), bootSerialSend();
int bootSerialInit(), bootSerialDataReady();
char bootSerialGetByte(void);
void bootSerialPutByte();

void bootDevInit(void)
{
    int i;

    for (i = 16; i > 0; i--) {
        R(8);
        R(16);
        R(20);
    }
    R(60) = 0xc0;
    RC(12) = 0;
    RC(36) = 0;
    R(20) = 0x43;
    CALL(bootDevWaitReady)();
    R(60) = 0;
}

void bootDevCommand(void)
{
    R(60) = 0xc0;
    RC(12) = 0x80;
    RC(36) = 0x80;
    R(20) = 0x43;
    CALL(bootDevWaitReady)();
    R(60) = 0;
}

int bootDevCheckStatus(void)
{
    unsigned char s;

    if ((R(8) & 0x80) == 0) return 0;
    s = (unsigned char)R(16);
    R(20);
    if (!(s == 0x80 || s == 0x81)) return 0;
    if (s == 0x81) {
        R(20) = 0x39;
        CALL(bootDevWaitReady)();
        RD(0);
    }
    return 1;
}

void bootDevRead16(char *to)
{
    int i;

    R(20) = 0x3b;
    CALL(bootDevWaitReady)();
    for (i = 0; i < 16; i++) to[i] = ((CELL *)D_ac00f72c)[i].v;
}

void bootDevRecv(char *to, int n)
{
    char *d = to;
    char save = to[n];

    R(24) = 0;
    R(28) = 1;
    R(32) = n >> 16;
    R(36) = n >> 8;
    R(40) = n;
    R(44) = 0;
    CALL(bootDevWaitNotBusy)();
    R(20) = 0x36;
    CALL(bootDevWaitBusy)();
    CALL(bootDevWaitBusy)();
    CALL(bootDevWaitBusy)();
    CALL(bootDevWaitBusy)();
    while (1) {
        if (R(8) & 4) {
            *d++ = R(0);
            *d++ = R(4);
            continue;
        }
        if (R(8) & 0x40) continue;
        break;
    }
    CALL(bootDevWaitReady)();
    to[n] = save;
}

void bootDevSend(char *from, int n)
{
    R(24) = 0;
    R(28) = 1;
    R(32) = n >> 16;
    R(36) = n >> 8;
    R(40) = n;
    R(44) = 0;
    CALL(bootDevWaitNotBusy)();
    R(20) = 0x34;
    CALL(bootDevWaitBusy)();
    CALL(bootDevWaitBusy)();
    CALL(bootDevWaitBusy)();
    CALL(bootDevWaitBusy)();
    while (1) {
        if (R(8) & 4) {
            R(0) = *from++;
            R(4) = *from++;
            continue;
        }
        if (R(8) & 0x40) continue;
        break;
    }
    CALL(bootDevWaitReady)();
}

void bootDevReset(void)
{
    RD(0) = 0;
    RD(4) = 0;
    R(20) = 0x24;
    CALL(bootDevWaitReady)();
}

void bootParsePacket(unsigned char *p)
{
    int addr, i;
    char buf[32];
    unsigned int n;
    char *q;

    switch (p[0]) {
    case 0:
        break;
    case 3:
        q = buf;
        for (i = 32; i > 0; i--) *q++ = 0;
        n = p[4];
        if (n > 0) CALL(bootDevSend)(buf, n);
        break;
    case 18:
        n = p[4];
        if (n > 0) CALL(bootDevSend)(D_ac00f704, n);
        break;
    case 27:
        break;
    case 40:
        addr = (p[2] << 24) + (p[3] << 16) + (p[4] << 8) + p[5];
        n = (p[6] << 16) + (p[7] << 8) + p[8];
        if (n > 0) CALL(bootDevSend)((char *)addr, n);
        break;
    case 42:
        addr = (p[2] << 24) + (p[3] << 16) + (p[4] << 8) + p[5];
        n = (p[6] << 16) + (p[7] << 8) + p[8];
        if (n > 0) CALL(bootDevRecv)((char *)addr, n);
        break;
    case 37:
        q = buf;
        for (i = 32; i > 0; i--) *q++ = 0;
        CALL(bootDevSend)(buf, 8);
        break;
    }
}

void bootDevSetReg(unsigned int reg, int v)
{
    R(60) = (reg >> 4) | 0x80;
    D_ac00f734[reg & 15].v = v;
}

void bootInitTables(void)
{
    int i;

    for (i = 0; i < 256; i++) CALL(bootDevSetReg)(i, 0);
    i = 0;
#define S(v) CALL(bootDevSetReg)(i++, v)
    S(0xec); S(0x60); S(0xed); S(0x61); S(0xe7); S(0x60); S(0xc7); S(0x81); S(0xd1); S(12);
    S(57); S(98); S(59); S(112); S(58); S(100); S(56); S(101); S(51); S(0x80); S(0xe7); S(112);
    S(0xc7); S(2); S(0xd1); S(28); S(0x91); S(0xe0); S(0x90); S(0xe0); S(0x80); S(0x80);
    CALL(bootDevSetReg)(100, 0x80);
    R(60) = 0;
}

int bootDevWaitReady(void)
{
    int i;
    char s;

    for (i = 0; i < 9999; i++) if (R(8) & 0x80) break;
    if (i != 9999) {
        s = R(16);
        R(20);
        if (s == 0x60 || s == 0x61 || s == 0x62) return 0;
    }
    return 1;
}

int bootDevWaitNotBusy(void)
{
    int i;

    for (i = 0; i < 9999; i++) if (!(R(8) & 0x40)) break;
    return (i == 9999) ? 1 : 0;
}

int bootDevWaitBusy(void)
{
    int i;

    for (i = 0; i < 9999; i++) if (R(8) & 0x40) break;
    return (i == 9999) ? 1 : 0;
}

int bootSerialReady(void)
{
    return CALL(bootSerialDataReady)() ? 1 : 0;
}

void bootNop(void)
{
}

void bootSerialRecvHeader(char *to)
{
    int i;

    for (i = 0; i < 8; i++) to[i] = CALL(bootSerialGetByte)();
}

void bootSerialRecv(char *to, int n)
{
    int i;

    for (i = 0; i < n; i++) to[i] = CALL(bootSerialGetByte)();
}

void bootSerialSend(char *from, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if ((i & 15) == 0) CALL(bootSerialGetByte)();
        CALL(bootSerialPutByte)(from[i]);
    }
}

#define SCSMR2  (*(volatile short *)0xffe80000)
#define SCBRR2  (*(volatile char *)0xffe80004)
#define SCSCR2  (*(volatile short *)0xffe80008)
#define SCFTDR2 (*(char *)0xffe8000c)
#define SCFSR2  (*(unsigned short *)0xffe80010)
#define SCFRDR2 (*(char *)0xffe80014)
#define SCFCR2  (*(volatile short *)0xffe80018)

void bootSerialEnd(void)
{
    D_ac00f718 = 2;
}

int bootSerialInit(int a, int rate)
{
    volatile int i;

    SCSCR2 = 0;
    SCFCR2 = 6;
    SCSMR2 = 0;
    switch (rate) {
    case 0x180: case 38400: SCBRR2 = 40; break;
    case 115: case 0x1c200: SCBRR2 = 13; break;
    }
    for (i = 0; i < 100000; i++) ;
    SCFCR2 = 0;
    SCSCR2 = 0x30;
    return 0;
}

int bootSerialDataReady(void)
{
    int r = 0;

    if ((SCFSR2 & 2) == 2) r = 1;
    return r;
}

char bootSerialGetByte(void)
{
    char c;

    while (!CALL(bootSerialDataReady)()) ;
    c = SCFRDR2;
    SCFSR2 &= ~2;
    return c;
}

void bootSerialPutByte(char c)
{
    while ((SCFSR2 & 0x20) != 0x20) ;
    SCFTDR2 = c;
    SCFSR2 &= 0x9f;
}
