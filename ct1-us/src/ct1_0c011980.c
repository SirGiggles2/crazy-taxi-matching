/* @unit 0C011980-0C011B7C -pic=1 -macsave=1 +r01 +resfffd +asmfunc=bootSerialInit:0C011AEA,bootSerialGetByte:0C011B2C,bootSerialPutByte:+0C011B7C */
/* The serial port of the boot code: a source file of its own (the literal pool in front of it ends early, and only as the first function
   of a file does bootSerialReady get the game's registers). bootSerialPutByte is exact too, but the literals of the two functions in front of
   it lie behind it. */
#define P2 0xa0000000                       /* the uncached area */
#define CALL(f) ((int (*)())((unsigned int)(f) | P2))

extern int D_ac00f718;                      /* which device */

void bootNop(void), bootSerialRecvHeader(), bootSerialRecv(), bootSerialSend(), bootSerialEnd(void);
int bootSerialInit(), bootSerialDataReady();
char bootSerialGetByte(void);
void bootSerialPutByte();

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
