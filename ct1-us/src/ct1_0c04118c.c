/* Partial, not a build unit yet: 0C04118C-0C0427AC, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C04118C-0C0427AC: traffic control: which cars appear where, parked cars, traffic level, technical bonus */
/* codediff.py: 12 of 14 functions 0; open are pcarSpawn 74 (register and stack ties) and trafficSectionControl 527 (Sega recomputes common
 * subexpressions in each block, ours shares them). The others reach those two by bsr, so nothing here links before both are exact. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { int code; unsigned short next[2]; unsigned short prev; } KIND;
typedef struct { VEC *pts; int *num; KIND *kind; } LANE;
typedef struct { int num; int *bits; } STATUS;
typedef struct { VEC pos; int ang; } PARK;                                  /* 16 bytes */
typedef struct { int on, kind, num; VEC pos; float r; int lane; } GROUP;    /* 32 bytes */
typedef struct { char c00[88]; int combo; char c5c[4]; int seg; char c64[20]; VEC pos; char c84[2]; unsigned short angy; } CAR;
typedef struct { CAR *car; VEC pos; int seg; } FOCUS;
typedef struct { int on, start, num; } AREA;
typedef struct { int base, num; } CARKIND;
typedef struct BONUS {
    char c00[20];
    int kind;                   /* 14 */
    int num;                    /* 18 */
    int count;                  /* 1C */
    float f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50, f54;
    int i58;                    /* 58 */
    float f5c;
    int i60, i64;
} BONUS;                        /* 104 bytes */

extern int CourseMode;
extern int MiniGame_No;
extern int D_0c1ebf30;
extern int D_0c1ebf54;
extern CAR D_0c176e4c[];
extern int D_0c177214;
extern VEC D_0c1775c0;
extern struct { int score; } D_0c1ec4d8;             /* score */
extern unsigned char D_0c2881f3;        /* traffic setting */
extern float D_0c29f7d8;                /* distance at which cars appear */
extern int D_0c29f7dc;                  /* cars so far */
extern int D_0c29f7e0;
extern int D_0c29f7e4;
extern VEC *D_0c29f7e8;
extern int D_0c29f7ec;
extern FOCUS D_0c29f7f0;
extern int D_0c29f82c;                  /* traffic level */
extern int D_0c29f830;
extern int D_0c29f834;
extern int D_0c29f838;                  /* which half of the next table is this frame */
extern int D_0c29f83c[2][328][3];       /* near points of each lane, one bit for 15 */
extern STATUS D_0c2a16fc[];
extern GROUP *D_0c2a213c;
extern int D_0c2a2140;
extern PARK *D_0c2a2144;
extern int D_0c2a2148;  /* lowest level, frames, combos to the next level */
extern int D_0c2a214c;
extern int D_0c2a2150;
extern int D_0c2a2154;
extern int D_0c2a2158;
extern int D_0c2a215c;                  /* technical bonus counter */
extern int D_0c2a2168;                  /* cars now */
extern int D_0c2a216c;
extern int D_0c2a2b10;
extern LANE *D_0c2a4350;
extern int D_0c2a4354;                  /* lanes */
extern int D_0c2a4c98;
extern int D_0c0a0fd8[8];
extern int D_0c0a0ff8[8];
extern int D_0c0a1018[8];
extern char D_0c0a1038[];
extern CARKIND D_0c0a1058[];
extern int D_0c0a1080[];
extern VEC D_0c0a35e8;
extern int D_0c0c2b64[];
extern AREA D_0c0c2bac[];
extern int D_0c0c2c84[][8];
extern int D_0c0c2d80[16];
extern PARK D_0c0ee5a8[][20];
extern PARK D_0c0ef9a8[][20];
extern PARK D_0c0f09a8[][20];
extern PARK D_0c0f0d48[][20];
extern GROUP D_0c0f0628[];
extern GROUP D_0c0f0828[];
extern GROUP D_0c0f0968[];
extern GROUP D_0c0f0c28[];
extern int D_0c0e93c8[];
extern int D_0c0ea130[];
extern char *D_0c08cbe8;

