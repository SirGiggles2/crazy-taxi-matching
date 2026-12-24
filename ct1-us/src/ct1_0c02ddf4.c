/* @unit 0C02DDF4-0C02E722 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02DDF4-0C02E722: the course pieces: 288 blocks of 8 KB, which piece sits where, loading pieces from the disc as the car comes near
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int w; } ADXF;
typedef struct {
    unsigned char state;        /* 00: 0 free, 1 wanted, 2 to open, 3 reading, 4 ready */
    int no;                     /* 04: file number of the piece, -1 none */
    int len;                    /* 08: blocks that follow and belong to the piece */
    int age;                    /* 0C */
    int used;                   /* 10 */
    int buf;                    /* 14 */
} BLOCK;
typedef struct {
    float r;                    /* 00 */
    VEC pos;                    /* 04 */
    int blocks;                 /* 10 */
} PIECE;
typedef struct { char c0[56]; int push; } PAD;

extern BLOCK D_0c26a2fc[289];
extern ADXF *D_0c26a2f8;
extern int D_0c26be14, D_0c26be18, D_0c0e91cc, D_0c0e91c8;
extern int *D_0c26be1c, *D_0c26be20;
extern PIECE *D_0c1ec520, *D_0c1ec524;
extern int D_0c26be24, D_0c26be28;
extern int D_0c1ebf28, CourseMode, MiniGame_No, D_0c17720c;
extern int D_0c0c71bc[], *D_0c1231f0;
extern PAD D_0c1ebf6c;
extern float D_0c0e91d0;
extern char D_0c08c9e0[], D_0c08c9e8[], D_0c08c9ec[], D_0c08c9f4[];
ADXF *ADXF_OpenAfs(int part, int no);
int ADXF_GetFsizeSct(ADXF *f);
int ADXF_ReadNw32(ADXF *f, int sectors, int to);
int ADXF_GetStat(ADXF *f);
void ADXF_Close(ADXF *f);
void nlSetCommonTextureOffset(int no);
void D_0c079a00(int obj, int tex);
void nlObjPutFreeTextureOnce(int obj);
void nlObjPutUseViewMatrix(int obj);
void frameFlip(void);
float nlLength(VEC *a, VEC *b);
void nlLocate(int x, int y);
void nlPrintColor(int color);
void nlPrintf(char *fmt, ...);
void gdc_CourseBlockReadNext(void);

void gdc_CourseBlockInit(void)
{
    BLOCK *p = D_0c26a2fc;
    int i;

    for (i = 0; i < 288; i++) {
        p->len = 0;
        p->no = -1;
        p->age = 1000;
        p->state = 0;
        p->used = 0;
        p->buf = 0xc640000 + 0x2000 * i;
        p++;
    }
    p->state = 4;
    p->len = 0;
    p->age = 0;
    p->no = -1;
    p->used = 0;
    p->buf = 0xc640000;
}

int gdc_CourseBlockFind(int need)
{
    BLOCK *p = D_0c26a2fc;
    int i, start, old, best, len, n, age;

    old = 0;
    start = best = -1;
    i = 0;
    for (; i <= 288; i++) {
        if (p->state == 0 && len <= need) {
            if (start == -1) {
                len = p->len + 1;
                age = p->age;
                start = i;
                n = 1;
            } else {
                len += p->len + 1;
                age += p->age;
                n++;
            }
            i += p->len;
            p += p->len + 1;
        } else {
            if (start != -1) {
                if (len >= need) {
                    age = age / n;
                    if (best == -1) {
                        best = start;
                        old = age;
                    } else if (age > old) {
                        best = start;
                        old = age;
                    }
                }
                start = -1;
                len = 0;
            }
            if (p->state != 0) {
                i += p->len;
                p += p->len + 1;
            } else {
                i--;
            }
        }
    }
    return best;
}

void gdc_CourseBlockReset(void)
{
    D_0c26be14 = -1;
    D_0c26be18 = 0;
    D_0c0e91cc = 0;
    gdc_CourseBlockInit();
}

