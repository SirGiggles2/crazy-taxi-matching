/* @unit 0C010154-0C010C18 -pic=1 -macsave=1 +r01 +resfffd +asmfunc=bootJumpVector:0C010170,bootMain:0C010368,bootRunPacket:0C010402,bootDispatchPacket:0C0105D4,bootTimerTick:0C010630,bootRecvToBuffer:0C0107FE,bootInstallVectors:+0C010C18 */
/* The start of the program: the debugger's side of the boot code, first part. It answers packets from the serial port or the
   debug device. It runs from the uncached copy of itself: CALL() sets the address bits of the uncached area. */
#define P2 0xa0000000                       /* the uncached area */
#define CALL(f) ((int (*)())((unsigned int)(f) | P2))

typedef struct { unsigned char type, cmd; unsigned short n; void *addr; } PACKET;

extern char D_ac007800[];                   /* the transfer buffer */
#define BUF ((void *)D_ac007800)
extern char D_00001ab0[], D_00001af8[];
extern volatile short D_8c000070;
extern char D_0c00e078[];
#define D_8c00e078 (*(int *)((int)D_0c00e078 + 0x80000000))
extern int D_8c00f400;
extern unsigned int D_8c00f5c0[];
extern unsigned int D_8c00fa18;             /* the exception's code */
#define D_8c00fa1c (*(int **)0x8c00fa1c)    /* the saved registers */
extern unsigned char D_a30100a0, D_a30100c0;/* the lights, the switches */
extern void *D_ac00f700, *D_ac00f704;       /* texts about this program */
extern volatile int D_ac00f708, D_ac00f70c; /* the device answers, the serial port answers */
extern volatile unsigned char D_ac00f710;   /* the light that runs */
#define D_ac00f714 (*(volatile int *)0xac00f714)
extern int D_ac00f718;                      /* which device */
extern volatile int D_ac00f71c;             /* the switches */
extern int D_ac00f720, D_ac00f724;          /* ticks, the running light's direction */
extern int D_ff000020;                      /* TRA */
#define D_ff000024 (*(volatile int *)0xff000024)
extern volatile int D_ff000028, D_ffa00040; /* INTEVT, DMAOR */

void D_0c010100(), bootStart();
void bootMain(void);
int bootRunPacket();
void bootDispatchPacket(int dev, PACKET *buf);
void bootTimerTick(void);
void bootInitLink(void);
void bootCopyBuffer(int dev, int size, void *to, int n);
void bootRecvToBuffer(int dev, int size, void *to, int n);
void bootSendFromBuffer(int dev, int size, void *to, int n);
int bootPollLink(int dev);
void bootRecvHeader(int dev, void *buf);
void bootSendData(int dev, void *buf, int n);
void bootRecvData(int dev, void *buf, int n);
void bootEndTransfer(int dev);
void bootCopyWords(int *to, int *from, int n);
void bootFillWords(int *to, int v, int n);
void bootWritePortInv(int v);
void bootJumpUncached(void);
void bootClearDma(void);
void bootSerialReady(), D_0c010e3c();
void D_0c010d20(), D_0c010d2c(), D_0c010d40(), D_0c010d54(), D_0c010d60(), D_0c010d66(), D_0c010f04(), D_0c010f08();
void bootInstallVectors(), bootInitBuffers();
int bootSelectDevice();
void bootDevInit(), bootDevCommand(), bootDevRead16(), bootDevRecv(), bootDevSend(), bootDevReset(), bootParsePacket(), bootNop();
int bootDevCheckStatus();
void bootSerialRecvHeader(), bootSerialRecv(), bootSerialSend(), bootSerialPutByte();
int bootSerialInit(), bootSerialDataReady();
char bootSerialGetByte();

int bootReturnOne(void)
{
    return 1;
}

void bootJumpVector(void)
{
    unsigned int v = D_8c00fa18;
    int f;

    v >>= 3;
    v += (int)D_8c00f5c0;
    v = *(int *)v;
    f = v;
    ((void (*)())f)();
}