int abs(int x);
int extRand(void);
float nlRandom(void);
float nlLength(VEC *a, VEC *b);
void *nlMalloc(int size);
void nlLocate(int x, int y);
void nlPrintf(char *s, ...);
void nlPushMatrix(int m);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void nlRotateAY(int ang);
void nlCalcPoint(VEC *in, VEC *out);
void nlObjPutMvInit(int n);
void nlObjPutSetFadeColorBase(float r, float g, float b);
void nlCloseEvent(BONUS *e);
BONUS *set_event(int size, void (*func)(BONUS *));
void pfSetFont(int font);
void pfColor(int a, int b, int c, int d);
void pfLocate(float x, float y);
void pfSize(float w, float h);
void pfCleanString(void);
void pfAddChar(int c);
void pfAddNumber(int n, int width);
void pfPuts(char *s);
void ResetFadeColor(void);
void Model_Put_Sprite3D(int x, int y, void *obj, SVEC ang, float scale);
void Sound_Request(int no, int a);
void Psg_ChoinIt(int n);
void Put_Combo_Entry(int kind, int num);
void PcarInit(int type, int lane, VEC *pos);
void StopingCarInit(int type, int lane, VEC *pos);
void ParkingCarInit(int type, int group, int lane, VEC *pos, int ang);
void getNearLineIndex(int mode, VEC *pts, int num, int *seg, VEC *pos);
void RailroadAreaCheck(int mode, VEC *pos);
int getGoiToolFlag(int no);
void signalInit(int course, int no);
void CableControlInit(int no);
void trainControlInit(void);

void stopingCarSpawn(int lane, VEC *pos);
int courseStatusGet(int lane, int seg, int side, int num);
void trafficLevelControl(int mode);
void trafficSectionControl(int mode, VEC *pos, float len);
void setTechnicalBonus(int kind, int num);
void technicalBonusExec(BONUS *e);

int courseCarType(int kind)
{
    int r = extRand();
    int no = D_0c0c2c84[kind][r & 7];

    r >>= 4;
    return D_0c0a1058[no].base + r % D_0c0a1058[no].num;
}

int pcarSpawn(int dir, register int lane, register int seg, int dist, int *step, int flag, int *count)
{
    int type, kind, a, b;
    VEC *pts;

    if ((unsigned int)D_0c2a2168 < 100) {
    kind = (D_0c2a4350[lane].kind->code >> 4) & 15;
    type = courseCarType(kind);
    if (type >= 10) *step = (float)*step + 6.4f;
    if (dir != 0) {
        a = seg - 10 > 0 ? seg - 10 : 0;
        b = *step + 10;
    } else {
        a = seg + 10 >= *D_0c2a4350[lane].num - 1 ? *D_0c2a4350[lane].num - 1 : seg + 10;
        b = -10 - *step;
    }
    if (courseStatusGet(lane, a, 0, b) == 0) {
        pts = D_0c2a4350[lane].pts; if (nlLength(&D_0c29f7f0.car->pos, &pts[seg]) < D_0c29f7d8 * 0.5f) return 0; {
        if (*count == 0) *step = dist;
        else (*count)--;
        if (*count == 0 || flag == 0) PcarInit(type, lane, &pts[seg]);
        if (dir != 2 && (*count == 0 || flag == 1) && seg > 4) stopingCarSpawn(lane, &pts[seg]);
        return 1;
        }
    }
    }
    return 0;
}

void stopingCarSpawn(int lane, VEC *pos)
{
    if (D_0c2a4350[lane].kind->code & 0x2000) {
        if (D_0c29f7dc & 24) {
            int type = courseCarType(1);

            StopingCarInit(type, lane, pos);
        }
    }
}

