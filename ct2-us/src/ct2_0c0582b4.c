/* @unit 0C0582B4-0C058B90 -macsave=1 +res00 +tail=ndPuru2Check */
/* Crazy Taxi 2 US 0C0582B4-0C058B90: the rumble pack (Puru Puru Pack): starts and stops the rumble that was asked for;
 * and the controllers: what is plugged into each port, and for how many frames each button is held.
 * Sega's file starts at 0C0580E0; ndPuru2Check from there is a stand-in here (+tail).
 * From ct1_0c05e1d0.c (Crazy Taxi 1). */

typedef struct { int type; } PERINFO;
typedef struct { char c; } BYTE1;
typedef struct { int n; } INT1;
typedef struct {
    int id;                     /* 00 */
    int support;                /* 04 */
    int on;                     /* 08 buttons held */
    char pad0c[36];
    PERINFO *info;              /* 30 */
} PERI;
typedef struct {
    char unit;                  /* 00 */
    unsigned char flag;               /* 01 */
    char power;                 /* 02 */
    char freq;                  /* 03 */
    char inc;                   /* 04 */
    char pad05[3];
} VIB;
typedef struct { char pad00[43]; unsigned char kind; unsigned char port; } PAD;

typedef struct { char *s[4]; } NAMES;

extern int D_0c10c14c[12];              /* the ports, 4 controllers and 8 expansion slots */
extern int D_0c10c17c[4];               /* device types */
extern BYTE1 D_0c10c18c;
extern BYTE1 D_0c10c18d;
extern BYTE1 D_0c10c18e;
extern char D_0c10c190[];
extern char D_0c10c1a0[];
extern char D_0c10c1b8[];
extern char D_0c10c1cc[];
extern char D_0c10c1e0[];
extern unsigned int D_0c130520;
extern char *D_0c130524[12];
extern char *D_0c130554[4];
extern char *D_0c130564[4];
extern int D_0c130584[4];
extern VIB D_0c130594[16];
extern int D_0c130634;
extern int D_0c130638;
extern int D_0c13063c;
extern int D_0c130640;
extern int D_0c1ea840;
extern int D_0c1ea844;
extern PAD D_0c1ea858[];
extern char D_0c28cea0;
extern int D_0c2a274c;
extern int D_0c2aa3f0;
extern long D_0c2b150c;
extern int D_0c2b1510;
extern VIB D_0c2b1514;
extern PERI *D_0c2b151c;
extern int D_0c2b1524;
extern int D_0c2b1528;
extern int D_0c2b152c;
extern int D_0c2b1530;
extern int D_0c2b1534;
extern int D_0c2b1538;
extern int D_0c2b153c;
extern int D_0c2b1540;
extern int D_0c2b1544;
extern int D_0c2b1548[18];
extern int D_0c2b1590[18];

PERI *pdGetPeripheral(int port);
int ndPuru2Check(int port);
int pdVibSetStopTime(int port, char *unit, char *time, int num);
int pdVibStart(int port, VIB *vib, int num);
void syCacheOCWB(void *p, int size);
int nlLocate(int x, int y);
void nlPrintf(char *format, ...);

int FUN_0c057f3c(int port);

