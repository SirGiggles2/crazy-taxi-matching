/* @unit 0C05E0C0-0C05E1D0 -extra=a=400 -round=zero +r01 */
/* The rumble pack (Puru Puru Pack): set-up and check. The rest of the file is in ct1_0c05e1d0.c. */

typedef struct { int type; } PERINFO;
typedef struct { char c; } BYTE1;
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

extern BYTE1 D_0c0d19b8;
extern BYTE1 D_0c0d19b9;
extern PAD D_0c1ebf6c[];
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

PERI *pdGetPeripheral(int port);
int pdVibSetStopTime(int port, char *unit, char *time, int num);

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
