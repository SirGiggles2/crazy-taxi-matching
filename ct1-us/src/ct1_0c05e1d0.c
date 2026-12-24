/* @unit 0C05E0C0-0C05EB08 -extra=a=400 -round=zero +r01 +asmfunc=ndCurrentPeriCheck,ndPuru2Stop,ndPuru2Start,nd_Exec_Puru2,ndPeriCheck2 */
/* The whole file. nd_Init_Puru2 and ndPuru2Check are linked from ct1_0c05e0c0.c; they stay here too because the
   callers reach ndPuru2Check with a bsr. Open: ndPuru2Start (one register pair) and ndPeriCheck2 (the slot test:
   codediff says 0, port.py does not). Once both match, make this the unit and drop ct1_0c05e0c0.c. */
/* The rumble pack (Puru Puru Pack) and the peripheral check. */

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

extern int D_0c0d1978[12];              /* the ports, 4 controllers and 8 expansion slots */
extern int D_0c0d19a8[4];               /* device types */
extern BYTE1 D_0c0d19b8;
extern BYTE1 D_0c0d19b9;
extern BYTE1 D_0c0d19ba;
extern char D_0c0d19bc[];
extern char D_0c0d19cc[];
extern char D_0c0d19e4[];
extern char D_0c0d19f8[];
extern char D_0c0d1a0c[];
extern unsigned int D_0c130708;
extern char *D_0c13070c[12];
extern char *D_0c13073c[4];
extern char *D_0c13074c[4];
extern int D_0c13076c[4];
extern VIB D_0c13077c[13];
extern int D_0c13080c;
extern int D_0c130810;
extern int D_0c130814;
extern int D_0c1ebf54;
extern int D_0c1ebf58;
extern PAD D_0c1ebf6c[];
extern char D_0c2881f7;
extern int D_0c29eeb8;
extern long D_0c2a70f8;
extern int D_0c2a70fc;
extern VIB D_0c2a7100;
extern PERI *D_0c2a7108;
extern int D_0c2a7110;
extern int D_0c2a7114;
extern int D_0c2a7118;
extern int D_0c2a711c;
extern int D_0c2a7120;
extern int D_0c2a7124;
extern int D_0c2a7128;
extern int D_0c2a712c;
extern int D_0c2a7130;
extern int D_0c2a7134[18];
extern int D_0c2a717c[18];

PERI *pdGetPeripheral(int port);
int pdVibSetStopTime(int port, char *unit, char *time, int num);
int pdVibStart(int port, VIB *vib, int num);
void syCacheOCWB(void *p, int size);
int nlLocate(int x, int y);
void nlPrintf(char *format, ...);

int ndPuru2Stop(int port);

void nd_Init_Puru2(void)
{
    BYTE1 unit, time;

    unit = D_0c0d19b8;
    time = D_0c0d19b9;
    D_0c2a7100.unit = 1;
    D_0c2a7100.flag = 0;
    D_0c2a7100.power = 0;
    D_0c2a7100.freq = 0;
    D_0c2a7100.inc = 0;
    D_0c2a7110 = 0;
    D_0c2a7114 = 0;
    D_0c2a7118 = 0;
    D_0c2a711c = 0;
    D_0c2a7120 = 0;
    D_0c2a7124 = 0;
    D_0c2a70f8 = 0;
    D_0c2a70fc = 0;
    pdVibSetStopTime(D_0c1ebf6c[0].port, &unit.c, &time.c, 1);
    D_0c2a7128 = 1;
    D_0c2a712c = 0;
    D_0c2a7130 = 0;
}

/* is there a rumble pack in this port? */
int ndPuru2Check(int port)
{
    D_0c2a7108 = pdGetPeripheral(port);
    if (D_0c1ebf6c[0].kind == 2) {
        if (D_0c1ebf6c[0].port == 5) {
            D_0c2a7130 = 1;
            return 1;
        }
    } else {
        if (D_0c1ebf6c[0].port == 2) {
            if (D_0c2a7108->info->type & 0x100) {
                D_0c2a7130 = 0;
                return 1;
            }
        }
    }
    return 0;
}