/* starts the rumble that was asked for, and stops it when its time is over */
void FUN_0c057bb4(int port)
{
    BYTE1 unit;
    int state;

    unit = D_0c10c18e;
    state = D_0c2b153c;
    if (((D_0c1ea840 != 1 || D_0c1ea844 != 1) && (D_0c1ea840 != 3 || D_0c1ea844 != 1)) || D_0c2aa3f0 == 1) {
        if (state == 1) {
            FUN_0c057f3c(port);
            D_0c2b1538 = 0;
            D_0c2b153c = 2;
        }
        return;
    }
    if (state != 1) {
        D_0c2b153c = 1;
    }
    if (D_0c28cea0 == 0) return;
    if (D_0c2a274c != 0 && !(D_0c2b1538 & 1)) {
        if (++D_0c2b1540 >= 10) goto count;
        FUN_0c057f3c(port);
    } else {
        D_0c2b1540 = 0;
        if (ndPuru2Check(port) == 0) return;
        if (D_0c2b1538 & 0x10000000) {
            if (D_0c2b1544 == 1) {
                D_0c2b1514 = D_0c130594[8];
                D_0c2b1514.power = -1 - D_0c130634;
                if (D_0c2b1514.power < -7) {
                    D_0c2b1514.power = -7;
                }
                pdVibStart(port, &D_0c2b1514, 1);
            } else {
                D_0c2b1514 = D_0c130594[0];
                D_0c2b1514.power = D_0c130634;
                pdVibStart(port, &D_0c2b1514, 1);
            }
            D_0c2b1510 = 0x10000000;
            D_0c2b150c = D_0c130520;
            D_0c2b1538 = 0;
        } else {
            if (D_0c2b1538 & 0x1000000) {
                if (D_0c2b1510 <= 0x1000000) {
                    if (D_0c2b150c != 0) {
                        FUN_0c057f3c(port);
                        return;
                    } else {
                        if (D_0c2b1544 == 1) {
                            pdVibStart(port, &D_0c130594[9], 1);
                        } else {
                            pdVibStart(port, &D_0c130594[1], 1);
                        }
                    }
                }
                D_0c2b1510 = 0x1000000;
                D_0c2b150c = D_0c130520;
                D_0c2b1538 &= 0xfeeeeeee;
            } else if (D_0c2b1538 & 0x100000) {
                if (D_0c2b1510 <= 0x100000) {
                    if (D_0c2b150c != 0) {
                        FUN_0c057f3c(port);
                        return;
                    } else {
                        if (D_0c2b1544 == 1) {
                            pdVibStart(port, &D_0c130594[10], 1);
                        } else {
                            pdVibStart(port, &D_0c130594[2], 1);
                        }
                    }
                }
                D_0c2b1510 = 0x100000;
                D_0c2b150c = D_0c130520;
                D_0c2b1538 &= 0xffeeeeee;
            } else if (D_0c2b1538 & 0x10000) {
                if (D_0c2b1510 <= 0x10000) {
                    if (D_0c2b150c != 0) {
                        FUN_0c057f3c(port);
                        return;
                    } else {
                        if (D_0c2b1544 == 1) {
                            pdVibStart(port, &D_0c130594[15], 1);
                        } else {
                            pdVibStart(port, &D_0c130594[7], 1);
                        }
                    }
                }
                D_0c2b1510 = 0x10000;
                D_0c2b150c = D_0c130520;
                D_0c2b1538 &= 0xfffeeeee;
            } else if (D_0c2b1538 & 0x1000) {
                if (D_0c2b1510 <= 0x1000) {
                    if (D_0c2b150c != 0) {
                        FUN_0c057f3c(port);
                        return;
                    } else {
                        if (D_0c13063c == 0) {
                            if (D_0c2b1544 == 1) {
                                pdVibStart(port, &D_0c130594[11], 1);
                            } else {
                                pdVibStart(port, &D_0c130594[3], 1);
                            }
                        } else {
                            if (D_0c2b1544 == 1) {
                                pdVibStart(port, &D_0c130594[12], 1);
                            } else {
                                pdVibStart(port, &D_0c130594[4], 1);
                            }
                        }
                    }
                }
                D_0c2b1510 = 0x1000;
                D_0c2b150c = D_0c130520;
                D_0c2b1538 &= 0xffffeeee;
            } else if (D_0c2b1538 & 0x100) {
                if (D_0c2b1510 <= 0x100) {
                    if (D_0c2b150c != 0) {
                        FUN_0c057f3c(port);
                        return;
                    } else {
                        if (D_0c2b1544 == 1) {
                            pdVibStart(port, &D_0c130594[13], 1);
                        } else {
                            pdVibStart(port, &D_0c130594[5], 1);
                        }
                    }
                }
                D_0c2b1510 = 0x100;
                D_0c2b150c = D_0c130520;
                D_0c2b1538 &= 0xfffffeee;
            } else if (D_0c2b1538 & 1) {
                D_0c2b1514.flag = 0x80;
                D_0c2b1514.power = 4;
                D_0c2b1514.freq = 7;
                D_0c2b1514.inc = 1;
                syCacheOCWB(&D_0c2b1514, 128);
                pdVibStart(port, &D_0c2b1514, 1);
                D_0c2b1510 = 1;
                D_0c2b150c = 3;
                D_0c2b1538 = 0;
            } else if (D_0c1ea840 == 1 && D_0c1ea844 == 1) {
                if (D_0c2b150c == 0) {
                    if (D_0c2b1544 != 1) {
                        if (pdVibStart(port, &D_0c130594[6], 1) == -1) return;
                    }
                    D_0c2b150c = 10;
                    D_0c2b1510 = 16;
                }
            }
        }
    }
count:
    if (D_0c2b150c > 0) {
        D_0c2b150c--;
    }
    if (D_0c2b150c == 0) {
        FUN_0c057f3c(port);
        D_0c2b1538 = 0;
    }
}

int FUN_0c057f3c(int port)
{
    int ret;

    if (ndPuru2Check(port) != 0) {
        D_0c2b1514.flag = 0;
        D_0c2b1514.power = 0;
        D_0c2b1514.freq = 0;
        D_0c2b1514.inc = 0;
        ret = pdVibStart(port, &D_0c2b1514, 1);
        if (ret == 0) {
            D_0c2b1510 = 0;
            D_0c2b150c = 0;
        } else {
            return ret;
        }
    }
    /* no return here: in Sega's code only the failure path above sets a value */
}

void ndPuru2Reset(int port)
{
    pdGetPeripheral(port);
    if (D_0c1ea858[0].port == 2) {
        if (!(D_0c2b151c->info->type & 0x100)) return;
        while (FUN_0c057f3c(port) == 0) {
        }
    }
    D_0c2b1538 = 0;
}