void courseStatusInit(int mode)
{
    int i, j, n;
    int *p;

    if (mode == 0) {
        for (i = 0; i < D_0c2a4354; i++) {
            D_0c2a16fc[i].num = n = (*D_0c2a4350[i].num >> 5) + 1;
            D_0c2a16fc[i].bits = nlMalloc(n * 4);
        }
    }
    for (i = 0; i < D_0c2a4354; i++) {
        if ((p = D_0c2a16fc[i].bits) != 0) {
            n = D_0c2a16fc[i].num;
            for (j = 0; j < n; j++) *p++ = 0;
        } else {
            nlLocate(30, 35);
            nlPrintf(D_0c0a1038, i);
        }
    }
}

void courseStatusEntry(int lane, int seg)
{
    int *p = D_0c2a16fc[lane].bits;
    int word;

    if (p != 0) {
        word = seg >> 5; lane = seg & 31; p[word] |= 1 << lane;
    }
}

int courseStatusGet(int lane, int seg, int side, int num)
{
    register int i, len, word, bit;
    int old, n, shift;
    LANE *l;
    int bits = 0;
    register int *p = D_0c2a16fc[lane].bits;

    n = abs(num);
    shift = n >> 5;
    if (l = D_0c2a4350, num >= 0) {
        len = *l[lane].num;
        for (i = 0; i <= n; i++) {
            word = seg;
            word >>= 5;
            bit = seg & 31;
            if (p[word] & (1 << bit)) {
                word = i;
                if (i != 0) {
                    word = i - 1;
                    word >>= shift;
                    word++;
                }
                bits |= 1 << word;
            }
            if (++seg >= len) {
                old = lane;
                lane = l[old].kind->next[side];
                if (lane == 0) lane = l[old].kind->next[++side & 1];
                len = *l[lane].num;
                seg = 0;
                p = D_0c2a16fc[lane].bits;
                if (p == 0) break;
            }
        }
    } else {
        for (i = 0; i <= n; i++) {
            word = seg >> 5;
            bit = seg & 31;
            if (p[word] & (1 << bit)) {
                word = i;
                if (i != 0) {
                    word = i - 1;
                    word >>= shift;
                    word++;
                }
                bits |= 1 << word;
            }
            if (--seg < 0) {
                old = lane;
                lane = l[old].kind->prev;
                seg = *l[lane].num - 1;
                p = D_0c2a16fc[lane].bits;
                if (p == 0) break;
            }
        }
    }
    return bits;
}

int pointEventGet(int no)
{
    if (D_0c2a213c[no].on == 0) return 0;
    return 1;
}