/* asks for one kind of rumble */
void ndPuru2Start(int port, unsigned int kind, int n)
{
    if ((D_0c1ebf54 == 1 && D_0c1ebf58 == 1) || (D_0c1ebf54 == 3 && D_0c1ebf58 == 1)) {
        if (D_0c2881f7 != 0) {
            if (D_0c29eeb8 != 0) {
                if (kind != 1) return;
            }
            if (kind == 0x10000000 || D_0c2a70fc != 0x10000000) {
                D_0c2a7124 |= kind;
                if (kind == 0x10000000) {
                    D_0c13080c = n;
                } else if (kind == 0x1000000) {
                    D_0c130810 = n;
                } else if (kind == 0x10000) {
                    D_0c130814 = n;
                }
            }
        }
    }
}

/* starts the rumble that was asked for, and stops it when its time is over.
   The first kind calls pdVibStart in both branches: SHC merges the two calls, and the dead jump it leaves
   makes it load the globals used after them at the top of the function. */
void nd_Exec_Puru2(int port)
{
    BYTE1 unit;
    int state;

    unit = D_0c0d19ba;
    state = D_0c2a7128;
    if ((D_0c1ebf54 != 1 || D_0c1ebf58 != 1) && (D_0c1ebf54 != 3 || D_0c1ebf58 != 1)) {
        if (state == 1) {
            ndPuru2Stop(port);
            D_0c2a7124 = 0;
            D_0c2a7128 = 2;
        }
        return;
    }
    if (state != 1) {
        D_0c2a7128 = 1;
    }
    if (D_0c2881f7 == 0) return;
    if (D_0c29eeb8 != 0 && !(D_0c2a7124 & 1)) {
        if (++D_0c2a712c >= 10) goto count;
        ndPuru2Stop(port);
    } else {
        D_0c2a712c = 0;
        if (ndPuru2Check(port) == 0) return;
        if (D_0c2a7124 & 0x10000000) {
            if (D_0c2a7130 == 1) {
                D_0c2a7100 = D_0c13077c[7];
                D_0c2a7100.power = -1 - D_0c13080c;
                if (D_0c2a7100.power < -7) {
                    D_0c2a7100.power = -7;
                }
                pdVibStart(port, &D_0c2a7100, 1);
            } else {
                D_0c2a7100 = D_0c13077c[0];
                D_0c2a7100.power = D_0c13080c;
                pdVibStart(port, &D_0c2a7100, 1);
            }
            D_0c2a70fc = 0x10000000;
            D_0c2a70f8 = D_0c130708;
            D_0c2a7124 = 0;
        } else {
            if (D_0c2a7124 & 0x1000000) {
                if (D_0c2a70fc <= 0x1000000) {
                    if (D_0c2a70f8 != 0) {
                        ndPuru2Stop(port);
                        return;
                    } else {
                        if (D_0c2a7130 == 1) {
                            pdVibStart(port, &D_0c13077c[8], 1);
                        } else {
                            pdVibStart(port, &D_0c13077c[1], 1);
                        }
                    }
                }
                D_0c2a70fc = 0x1000000;
                D_0c2a70f8 = D_0c130708;
                D_0c2a7124 &= 0xfeeeefee;
            } else if (D_0c2a7124 & 0x100000) {
                if (D_0c2a70fc <= 0x100000) {
                    if (D_0c2a70f8 != 0) {
                        ndPuru2Stop(port);
                        return;
                    } else {
                        if (D_0c2a7130 == 1) {
                            pdVibStart(port, &D_0c13077c[9], 1);
                        } else {
                            pdVibStart(port, &D_0c13077c[2], 1);
                        }
                    }
                }
                D_0c2a70fc = 0x100000;
                D_0c2a70f8 = D_0c130708;
                D_0c2a7124 &= 0xffeeefee;
            } else if (D_0c2a7124 & 0x10000) {
                if (D_0c2a70fc <= 0x10000) {
                    if (D_0c2a70f8 != 0) {
                        ndPuru2Stop(port);
                        return;
                    } else {
                        if (D_0c130814 == 0) {
                            if (D_0c2a7130 == 1) {
                                pdVibStart(port, &D_0c13077c[10], 1);
                            } else {
                                pdVibStart(port, &D_0c13077c[3], 1);
                            }
                        } else {
                            if (D_0c2a7130 == 1) {
                                pdVibStart(port, &D_0c13077c[11], 1);
                            } else {
                                pdVibStart(port, &D_0c13077c[4], 1);
                            }
                        }
                    }
                }
                D_0c2a70fc = 0x10000;
                D_0c2a70f8 = D_0c130708;
                D_0c2a7124 &= 0xfffeefee;
            } else if (D_0c2a7124 & 0x1000) {
                if (D_0c2a70fc <= 0x1000) {
                    if (D_0c2a70f8 != 0) {
                        ndPuru2Stop(port);
                        return;
                    } else {
                        if (D_0c2a7130 == 1) {
                            pdVibStart(port, &D_0c13077c[12], 1);
                        } else {
                            pdVibStart(port, &D_0c13077c[5], 1);
                        }
                    }
                }
                D_0c2a70fc = 0x1000;
                D_0c2a70f8 = D_0c130708;
                D_0c2a7124 &= 0xffffefee;
            } else if (D_0c2a7124 & 1) {
                D_0c2a7100.flag = 0x80;
                D_0c2a7100.power = 4;
                D_0c2a7100.freq = 7;
                D_0c2a7100.inc = 1;
                syCacheOCWB(&D_0c2a7100, 128);
                pdVibStart(port, &D_0c2a7100, 1);
                D_0c2a70fc = 1;
                D_0c2a70f8 = 3;
                D_0c2a7124 = 0;
            } else if (D_0c1ebf54 == 1 && D_0c1ebf58 == 1) {
                if (D_0c2a70f8 == 0) {
                    if (D_0c2a7130 != 1) {
                        if (pdVibStart(port, &D_0c13077c[6], 1) == -1) return;
                    }
                    D_0c2a70f8 = 10;
                    D_0c2a70fc = 16;
                }
            }
        }
    }
count:
    if (D_0c2a70f8 > 0) {
        D_0c2a70f8--;
    }
    if (D_0c2a70f8 == 0) {
        ndPuru2Stop(port);
        D_0c2a7124 = 0;
    }
}

