/* @unit 0C046280-0C0465B8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C046280-0C0465B8: a cable car follows its line, slows down for stops and traffic, rings its bell
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/gen_lb.c (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC *point; int *num; unsigned short *status; } LINE;
typedef struct {
    int i0[11];
    float dist;                     /* 2C */
    int i30[2];
    int hit;                        /* 38 */
    int i3c[17];
    int line;                       /* 80 */
    int flag;                       /* 84 */
    int mode;                       /* 88 */
    VEC pos;                        /* 8C */
    int i98[10];
    int steer;                      /* C0 */
    float accel, brake;             /* C4, C8 */
    float speed;                    /* CC */
    float power;                    /* D0 */
    int index;                      /* D4 */
    int id8[2];
    VEC way;                        /* E0 */
} CAR;
extern LINE *D_0c2a4350;
extern int D_0c2a2b04;              /* time of day */
extern float D_0c0c2d64[];          /* speed limits */
extern int D_0c1ec050;
extern int D_0c0a2608[];            /* bells */
int getNearLineIndex(int a, VEC *point, int num, int *index, VEC *pos);
int courseStatusGet(int line, int index, int a, int n);
int getSteering(CAR *c, int *work);
void Sound_Request(int no, int a);

void cableCarDrive(CAR *c)
{
    int work[4];
    VEC *point, *next;
    int num, s, i, n;
    float spd, d;               /* 0.46296302 is 100 km/h, 0.32407412 is 70, 0.13888892 is 30, 0.23148151 is 50 */

    point = D_0c2a4350[c->line].point;
    num = *D_0c2a4350[c->line].num;
    getNearLineIndex(1, point, num, &c->index, &c->pos);
    i = c->index + 2;
    c->way.x += 0.2f * ((point + i)->x - c->way.x);
    c->way.y += 0.2f * ((point + i)->y - c->way.y);
    c->way.z += 0.2f * ((point + i)->z - c->way.z);
    c->mode = 0;
    if (c->index >= num - 3) {
        c->mode = 4;
        if ((c->line == 288 && (D_0c2a2b04 & 0xf0) == 0x60) || (c->line == 289 && (D_0c2a2b04 & 0xf) == 6)) {
            c->line = D_0c2a4350[c->line].status[2];
            c->index = 0;
            n = *D_0c2a4350[c->line].num;
            next = D_0c2a4350[c->line].point;
            getNearLineIndex(1, next, n, &c->index, &c->pos);
            c->way = next[c->index + 2];
        }
    } else if (c->index > num - 8) {
        c->mode = 2;
    } else if (c->hit & 0x5fff) {
        c->mode = 5;
    } else {
        s = courseStatusGet(c->line, c->index, 0, 10) >> 1;
        if (s & 31) c->mode = 4;
        else if (s) c->mode = 3;
    }
    c->steer += getSteering(c, work);
    spd = D_0c0c2d64[*(int *)D_0c2a4350[c->line].status & 15];
    switch (c->mode) {
    case 0:
        break;
    case 5:
    case 4:
        spd = 0.0f;
        break;
    case 3:
        spd = 0.13888892f;
        break;
    case 2:
        spd = 0.32407412f;
        break;
    case 1:
        spd = 0.46296302f;
        break;
    }
    c->brake = 0.0f;
    d = _builtin_fabsf(spd - c->speed);
    if (spd == 0.0f) {
        c->accel = 0.0f;
        c->brake = c->power;
    } else {
        if (c->speed <= spd) {
            if (c->power * 2.0f > c->accel) {
                c->accel += 0.001f > c->power * 0.03f ? c->power * 0.03f : 0.001f;
            }
        } else if (d < 0.23148151f) {
            c->accel *= 0.5f;
        } else {
            c->accel = 0.0f;
            if (d > 0.46296302f) c->brake = c->power * 0.5f;
        }
        if (c->accel > c->power * 2.0f) c->accel = c->power;
    }
    if (c->dist < 800.0f && (D_0c1ec050 & 127) == 0) {
        Sound_Request(D_0c0a2608[(D_0c1ec050 & 0x180) >> 7], 2);
    }
}