void parkingControl(int mode, VEC *pos)
{
    int course = D_0c1ebf30 + MiniGame_No;
    int i, j;
    GROUP *g;
    PARK *p;

    if (mode == 0) {
        D_0c2a213c = 0;
        D_0c2a2140 = 0;
        D_0c2a2144 = 0;
        if (course == 0 || course == 17) {
            D_0c2a213c = D_0c0f0628;
            D_0c2a2140 = 16;
            D_0c2a2144 = (PARK *)D_0c0ee5a8;
        } else if (course == 1) {
            D_0c2a213c = D_0c0f0828;
            D_0c2a2140 = 10;
            D_0c2a2144 = (PARK *)D_0c0ef9a8;
        } else if (course == 16) {
            D_0c2a213c = D_0c0f0968;
            D_0c2a2140 = 2;
            D_0c2a2144 = (PARK *)D_0c0f09a8;
        } else if (course == 15) {
            D_0c2a213c = D_0c0f0c28;
            D_0c2a2140 = 9;
            D_0c2a2144 = (PARK *)D_0c0f0d48;
        }
        for (i = 0; i < D_0c2a2140; i++) D_0c2a213c[i].on = 0;
        return;
    }
    if (course == 15) {
        if (pos->y < 35.0f) {
            D_0c2a213c[0].r = D_0c2a213c[1].r = D_0c2a213c[2].r = 500.0f;
            D_0c2a213c[3].r = D_0c2a213c[4].r = D_0c2a213c[5].r = D_0c2a213c[6].r = D_0c2a213c[7].r = D_0c2a213c[8].r = -30.0f - D_0c29f7d8;
        } else if (pos->y < 105.0f) {
            D_0c2a213c[3].r = D_0c2a213c[4].r = D_0c2a213c[5].r = 500.0f;
            D_0c2a213c[0].r = D_0c2a213c[1].r = D_0c2a213c[2].r = D_0c2a213c[6].r = D_0c2a213c[7].r = D_0c2a213c[8].r = -30.0f - D_0c29f7d8;
        } else {
            D_0c2a213c[6].r = D_0c2a213c[7].r = D_0c2a213c[8].r = 500.0f;
            D_0c2a213c[0].r = D_0c2a213c[1].r = D_0c2a213c[2].r = D_0c2a213c[3].r = D_0c2a213c[4].r = D_0c2a213c[5].r = -30.0f - D_0c29f7d8;
        }
    }
    g = D_0c2a213c;
    for (i = 0; i < D_0c2a2140; g++, i++) {
        if (nlLength(pos, &g->pos) < D_0c29f7d8 + g->r + 30.0f) {
            if (g->on == 0) {
                p = &D_0c2a2144[i * 20];
                switch (g->kind) {
                case 4:
                    for (j = 0; j < g->num; p++, j++)
                        if ((extRand() & 7) < 6) ParkingCarInit(courseCarType(3), i, g->lane, &p->pos, p->ang);
                    break;
                case 2:
                    for (j = 0; j < g->num; p++, j++)
                        if ((extRand() & 7) < 6) ParkingCarInit(courseCarType(1), i, g->lane, &p->pos, p->ang);
                    break;
                case 6:
                    for (j = 0; j < g->num; p++, j++) ParkingCarInit(11, i, g->lane, &p->pos, p->ang);
                    break;
                case 5:
                    for (j = 0; j < g->num; p++, j++) ParkingCarInit(0, i, g->lane, &p->pos, p->ang);
                    break;
                case 1:
                    for (j = 0; j < g->num; p++, j++)
                        if ((extRand() & 3) == 0) ParkingCarInit(courseCarType(1), i, g->lane, &p->pos, p->ang);
                    break;
                case 3:
                    for (j = 0; j < g->num; p++, j++) ParkingCarInit(courseCarType(1), i, g->lane, &p->pos, p->ang);
                    break;
                case 7:
                    for (j = 0; j < g->num; p++, j++) {
                        if (i == 0) {
                            if (j < 11) ParkingCarInit(D_0c0a1080[0], i, g->lane, &p->pos, p->ang | 0x80000000);
                            else ParkingCarInit(D_0c0a1080[0] + 1, i, g->lane, &p->pos, p->ang | 0x80000000);
                        } else if (i == 1) {
                            if (j < 7) ParkingCarInit(D_0c0a1080[0] + 1, i, g->lane, &p->pos, p->ang | 0x80000000);
                            else ParkingCarInit(D_0c0a1080[0] + 2, i, g->lane, &p->pos, p->ang | 0x80000000);
                        }
                    }
                    break;
                }
            }
            g->on = 1;
        } else {
            g->on = 0;
        }
    }
}