int ndPuru2Stop(int port)
{
    int ret;

    if (ndPuru2Check(port) != 0) {
        D_0c2a7100.flag = 0;
        D_0c2a7100.power = 0;
        D_0c2a7100.freq = 0;
        D_0c2a7100.inc = 0;
        ret = pdVibStart(port, &D_0c2a7100, 1);
        if (ret == 0) {
            D_0c2a70fc = 0;
            D_0c2a70f8 = 0;
        } else {
            return ret;
        }
    }
    /* no return here: in Sega's code only the failure path above sets a value */
}

void ndPuru2Reset(int port)
{
    pdGetPeripheral(port);
    if (D_0c1ebf6c[0].port == 2) {
        if (!(D_0c2a7108->info->type & 0x100)) return;
        while (ndPuru2Stop(port) == 0) {
        }
    }
    D_0c2a7124 = 0;
}

void ndInitPeripheralPack(void)
{
    int i;

    for (i = 0; i < 18; i++) {
        D_0c2a7134[i] = 0;
        D_0c2a717c[i] = 0;
    }
}

void ndGetPeripheral(int port)
{
    INT1 p;

    p.n = port;
    D_0c2a7108 = pdGetPeripheral(p.n);
}

/* shows what is plugged in */
void ndPeriCheck(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        ndGetPeripheral(D_0c0d1978[i]);
        if (D_0c2a7108->info->type & D_0c0d19a8[1]) {
            nlLocate(5, i + 40);
            nlPrintf(D_0c0d19bc, D_0c13070c[i], D_0c13074c[1]);
            continue;
        } else if (D_0c2a7108->info->type & D_0c0d19a8[0]) {
            nlLocate(5, i + 40);
            nlPrintf(D_0c0d19bc, D_0c13070c[i], D_0c13074c[0]);
            continue;
        } else {
            nlLocate(5, i + 40);
            nlPrintf(D_0c0d19cc, D_0c13070c[i]);
            continue;
        }
    }
    for (i = 4; i < 12; i++) {
        ndGetPeripheral(D_0c0d1978[i]);
        if (D_0c2a7108->info->type & D_0c0d19a8[2]) {
            nlLocate(5, i + 40);
            nlPrintf(D_0c0d19bc, D_0c13070c[i], D_0c13074c[2]);
            continue;
        } else if (D_0c2a7108->info->type & D_0c0d19a8[3]) {
            nlLocate(5, i + 40);
            nlPrintf(D_0c0d19bc, D_0c13070c[i], D_0c13074c[3]);
            continue;
        } else {
            nlLocate(5, i + 40);
            nlPrintf(D_0c0d19cc, D_0c13070c[i]);
            continue;
        }
    }
}

