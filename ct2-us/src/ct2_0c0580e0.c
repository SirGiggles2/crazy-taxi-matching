/* @unit 0C0580E0-0C0581EC -macsave=1 +res00 */
/* Rumble pack setup and detection from CT1 US 0C05E0C0.
 * Globals from the CT2 US pool at 0C0581A4-0C0581EC. */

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
typedef struct { int i0; int push; char pad08[35]; unsigned char kind; unsigned char port; } PAD;

extern BYTE1 D_0c10c18c;
extern BYTE1 D_0c10c18d;
extern PAD D_0c1ea858[];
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

PERI *pdGetPeripheral(int port);
int pdVibSetStopTime(int port, char *unit, char *time, int num);

void FUN_0c0579e0(void)
{
    BYTE1 unit, time;

    unit = D_0c10c18c;
    time = D_0c10c18d;
    D_0c2b1514.unit = 1;
    D_0c2b1514.flag = 0;
    D_0c2b1514.power = 0;
    D_0c2b1514.freq = 0;
    D_0c2b1514.inc = 0;
    D_0c2b1524 = 0;
    D_0c2b1528 = 0;
    D_0c2b152c = 0;
    D_0c2b1530 = 0;
    D_0c2b1534 = 0;
    D_0c2b1538 = 0;
    D_0c2b150c = 0;
    D_0c2b1510 = 0;
    pdVibSetStopTime(D_0c1ea858[0].port, &unit.c, &time.c, 1);
    D_0c2b153c = 1;
    D_0c2b1540 = 0;
    D_0c2b1544 = 0;
}

/* is there a rumble pack in this port? */
int ndPuru2Check(int port)
{
    D_0c2b151c = pdGetPeripheral(port);
    if (D_0c1ea858[0].kind == 2) {
        if (D_0c1ea858[0].port == 5) {
            D_0c2b1544 = 1;
            return 1;
        }
    } else {
        if (D_0c1ea858[0].port == 2) {
            if (D_0c2b151c->info->type & 0x100) {
                D_0c2b1544 = 0;
                return 1;
            }
        }
    }
    return 0;
}