void trafficControl(int mode)
{
    VEC v;
    int course;
    int *t;

    if (!mode) {
        D_0c29f7dc = 0; D_0c29f7e4 = D_0c29f7e0 = 0;
        D_0c2a216c = 4;
        D_0c29f834 = 0;
        if (D_0c1ebf54 == 1 && D_0c2a2b10 == 0) D_0c29f7d8 = 1200;
        else D_0c29f7d8 = 1700;
        D_0c29f7f0.car = D_0c176e4c;
        D_0c29f7f0.pos = D_0c176e4c[0].pos;
        D_0c29f7f0.seg = 0;
        D_0c29f7f0.car->seg = 0;
        D_0c29f7e8 = D_0c2a4350[D_0c0c2b64[D_0c1ebf30 + MiniGame_No]].pts;
        D_0c29f7ec = *D_0c2a4350[D_0c0c2b64[D_0c1ebf30 + MiniGame_No]].num;
        getNearLineIndex(0, D_0c29f7e8, D_0c29f7ec, &D_0c29f7f0.car->seg, &D_0c29f7f0.car->pos);
        trafficLevelControl(0);
        trafficSectionControl(0, 0, 0.0f);
        parkingControl(0, &D_0c29f7f0.pos);
        nlObjPutMvInit(80);
        RailroadAreaCheck(0, 0);
        return;
    }
    if (D_0c1ebf54 == 1 && D_0c2a2b10 == 0) {
        if (D_0c177214 == 0) D_0c29f7d8 = 1100.0f;
        else D_0c29f7d8 = 900.0f;
    } else D_0c29f7d8 = 1700.0f;
    if (D_0c29f834 != 0) D_0c29f834--;
    if (D_0c2a4c98 != 2) trafficLevelControl(1);
    if (getGoiToolFlag(2) == 1) {
        if (D_0c2a4c98 != 2) trafficSectionControl(1, &D_0c29f7f0.pos, D_0c29f7d8);
    }
    parkingControl(1, &D_0c29f7f0.pos);
    RailroadAreaCheck(1, &D_0c1775c0);
    D_0c29f7f0.seg = D_0c29f7f0.car->seg;
    v = D_0c0a35e8;
    if (D_0c1ebf54 == 1 && D_0c2a2b10 == 0) v.z = D_0c29f7d8 + -600.0f;
    nlPushMatrix(0);
    nlTranslateV(&D_0c29f7f0.car->pos);
    nlRotateAY(D_0c29f7f0.car->angy);
    nlCalcPoint(&v, &D_0c29f7f0.pos);
    nlPopMatrix(1);
}

void TrafficLevelChange(int n)
{
    if (D_0c2a2154 > 0) {
        D_0c29f82c += n;
        if (D_0c29f82c > 23) D_0c29f82c = 23;
        else if (D_0c29f82c < D_0c2a2148) D_0c29f82c = D_0c2a2148;
        D_0c2a2154 = -180;
    }
}

void trafficLevelControl(int mode)
{
    int n;

    if (mode == 0) {
        if (D_0c1ebf54 == 1 && D_0c1ebf30 <= 1) n = D_0c2881f3 % 8;
        else n = 3;
        D_0c29f82c = D_0c2a2148 = D_0c0a0fd8[n];
        D_0c29f830 = 0;
        D_0c2a214c = D_0c0a0ff8[n];
        D_0c2a2150 = D_0c0a1018[n];
        D_0c2a2154 = 0;
        D_0c2a2158 = 0;
        return;
    }
    D_0c2a2154++;
    if (D_0c2a2154 > D_0c2a214c) {
        D_0c2a2154 = 0;
        if (D_0c29f82c < 23) D_0c29f82c++;
    }
    if (D_0c29f7f0.car->combo == 1) {
        D_0c2a2158++;
        if (D_0c2a2158 > D_0c2a2150) {
            D_0c29f830++;
            D_0c2a2158 = 0;
            if (D_0c29f82c < 23) D_0c29f82c++;
        }
    } else {
        if ((D_0c29f82c -= D_0c29f830) < D_0c2a2148) D_0c29f82c = D_0c2a2148;
        D_0c29f830 = 0;
        D_0c2a2158 = 0;
        setTechnicalBonus(-1, 0);
    }
}