/* the same as bits, four for each port */
void ndPeriCheck2(unsigned short *pads, unsigned int *slots)
{
    int i;
    int bit;
    unsigned int top = 0x10000000;
    unsigned int mask;

    *pads = 0;
    *slots = 0;
    for (i = 0; i < 4; i++) {
        D_0c2a7108 = pdGetPeripheral(D_0c0d1978[i]);
        bit = 0x1000 >> (i * 4);
        if ((D_0c2a7108->info->type & D_0c0d19a8[1]) || (D_0c2a7108->info->type & D_0c0d19a8[0])) {
            if (D_0c2a7108->info->type & D_0c0d19a8[1]) {
                *pads |= bit << 1;
            } else if (D_0c2a7108->info->type & D_0c0d19a8[0]) {
                *pads |= bit;
            }
        } else {
            nlLocate(5, i + 40);
            nlPrintf(D_0c0d19e4, ((NAMES *)D_0c13073c)->s[i]);
        }
    }
    for (i = 4; i < 12; i++) {
        if (*pads & D_0c13076c[i % 4]) {
            D_0c2a7108 = pdGetPeripheral(D_0c0d1978[i]);
            mask = top >> ((i - 4) * 4);
            if ((D_0c2a7108->info->type & D_0c0d19a8[2]) || (D_0c2a7108->info->type & D_0c0d19a8[3])) {
                if (D_0c2a7108->info->type & D_0c0d19a8[3]) {
                    *slots |= mask << 1;
                } else if (D_0c2a7108->info->type & D_0c0d19a8[2]) {
                    *slots |= mask;
                    if (i < 8) {
                        nlLocate(5, i % 4 + 40);
                        nlPrintf(D_0c0d19f8, D_0c13073c[i % 4]);
                    }
                    continue;
                }
                if (i < 8) {
                    nlLocate(5, i % 4 + 40);
                    nlPrintf(D_0c0d1a0c, D_0c13073c[i % 4]);
                }
            } else {
                if (i < 8) {
                    nlLocate(5, i % 4 + 40);
                    nlPrintf(D_0c0d1a0c, D_0c13073c[i % 4]);
                }
            }
        }
    }
}

/* counts for how many frames each button is held */
void ndCheckButtonFrame(void)
{
    int i;

    for (i = 0; i < 18; i++) {
        if (D_0c2a7108->on != 0) {
            if (D_0c2a7108->on & (1 << i)) {
                if (D_0c2a717c[i] == 0) {
                    D_0c2a7134[i] = 0;
                    D_0c2a717c[i] = 1;
                }
                D_0c2a7134[i]++;
            }
        } else {
            if (D_0c2a717c[i] == 1) {
                D_0c2a717c[i] = 0;
            }
        }
    }
}

int ndGetButtonFrame(int n)
{
    return D_0c2a7134[n];
}

/* the first port with a controller, or -1 */
int ndCurrentPeriCheck(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        ndGetPeripheral(D_0c0d1978[i]);
        if (D_0c2a7108->info->type & 1) {
            return D_0c0d1978[i];
        }
    }
    return -1;
}