#pragma noregsave(bootMain)
void bootMain(void)
{
    int j, i, dev, r, zero;
    volatile int k;
    struct { PACKET a, b; } buf;
    volatile int *p08;

    CALL(bootClearDma)();
    CALL(bootInstallVectors)();
    CALL(bootInitBuffers)();
    D_ac00f718 = 2;
    { volatile int *p = &D_ac00f71c;
    if (D_8c000070 == 0x3030) *p = 143;
    else *p = D_a30100c0; }
    D_ac00f700 = (char *)((int)D_0c010100 + (int)D_00001ab0);
    D_ac00f704 = (char *)((int)bootStart + (int)D_00001af8);
    zero = 0;
    i = zero;
    r = 3;
    while (i < r) {
        CALL(bootWritePortInv)(255);
        for (j = 0x20000; j > 0; j--) ;
        CALL(bootWritePortInv)(0);
        for (j = 0x20000; j > 0; j--) ;
        i++;
    }
    CALL(bootInitLink)();
    D_ac00f710 = 1;
    p08 = &D_ac00f708;
    D_ac00f714 = zero;
    for (k = zero;; k++) {
        CALL(bootTimerTick)();
        dev = k;
        r = 255;
        dev = dev & 1;
        if (CALL(bootPollLink)(dev)) r = CALL(bootRunPacket)(dev, &buf);
        if (r != 255) CALL(bootDispatchPacket)(r, &buf);
        if (D_ac00f714 == 0 && (D_ac00f71c & 0x80)) {
            if (*p08) CALL(bootDevCommand)();
            CALL(bootWritePortInv)(255);
            CALL(bootJumpUncached)();
            if (*p08) CALL(bootDevInit)();
            D_ac00f714 = 1;
        }
    }
}

void bootSaveCause(void)
{
    int code = D_8c00fa18;

    if (code == 0x160) code |= (D_ff000020 >> 2) << 16;
    if (code == 0x1c0) D_ffa00040 &= ~2;
    if (code == 0) code = D_ff000024;
    D_8c00fa1c[31] = code;
    D_ff000024 = 0;
    D_ff000028 = 0;
    D_ff000020 = 0;
}

int bootRunPacket(int dev, unsigned char *buf)
{
    unsigned char *p = buf;
    int r = dev;

    D_ac00f714 = 1;
    CALL(bootRecvHeader)(dev, p);
    if (r == 0 && p[0] != 41) {
        CALL(bootParsePacket)(p);
        CALL(bootDevReset)();
        r = 255;
    }
    return r;
}

void bootDispatchPacket(int dev, PACKET *buf)
{
    switch (buf->cmd & 0xf0) {
    case 0x00:
        CALL(bootSendData)(dev, D_ac00f700, 64);
        CALL(bootEndTransfer)(dev);
        break;
    case 0x10:
        {
        int size = buf->cmd & 7;
        void *addr = buf->addr;
        int n = buf->n;

        CALL(bootCopyBuffer)(dev, size, addr, n);
        }
        break;
    case 0x20:
        {
        int size = buf->cmd & 7;
        void *addr = buf->addr;
        int n = buf->n;

        CALL(bootRecvToBuffer)(dev, size, addr, n);
        }
        break;
    case 0x30:
        {
        int size = buf->cmd & 7;
        void *addr = buf->addr;
        int n = buf->n;

        CALL(bootSendFromBuffer)(dev, size, addr, n);
        }
        break;
    case 0xf0:
        CALL(bootWritePortInv)(255);
        CALL(bootEndTransfer)(dev);
        if (D_ac00f708) CALL(bootDevCommand)();
        CALL(D_0c010e3c)();
        if (D_ac00f708) CALL(bootDevInit)();
        D_8c00f400 = D_8c00fa1c[31];
        if (dev == 1) {
            dev = 0;
            if (CALL(bootSerialDataReady)()) dev = CALL(bootSerialGetByte)();
            CALL(bootSerialPutByte)((unsigned char)dev);
        }
        break;
    }
}

void bootTimerTick(void)
{
    if ((D_ac00f720++ & 0xfff) == 0) {
        int *dir = &D_ac00f724;
        unsigned char *led = &D_ac00f710;

        if (*dir == 0) *led <<= 1;
        else *led = *led >> 1;
        if (!*led) {
            *led = *dir ? 1 : 0x80;
            *dir = ~*dir;
        }
        CALL(bootWritePortInv)(*led);
    }
}

void bootInitLink(void)
{
    int k;

    D_ac00f708 = 0;
    D_ac00f70c = 0;
    k = D_ac00f71c & 7;
    if (k != 7) {
        if (CALL(bootSelectDevice)(k) == 0) D_ac00f708 = 1;
    }
    if (CALL(bootSerialInit)(0, 0x1c200) == 0) D_ac00f70c = 1;
}

void bootCopyBuffer(int dev, int size, void *from, int n)
{
    int i;
    void *p = BUF;

    switch (size) {
    case 1: {
        char *a = p, *b = from;
        for (i = 0; i < n; i++) *a++ = *b++;
        break;
    }
    case 2: {
        short *a = p, *b = from;
        for (i = 0; i < n; i++) *a++ = *b++;
        break;
    }
    case 4: {
        int *a = p, *b = from;
        for (i = 0; i < n; i++) *a++ = *b++;
        break;
    }
    }
    CALL(bootSendData)(dev, BUF, size * n);
    CALL(bootEndTransfer)(dev);
}