void trafficSectionControl(int mode, VEC *pos, float len)
{
    register int i, j, bit, pt, num, n;
    int start, end, course, dens, last, lane, word, mask, k;
    int step, flag, count;
    register int *p;
    int (*now)[3];
    register VEC *pts;

    course = D_0c1ebf30 + MiniGame_No;
    if (D_0c0c2bac[course].on == 1) {
        start = D_0c0c2bac[course].start;
        end = start + D_0c0c2bac[course].num;
    } else {
        start = end = 0;
    }
    if (mode == 0) {
        for (i = start; i < end; i++) {
            D_0c29f838 = 0;
            p = D_0c29f83c[D_0c29f838][i];
            for (j = 3; j != 0; j--) *p++ = 0;
        }
        setTechnicalBonus(-1, 0);
        course = D_0c1ebf30 + MiniGame_No;
        if (course == 0 || course == 17) {
            for (i = 0, n = 34; i < n; i++) signalInit(0, i);
        } else if (course == 1) {
            for (i = 0, n = 44; i < n; i++) signalInit(1, i);
        }
        if (course == 0 || course == 17) CableControlInit(0);
        if (course == 1) trainControlInit();
        return;
    }
    D_0c29f838++;
    D_0c29f838 &= 1;
    for (i = start; i < end; i++) {
        p = D_0c29f83c[D_0c29f838][i];
        for (j = 3; j != 0; j--) *p++ = 0;
        pts = D_0c2a4350[i].pts;
        num = *D_0c2a4350[i].num;
        pt = 0;
        bit = 0;
        j = 0;
        p = &D_0c29f83c[D_0c29f838][i][j];
        while (j < 3) {
            if (nlLength(pos, &pts[pt]) < len) *p |= 1 << bit;
            pt += 15;
            if (pt >= num) break;
            bit++;
            if (bit >= 32) {
                p++;
                j++;
                bit = 0;
            }
        }
    }
    for (i = start; i < end; i++) {
        pts = D_0c2a4350[i].pts;
        num = *D_0c2a4350[i].num;
        dens = D_0c0c2d80[(D_0c2a4350[i].kind->code >> 8) & 15];
        if (dens > 8) {
            dens -= D_0c29f82c;
            dens = dens >= 8 ? dens : 8;
        }
        if (D_0c2a4350[i].kind->code & 0x1000) dens <<= 1;
        pt = 0;
        bit = 0;
        j = 0;
        now = D_0c29f83c[D_0c29f838];
        while (j < 3) {
            if (now[i][j] & (1 << bit)) {
                if (bit != 0) {
                    lane = i;
                    word = j;
                    last = bit - 1;
                } else if (j != 0) {
                    lane = i;
                    word = j - 1;
                    last = 31;
                } else {
                    lane = D_0c2a4350[i].kind->prev;
                    n = *D_0c2a4350[lane].num;
                    word = (n / 15) >> 5;
                    last = ((n - 1) / 15) & 31;
                }
                mask = 1 << last;
                if (!(D_0c29f83c[(D_0c29f838 + 1) & 1][i][j] & (1 << bit))) {
                    if (!(now[lane][word] & mask)) {
                        n = 14;
                        if (pt + n >= num) n -= n - num + pt + 1;
                        if (extRand() & 15) {
                            step = dens;
                            count = 0;
                        } else {
                            step = 3;
                            count = extRand() % 3;
                        }
                        flag = extRand() & 1;
                        for (; n >= 0; n--) {
                            if (n + pt < num - step) {
                                if (pcarSpawn(1, i, n + pt, dens, &step, flag, &count) == 0) continue;
                            }
                            n -= step;
                        }
                    } else {
                        n = 14;
                        if (pt - n <= 0) n -= n - pt + 1;
                        if (extRand() & 15) {
                            step = dens;
                            count = 0;
                        } else {
                            step = 3;
                            count = extRand() % 3;
                        }
                        flag = extRand() & 1;
                        for (; n >= 0; n--) {
                            if (pt - n < num - step) {
                                if (pcarSpawn(0, i, pt - n, dens, &step, flag, &count) == 0) continue;
                            }
                            n -= step;
                        }
                    }
                } else if (!(now[lane][word] & mask)) {
                    step = dens;
                    count = 0;
                    pcarSpawn(2, i, pt, dens, &step, 0, &count);
                }
            }
            pt += 15;
            if (pt >= num) break;
            bit++;
            if (bit >= 32) {
                j++;
                bit = 0;
            }
        }
    }
}