void ndInitPeripheralPack(void)
{
    int i;

    for (i = 0; i < 18; i++) {
        D_0c2b1548[i] = 0;
        D_0c2b1590[i] = 0;
    }
}

void FUN_0c058000(int port)
{
    INT1 p;

    p.n = port;
    D_0c2b151c = pdGetPeripheral(p.n);
}

/* shows what is plugged in */
void FUN_0c058016(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        FUN_0c058000(D_0c10c14c[i]);
        if (D_0c2b151c->info->type & D_0c10c17c[1]) {
            nlLocate(5, i + 40);
            nlPrintf(D_0c10c190, D_0c130524[i], D_0c130564[1]);
            continue;
        } else if (D_0c2b151c->info->type & D_0c10c17c[0]) {
            nlLocate(5, i + 40);
            nlPrintf(D_0c10c190, D_0c130524[i], D_0c130564[0]);
            continue;
        } else {
            nlLocate(5, i + 40);
            nlPrintf(D_0c10c1a0, D_0c130524[i]);
            continue;
        }
    }
    for (i = 4; i < 12; i++) {
        FUN_0c058000(D_0c10c14c[i]);
        if (D_0c2b151c->info->type & D_0c10c17c[2]) {
            nlLocate(5, i + 40);
            nlPrintf(D_0c10c190, D_0c130524[i], D_0c130564[2]);
            continue;
        } else if (D_0c2b151c->info->type & D_0c10c17c[3]) {
            nlLocate(5, i + 40);
            nlPrintf(D_0c10c190, D_0c130524[i], D_0c130564[3]);
            continue;
        } else {
            nlLocate(5, i + 40);
            nlPrintf(D_0c10c1a0, D_0c130524[i]);
            continue;
        }
    }
}

/* the same as bits, four for each port */
void FUN_0c0581b8(unsigned short *pads, unsigned int *slots)
{
    int i;
    int bit;
    unsigned int top = 0x10000000;
    unsigned int mask;

    *pads = 0;
    *slots = 0;
    for (i = 0; i < 4; i++) {
        D_0c2b151c = pdGetPeripheral(D_0c10c14c[i]);
        bit = 0x1000 >> (i * 4);
        if ((D_0c2b151c->info->type & D_0c10c17c[1]) || (D_0c2b151c->info->type & D_0c10c17c[0])) {
            if (D_0c2b151c->info->type & D_0c10c17c[1]) {
                *pads |= bit << 1;
            } else if (D_0c2b151c->info->type & D_0c10c17c[0]) {
                *pads |= bit;
            }
        } else {
            nlLocate(5, i + 40);
            nlPrintf(D_0c10c1b8, ((NAMES *)D_0c130554)->s[i]);
        }
    }
    for (i = 4; i < 12; i++) {
        if ((D_0c130584 + i % 4)[0] & *pads) {
            D_0c2b151c = pdGetPeripheral(D_0c10c14c[i]);
            mask = top >> ((i - 4) * 4);
            if ((D_0c2b151c->info->type & D_0c10c17c[2]) || (D_0c2b151c->info->type & D_0c10c17c[3])) {
                if (D_0c2b151c->info->type & D_0c10c17c[3]) {
                    *slots |= mask << 1;
                } else if (D_0c2b151c->info->type & D_0c10c17c[2]) {
                    *slots |= mask;
                    if (i < 8) {
                        nlLocate(5, i % 4 + 40);
                        nlPrintf(D_0c10c1cc, D_0c130554[i % 4]);
                    }
                    continue;
                }
                if (i < 8) {
                    nlLocate(5, i % 4 + 40);
                    nlPrintf(D_0c10c1e0, D_0c130554[i % 4]);
                }
            } else {
                if (i < 8) {
                    nlLocate(5, i % 4 + 40);
                    nlPrintf(D_0c10c1e0, D_0c130554[i % 4]);
                }
            }
        }
    }
}

/* counts for how many frames each button is held */
void FUN_0c0583b8(void)
{
    int i;

    for (i = 0; i < 18; i++) {
        if (D_0c2b151c->on != 0) {
            if (D_0c2b151c->on & (1 << i)) {
                if (D_0c2b1590[i] == 0) {
                    D_0c2b1548[i] = 0;
                    D_0c2b1590[i] = 1;
                }
                D_0c2b1548[i]++;
            }
        } else {
            if (D_0c2b1590[i] == 1) {
                D_0c2b1590[i] = 0;
            }
        }
    }
}

int ndGetButtonFrame(int n)
{
    return D_0c2b1548[n];
}

/* the first port with a controller, or -1 */
int FUN_0c058424(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        FUN_0c058000(D_0c10c14c[i]);
        if (D_0c2b151c->info->type & 1) {
            return D_0c10c14c[i];
        }
    }
    return -1;
}

/* Stand-in, not in this unit: only its size counts */
extern void _builtin_sleep(void);
#define S1 _builtin_sleep();
#define S10 S1 S1 S1 S1 S1 S1 S1 S1 S1 S1

int ndPuru2Check(int port)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S1 S1 S1 S1 S1
    S1 S1 S1
}