void gdc_CourseBlockReadNext(void)
{
    BLOCK *p = D_0c26a2fc;
    int i, age = 0, sct;
    ADXF *f;

    for (i = 0; i < 288; i++) {
        if (p->state == 1 && age < p->age) {
            D_0c26be14 = i;
            age = p->age;
        }
        i += p->len;
        p += p->len + 1;
    }
    if (D_0c26be14 != -1) {
        D_0c26be18 = 1;
        D_0c26a2fc[D_0c26be14].state = 2;
        p = &D_0c26a2fc[D_0c26be14];
        D_0c26a2f8 = ADXF_OpenAfs(0, p->no);
        if ((f = D_0c26a2f8) == 0) {
        } else {
            sct = ADXF_GetFsizeSct(D_0c26a2f8);
            ADXF_ReadNw32(D_0c26a2f8, sct, p->buf);
            p->state = 3;
        }
    } else {
        D_0c26be18 = 0;
    }
}

void gdc_CourseLoadExec(void)
{
    BLOCK *p = D_0c26a2fc, *b;
    int i, age = 0, stat, sct;

    for (i = 0; i < 288; i++) {
        if (p->used <= 0) {
            if (p->state == 4) p->state = 0;
            p->age++;
        }
        if (p->state == 1) {
            p->age++;
            if (D_0c26be18 != 1 && age < p->age) {
                D_0c26be14 = i;
                age = p->age;
            }
        }
        p->used = 0;
        i += p->len;
        p += p->len + 1;
    }
    if (D_0c26be18 != 1) {
        if (D_0c26be14 != -1) {
            D_0c26be18 = 1;
            D_0c26a2fc[D_0c26be14].state = 2;
        } else {
            D_0c26be18 = 0;
        }
    }
    if (D_0c26be18 == 1) {
        b = &D_0c26a2fc[D_0c26be14];
        switch (b->state) {
        case 2:
            D_0c26a2f8 = ADXF_OpenAfs(0, b->no);
            if (D_0c26a2f8 == 0) return;
            sct = ADXF_GetFsizeSct(D_0c26a2f8);
            ADXF_ReadNw32(D_0c26a2f8, sct, b->buf);
            b->state = 3;
        case 3:
            stat = ADXF_GetStat(D_0c26a2f8);
            if (stat == 3) {
                D_0c0e91cc = 0;
                b->state = 4;
                b->age = 0;
                D_0c26be18 = 2;
                ADXF_Close(D_0c26a2f8);
                nlSetCommonTextureOffset(2000);
                D_0c079a00(b->buf, D_0c0e91c8);
                nlObjPutFreeTextureOnce(b->buf);
                nlSetCommonTextureOffset(0);
                D_0c26be14 = -1;
                gdc_CourseBlockReadNext();
            } else if (stat == 4) {
                ADXF_Close(D_0c26a2f8);
                b->state = 2;
                D_0c0e91cc++;
                if (D_0c0e91cc > 10) D_0c1ebf28++;
            }
            break;
        }
    }
}

void gdc_CoursePut(int no, int small, float dist)
{
    BLOCK *p;
    int i, id, n;
    float f;

    if (small == 0) {
        id = D_0c26be1c[no];
        n = D_0c1ec520[no].blocks;
    } else {
        id = D_0c26be20[no];
        n = D_0c1ec524[no].blocks;
    }
    p = D_0c26a2fc;
    for (i = 0; i < 288; i++) {
        if (p->no == id) {
            if (p->state == 4) {
                nlObjPutUseViewMatrix(p->buf);
            } else if (p->state == 0) {
                nlObjPutUseViewMatrix(p->buf);
                p->state = 4;
                p->age = 0;
            }
            p->used++;
            return;
        }
        i += p->len;
        p += p->len + 1;
    }
    i = gdc_CourseBlockFind(n);
    if (i == -1) return;
    p = &D_0c26a2fc[i];
    p->state = 1;
    p->no = id;
    f = 120.0f - dist * 0.4f;
    if (f < 0.0f) f = 0.0f;
    p->age = f + 90.0f;
    p->used++;
    p->len = n - 1;
    if (n > 1) {
        p++;
        for (i = 1; i < n; i++) {
            p->state = 0;
            p->age = 1000;
            p->used = 0;
            p->len = 0;
            p->no = -1;
            p++;
        }
    }
}