void bootRecvToBuffer(int dev, int size, void *to, int n)
{
    int i;
    void *p;

    CALL(bootRecvData)(dev, BUF, size * n);
    CALL(bootEndTransfer)(dev);
    if (n == 0) return;
    p = BUF;
    switch (size) {
    case 1: {
        char *a = p, *b = to;
        for (i = 0; i < n; i++) *b++ = *a++;
        break;
    }
    case 2: {
        short *b = to, *a = p;
        for (i = 0; i < n; i++) *b++ = *a++;
        break;
    }
    case 4: {
        int *a = p, *b = to;
        for (i = 0; i < n; i++) *b++ = *a++;
        break;
    }
    }
}

void bootSendFromBuffer(int dev, int size, void *to, int n)
{
    int i;
    void *p;

    CALL(bootRecvData)(dev, BUF, size);
    CALL(bootEndTransfer)(dev);
    if (n == 0) return;
    p = BUF;
    switch (size) {
    case 1: {
        char *b = to;
        char v = *(char *)p;
        for (i = 0; i < n; i++) *b++ = v;
        break;
    }
    case 2: {
        short v = *(short *)p;
        short *b = to;
        for (i = 0; i < n; i++) *b++ = v;
        break;
    }
    case 4: {
        int v = *(int *)p;
        int *b = to;
        for (i = 0; i < n; i++) *b++ = v;
        break;
    }
    }
}

int bootPollLink(int dev)
{
    int r = 0;

    if (D_ac00f708 && dev == 0) r = CALL(bootDevCheckStatus)();
    if (D_ac00f70c && dev == 1) r = CALL(bootSerialReady)();
    return r;
}

void bootRecvHeader(int dev, void *buf)
{
    dev ? CALL(bootSerialRecvHeader)(buf) : CALL(bootDevRead16)(buf);
}

void bootSendData(int dev, void *buf, int n)
{
    dev ? CALL(bootSerialSend)(buf, n) : CALL(bootDevSend)(buf, n);
}

void bootRecvData(int dev, void *buf, int n)
{
    dev ? CALL(bootSerialRecv)(buf, n) : CALL(bootDevRecv)(buf, n);
}

void bootEndTransfer(int dev)
{
    dev ? CALL(bootNop)() : CALL(bootDevReset)();
}

void bootCopyWords(int *to, int *from, int n)
{
    int i;
    int *d = to, *s = from;

    for (i = 0; i < n; i++) *d++ = *s++;
}

void bootFillWords(int *to, int v, int n)
{
    int i;
    int *d = to;

    for (i = 0; i < n; i++) *d++ = v;
}

void bootWritePortInv(int v)
{
    if (D_ac00f71c == 143) return;
    D_a30100a0 = ~v;
}

void bootJumpUncached(void)
{
    D_8c00e078 = 0x0c020000;
    CALL(D_0c010e3c)();
}

void bootClearDma(void)
{
    *(volatile int *)0xffa00008 = 0;
    *(volatile int *)0xffa00018 = 0;
    *(volatile int *)0xffa00028 = 0;
}

void bootInstallVectors(void)
{
    int i;
    int n;

    CALL(bootFillWords)(0x8c00f400, 0, 448);
    CALL(bootFillWords)(0x0c010000, 0, 4096);
    CALL(bootCopyWords)(0x8c00fa20, D_0c010d20, 8);
    *(int *)(0x8c00fa20 + ((int)D_0c010d2c - (int)D_0c010d20)) = 0x8c00fa30;
    *(int *)D_0c010f04 = 0x8c00fa20;
    *(int *)D_0c010f08 = 0x8c00fa3c;
    CALL(bootCopyWords)(0x8c00f500, D_0c010d40, 8);
    CALL(bootCopyWords)(0x8c00f800, D_0c010d40, 8);
    CALL(bootCopyWords)(0x8c00fa00, D_0c010d40, 8);
    n = (int)D_0c010d54 - (int)D_0c010d40;
    *(int *)(0x8c00f500 + n) = (int)D_0c010d60 & 0x8fffffff;
    *(int *)(0x8c00f800 + n) = (int)D_0c010d60 & 0x8fffffff;
    *(int *)(0x8c00fa00 + n) = (int)D_0c010d66 & 0x8fffffff;
    for (i = 0; i < 66; i++) ((int *)0x8c00f5c0)[i] = (int)bootReturnOne;
}