void setTechnicalBonus(int kind, int num)
{
    BONUS *e;
    int mode;

    if (kind == -1) {
        D_0c2a215c = 0;
        return;
    }
    D_0c2a215c++;
    if (D_0c1ebf54 != 1) return;
    if (D_0c2a2b10 == 1) return;
    if (num == 0) return;
    if (num > 4) num = 4;
    mode = CourseMode;
    if (mode != 2 || (mode == 2 && ((kind == 0 && MiniGame_No == 12) || (kind == 1 && MiniGame_No == 14) || (kind == 2 && (MiniGame_No == 4 || MiniGame_No == 14))))) {
        e = set_event(sizeof(BONUS), technicalBonusExec);
        if (e == 0) return;
        e->kind = kind;
        e->num = num;
        e->count = D_0c2a215c;
        e->f20 = 0.0f;
        e->f24 = 12.0f;
        e->f28 = nlRandom() * 1.0f + 5.0f;
        e->f2c = 0.75f;
        e->f34 = 320.0f;
        e->f38 = 240.0f;
        e->f3c = 30.0f;
        e->f40 = 1.0f;
        e->f44 = 1.0f;
        e->f48 = 0.0f;
        e->f4c = 0.0f;
        e->f50 = 1.0f;
        e->f54 = 1.0f;
        e->i58 = 0;
        e->i64 = 10250;
        e->f5c = 0.5f;
        e->i60 = 2;
        Sound_Request(0x105a9, 1);
        Put_Combo_Entry(e->kind, e->count);
    }
    Psg_ChoinIt(num - 1);
}

void technicalBonusExec(BONUS *e)
{
    int score = e->num * e->count * 25;
    SVEC ang;
    int n, r;
    float x;

    if (e->f24 < 0.0f && e->f38 > 100.0f) {
        D_0c1ec4d8.score += score;
        nlCloseEvent(e);
    } else {
        e->f24 -= 0.5f;
        e->f20 = e->f28;
        e->f34 += e->f20;
        e->f38 -= e->f24;
        ang.x = ang.y = ang.z = 0;
        r = (int)(e->f24 * e->f24) << 11;
        ang.y = r;
        e->f2c += 0.025f;
        if (e->num <= 1) nlObjPutSetFadeColorBase(1.0f, 0.7f, 0.3f);
        else if (e->num == 2) nlObjPutSetFadeColorBase(0.9f, 0.9f, 0.9f);
        else if (e->num >= 3) nlObjPutSetFadeColorBase(1.0f, 1.0f, 0.5f);
        nlPushMatrix(0);
        if (e->num < 4) x = e->f34;
        else x = e->f34 - e->f2c * 12.0f;
        Model_Put_Sprite3D((int)x, (int)e->f38, D_0c0e93c8, ang, e->f2c);
        ang.y = 0;
        Model_Put_Sprite3D((int)x, (int)e->f38, D_0c0ea130, ang, e->f2c);
        nlPopMatrix(1);
        ResetFadeColor();
        ResetFadeColor();
        pfSetFont(0);
        pfColor(0xffffff00, 0xffffff00, 0xffffff00, 0xffffff00);
        pfLocate(320.0f, (e->f38 + -140.0f) * 0.5f + 140.0f);
        pfSize(1.5f, 1.5f);
        n = score / 100;
        pfCleanString();
        pfAddChar('$');
        pfAddNumber(n, 0);
        pfAddChar('.');
        pfPuts(D_0c08cbe8);
        pfSize(1.2f, 1.2f);
        n = score % 100;
        pfCleanString();
        pfAddNumber(n, 2);
        pfPuts(D_0c08cbe8);
    }
}