void gdc_CourseReq(int no, int small, float dist)
{
    BLOCK *p;
    int i, id, n;
    float f;

    if (small == 0) {
        id = D_0c26be1c[no];
        n = D_0c1ec520[no].blocks;
    } else {
        id = D_0c26be20[no];
        n = D_0c1ec524[no].blocks;
    }
    p = D_0c26a2fc;
    for (i = 0; i < 288; i++) {
        if (p->no == id) {
            if (p->state == 0) {
                p->state = 4;
                f = 90.0f - dist * 0.2f;
                if (f < 0.0f) f = 0.0f;
                p->age = f;
            }
            p->used++;
            return;
        }
        i += p->len;
        p += p->len + 1;
    }
    i = gdc_CourseBlockFind(n);
    if (i == -1) return;
    p = &D_0c26a2fc[i];
    p->state = 1;
    p->no = id;
    p->age = 0;
    p->used++;
    p->len = n - 1;
    if (n > 1) {
        p++;
        for (i = 1; i < n; i++) {
            p->state = 0;
            p->age = 1000;
            p->used = 0;
            p->len = 0;
            p->no = -1;
            p++;
        }
    }
}

void gdc_CourseLoadWait(void)
{
    gdc_CourseLoadExec();
    frameFlip();
    while (D_0c26be18 != 0) {
        gdc_CourseLoadExec();
        frameFlip();
    }
}

void gdc_CoursePointLoadReq(VEC pos, float dist)
{
    PIECE *c;
    VEC v;
    int i;
    float len;

    pos.y = 0.0f;
    c = D_0c1ec520;
    for (i = 0; i < D_0c26be24; i++) {
        v = c->pos;
        v.y = 0.0f;
        len = nlLength(&v, &pos);
        if (c->r + dist > len) gdc_CourseReq(i, 0, len);
        c++;
    }
    c = D_0c1ec524;
    for (i = 0; i < D_0c26be28; i++) {
        v = c->pos;
        v.y = 0.0f;
        len = nlLength(&v, &pos);
        if (c->r + dist > len) gdc_CourseReq(i, 1, len);
        c++;
    }
}

void gdc_CoursePointChk(VEC pos)
{
    PIECE *c;
    VEC v;
    int i;
    float len;

    pos.y = 0.0f;
    c = D_0c1ec520;
    if (D_0c1ebf6c.push & 16) D_0c0e91d0 += 10.0f;
    if (D_0c1ebf6c.push & 32) D_0c0e91d0 -= 10.0f;
    nlLocate(1, 40);
    nlPrintColor(0xffff0000);
    nlPrintf(D_0c08c9e0, D_0c0e91d0);
    nlPrintf(D_0c08c9e8);
    for (i = 0; i < D_0c26be24; i++) {
        v = c->pos;
        v.y = 0.0f;
        len = nlLength(&v, &pos);
        if (c->r + D_0c0e91d0 > len) nlPrintf(D_0c08c9ec, i);
        c++;
    }
    nlPrintf(D_0c08c9f4);
    c = D_0c1ec524;
    for (i = 0; i < D_0c26be28; i++) {
        v = c->pos;
        v.y = 0.0f;
        len = nlLength(&v, &pos);
        if (c->r + D_0c0e91d0 > len) nlPrintf(D_0c08c9ec, i);
        c++;
    }
    nlPrintColor(-1);
}

void gdc_CourseStartLoadReq(void)
{
    VEC at;
    int i;
    float zero;

    switch (CourseMode) {
    case 0:
        at.x = 375.0f;
        at.y = 1504.0f;
        at.z = 1696.0f;
        gdc_CoursePointLoadReq(at, 2000.0f);
        break;
    case 1:
        if (D_0c17720c != 1) {
            at.x = 288.46f;
            at.y = 2304.12f;
            at.z = 4535.49f;
        } else {
            at.x = -1087.71f;
            at.y = 102.08f;
            at.z = -6556.46f;
        }
        gdc_CoursePointLoadReq(at, 1700.0f);
        break;
    case 2:
        i = D_0c0c71bc[MiniGame_No];
        zero = 0.0f;
        for (; i < D_0c1231f0[MiniGame_No] + D_0c0c71bc[MiniGame_No]; i++) gdc_CourseReq(i, 0, zero);
        break;
    }
}
