/* @unit 0C0460C4-0C046280 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0460C4-0C046280: fog and noise near the railroad
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int from, to; } RANGE;
typedef struct { int line; RANGE *range; int num; } AREA;
typedef struct { int point; int *num; int i8; } LINE;
typedef struct { int i0[25]; int block; int i68[5]; float height; } CAR;
extern int D_0c2a2b00;              /* fog state */
extern int D_0c2a2b0c;              /* near the railroad */
extern struct { int on; int i4[2]; } D_0c0f1898[4];
extern AREA D_0c0a266c[2];
extern LINE *D_0c2a4350;
extern int D_0c1ebf2c;              /* course */
extern CAR *D_0c29f7f0;
extern int D_0c0a2618[];            /* bit for each block */
float getNearLineIndex(int n, int point, int num, int *index, void *pos);
void Start_Fog(int no);

void RailroadAreaCheck(int on, void *pos)
{
    int i, j, state, area, line, index, n, bit;
    RANGE *r;

    if (on == 0) {
        D_0c2a2b00 = 0;
        D_0c2a2b0c = 0;
        for (i = 0; i < 4; i++) {
            D_0c0f1898[i].on = 0;
        }
        return;
    }
    if (D_0c1ebf2c != 1) return;
    if (D_0c2a2b00 == 1) D_0c2a2b00 = 0;
    else if (D_0c2a2b00 == 2) D_0c2a2b00 = 3;
    state = 0;
    area = -1;
    for (i = 0; i < sizeof(D_0c0a266c) / sizeof(D_0c0a266c[0]); i++) {
        line = D_0c0a266c[i].line;
        index = 0;
        if (getNearLineIndex(0, D_0c2a4350[line].point, *D_0c2a4350[line].num, &index, pos) < 100.0f) {
            int *num;

            r = D_0c0a266c[i].range;
            j = 0;
            num = &D_0c0a266c[i].num;
            for (; j < *num; r++, j++) {
                if (index >= r->from && index <= r->to) {
                    state = 3;
                    area = i;
                }
            }
        }
    }
    if (state != D_0c2a2b00) {
        if (state == 3) {
            D_0c2a2b00 = 2;
        } else {
            D_0c2a2b00 = 1;
        }
    }
    if (D_0c2a2b00 == 2) {
        if (area == 0) Start_Fog(2);
        else if (area == 1) Start_Fog(1);
    } else if (D_0c2a2b00 == 1) {
        Start_Fog(0);
    }
    n = D_0c29f7f0->block >> 5;
    bit = D_0c29f7f0->block & 31;
    if ((D_0c0a2618[n] & (1 << bit)) && D_0c29f7f0->height < 2000.0f) {
        D_0c2a2b0c = 1;
    } else {
        D_0c2a2b0c = 0;
    }
}
