/* @unit 0C05AAF8-0C05BAD4 -macsave=1 +res00 +asmfunc=FUN_0c05ac3a */
/* Not solved: FUN_0c05ac3a (7 instructions off): the build keeps Sega's instructions. */
/* Crazy Taxi 2 US 0C05AAF8-0C05BAD4: a camera that circles the car and keeps out of the walls, and the
   memory for the people models: a stack of 28 loaded model files, each with its objects, its textures and its place in
   texture memory, and the tables of pointers to the parts of a person, which are filled in after a load. */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC pos; VEC n; float t; int kind; } RESULT;     /* t: part of the move, or the height */

typedef struct {
    char p0[0x7C];
    VEC pos;                    /* 7C */
    char p88[0x70];
    short yaw;                  /* F8 */
    char pFA[0x66];
    float speed;                /* 160 */
    char p164[0x38];
    short w19c;                 /* 19C: how much it turns */
} CAR;

typedef struct { int w0, w4, attr, name; } TEX;     /* the last one has attr -1 */

typedef struct {                /* one loaded file */
    int base;                   /* 00: address / 4 */
    int size;                   /* 04: size / 4 */
    int bank;                   /* 08: number of its first texture */
    int ntex;                   /* 0C */
    int *obj;                   /* 10: offsets of its objects */
    int nobj;                   /* 14 */
    TEX *tex;                   /* 18 */
    int keep;                   /* 1C: goes away together with the file above it */
    int no;                     /* 20: kind and number, -1: free */
} SLOT;

extern CAR D_0c1739b4[];
         /* which way the camera turns: 1 or -1 */
extern VEC D_0c10c864;          /* 0, 0, 0 */
extern VEC D_0c2b6ce4;          /* the camera */
extern VEC D_0c2b6cf0;          /* where it looks */
extern VEC D_0c2b6cfc;
extern float D_0c2b6d08;        /* distance */
extern int D_0c2b6d0c;          /* frames */
extern int D_0c130f70;
extern float D_0c175e9c;        /* angle of view */

extern SLOT D_0c2b74ec[28];
extern int D_0c2b78dc;          /* number of loaded files */
extern int D_0c2b78e0[1];         /* address of the file for parts that several people share, 0: not loaded */
extern int D_0c2b78e4[1];         /* and its number in the stack */
extern int D_0c2b78e8;          /* which of the two textures is loaded */
extern int D_0c1ea81c, D_0c1ea820, D_0c173d84;

extern int *D_0c133e0c[], *D_0c133e18[], *D_0c133e44[], *D_0c133e48[], *D_0c133e68[];   /* objects */
extern int D_0c133e88[], D_0c133e94[], D_0c133ec0[], D_0c133ec4[], D_0c133ee4[];        /* how many */
extern TEX *D_0c13d488[], *D_0c13d494[], *D_0c13d4c0[], *D_0c13d4c4[], *D_0c13d4e4[];   /* textures */
extern char *D_0c131074[], *D_0c13108c[], *D_0c1310e4[], *D_0c1310ec[], *D_0c13112c[];  /* file of the objects */
extern char *D_0c131080[], *D_0c1310b8[], *D_0c1310e8[], *D_0c13110c[], *D_0c13114c[];  /* file of the textures */
extern int D_0c133f04[], D_0c133f10[], D_0c133f3c[], D_0c133f40[], D_0c133f60[];        /* sizes */

extern int D_0c134208[], *D_0c1341dc[], *D_0c134238[];     /* parts: how many, offsets, addresses */
extern int D_0c134824[], *D_0c1347e4[], *D_0c134864[];
extern int D_0c134844[], *D_0c134804[], *D_0c134884[];

extern char D_0c10c870[], D_0c10c880[], D_0c10c8b4[], D_0c10c8c0[], D_0c10c8c8[], D_0c10c8d0[];
extern char D_0c10c8e4[], D_0c10c8ec[], D_0c10c8fc[], D_0c10c908[], D_0c10c91c[], D_0c10c940[];
extern char D_0c10c94c[], D_0c10c998[];
#define TEXBUF ((char *)0x0CB60000)

void FUN_0c073360(void);                            /* nlPushUnitMatrix */
void FUN_0c073a60(VEC *v);                          /* nlTranslateV */
void FUN_0c073a30(float x, float y, float z);
void nlRotateAY(int a);
void nlUnitMatrix(void);
void nlPopMatrix(int n);
void FUN_0c072230(VEC *in, VEC *out);               /* nlCalcPoint */
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
float FUN_0c073c60(VEC *v);
void FUN_0c073c40(VEC *out, VEC *in, float s);      /* nlScaleVector */
RESULT *FUN_0c0297f4(VEC *pos, VEC *vel, float r);
void FUN_0c018b1c(int mode);
void FUN_0c018b22(VEC *v, int a);
void camSetTarget(VEC *v, int a);
void nlLocate(int x, int y);
void nlPrintf(char *fmt, ...);
void FUN_0c06f240(void);                            /* show the frame */
void gdc_FileLoad(char *to, char *name, int size);
void FUN_0c06e990(int bank);                        /* first texture number */
void FUN_0c06ea00(int no, TEX *tex, int i);
void nlObjPutLoadTexture(int obj, TEX *tex);
void FUN_0c0755f0(int obj);                         /* free the textures */
void nlMvNotShadowObjPutPol(int obj);
int FUN_0c05ac3a(int no);
void FUN_0c05b0dc(void);
void FUN_0c05b288(int no);

void FUN_0c05a3f8(int start)
{
    CAR *car = D_0c1739b4;
    VEC eye, at, v, p;
    RESULT *hit;
    float len, d, d2;
    int i;

    if (start) {
        D_0c2b6ce4 = car->pos;
        D_0c2b6d0c = 0;
        FUN_0c073360();
        D_0c2b6cf0 = D_0c2b6ce4 = D_0c10c864;
        D_0c130f70 = -D_0c130f70;
        if (D_0c130f70 != 1 && D_0c130f70 != -1) D_0c130f70 = 1;
        D_0c2b6d08 = 10.0f;
        FUN_0c073a60(&car->pos);
        nlRotateAY((unsigned short)(D_0c2b6d0c * D_0c130f70 * 65535 / 300));
        FUN_0c072230(&D_0c2b6cf0, &D_0c2b6cf0);
        FUN_0c073a30(0.0f, 10.0f, -10.0f);
        FUN_0c072230(&D_0c2b6ce4, &D_0c2b6ce4);
        nlPopMatrix(1);
        D_0c2b6cfc = D_0c10c864;
    }
    at = car->pos;
    at.y += 10.0f;
    FUN_0c073360();
    eye = D_0c10c864;
    FUN_0c073a60(&car->pos);
    nlRotateAY((unsigned short)(D_0c2b6d0c * D_0c130f70 * 65535 / 600));
    FUN_0c073a30(0.0f, 20.0f, -100.0f);
    FUN_0c072230(&eye, &eye);
    nlPopMatrix(1);
    nlSubVector3op(&v, &eye, &at);
    len = FUN_0c073c60(&v);
    hit = FUN_0c0297f4(&at, &v, 5.0f);
    if (hit->kind != -1) {
        if ((d = hit->t - 2.0f) < 5.0f) d = 5.0f;
    } else {
        d = len;
    }
    FUN_0c073360();
    at = D_0c10c864;
    FUN_0c073a60(&car->pos);
    nlRotateAY((unsigned short)car->yaw);
    for (i = 4; i; i--) {
        FUN_0c073a30(0.0f, 0.0f, car->speed);
        nlRotateAY(car->w19c);
    }
    FUN_0c072230(&at, &at);
    nlUnitMatrix();
    FUN_0c073a60(&at);
    at.y += 10.0f;
    nlRotateAY((unsigned short)((D_0c2b6d0c + 4) * D_0c130f70 * 65535 / 600));
    FUN_0c073a30(0.0f, 20.0f, -100.0f);
    FUN_0c072230(&p, &p);
    nlPopMatrix(1);
    nlSubVector3op(&v, &p, &at);
    hit = FUN_0c0297f4(&at, &v, 5.0f);
    if (hit->kind != -1) {
        d2 = hit->t - 2.0f;
        if (d2 < 5.0f) d2 = 5.0f;
    } else {
        d2 = len;
    }
    if (d2 > d) {
        if (D_0c2b6d08 > d) D_0c2b6d08 = D_0c2b6d08 + 0.1f * (d - D_0c2b6d08);
        else D_0c2b6d08 = D_0c2b6d08 + 0.1f * (d - D_0c2b6d08);
    } else {
        D_0c2b6d08 = D_0c2b6d08 + 0.1f * (d2 - D_0c2b6d08);
    }
    p = car->pos;
    p.y += _builtin_sqrtf(10400.0f);
    nlSubVector3op(&v, &eye, &p);
    FUN_0c073c40(&v, &v, D_0c2b6d08 / len);
    nlAddVector3op(&eye, &p, &v);
    p = eye;
    p.y = car->pos.y;
    v.x = v.z = 0.0f;
    v.y = eye.y - p.y;
    hit = FUN_0c0297f4(&eye, &v, 5.0f);
    if (hit->kind == 22) eye.y = hit->pos.y - 10.0f;
    at = car->pos;
    {
        float a = D_0c2b6ce4.x;
        D_0c2b6ce4.x = a + 0.6f * (eye.x - a);
    }
    D_0c2b6ce4.y = D_0c2b6ce4.y + 0.5f * (eye.y - D_0c2b6ce4.y);
    {
        float a = D_0c2b6ce4.z;
        D_0c2b6ce4.z = a + 0.6f * (eye.z - a);
    }
    D_0c2b6cf0.x = D_0c2b6cf0.x + 0.6f * (at.x - D_0c2b6cf0.x);
    D_0c2b6cf0.y = D_0c2b6cf0.y + 0.5f * (at.y - D_0c2b6cf0.y);
    D_0c2b6cf0.z = D_0c2b6cf0.z + 0.6f * (at.z - D_0c2b6cf0.z);
    D_0c2b6d0c++;
    FUN_0c018b1c(1);
    FUN_0c018b22(&D_0c2b6ce4, 0);
    camSetTarget(&D_0c2b6cf0, 0);
    D_0c175e9c = 60.0f;
}

void FUN_0c05a8c4(void)
{
    SLOT *s;

    for (s = &D_0c2b74ec[0]; s < &D_0c2b74ec[28]; ++s) {
        do {
        s->base = 0;
        s->size = 0;
        s->bank = 0;
        s->ntex = 0;
        s->obj = 0;
        s->nobj = 0;
        s->tex = 0;
        s->keep = 0;
        s->no = -1;
        } while (0);
    }
    D_0c2b74ec[0].base = 0x0C390000 / 4;
    D_0c2b74ec[0].bank = 1500;
    D_0c2b78dc = 0;
    D_0c2b78e0[0] = 0;
    D_0c2b78e4[0] = -1;
}

void FUN_0c05a902(void)
{
    FUN_0c05ac3a(0);
    FUN_0c05ac3a(1);
    FUN_0c05ac3a(2);
    D_0c2b78e8 = 0;
}

void FUN_0c05a938(int no, int **out)
{
    int i, base;
    int k = 0;

    if (D_0c2b78dc == 2 && D_0c1ea81c != 2) FUN_0c05ac3a(2);
    if (no == 0 || no == 1 || no == 5) {
        if (D_0c2b78e0[k] == 0) {
            D_0c2b78e0[k] = FUN_0c05ac3a(0x200);
            D_0c2b78e4[k] = D_0c2b78dc - 1;
        }
        base = FUN_0c05ac3a(no | 0x100);
        for (i = 0; i < 4; i++) D_0c134238[no][i] = D_0c1341dc[no][i] + D_0c2b78e0[k] * 4;
        for (i = 4; i < 9; i++) D_0c134238[no][i] = D_0c1341dc[no][i] + base * 4;
        for (i = 9; i < 13; i++) D_0c134238[no][i] = D_0c1341dc[no][i] + D_0c2b78e0[k] * 4;
        D_0c134238[no][13] = D_0c1341dc[no][13] + base * 4;
    } else {
        base = FUN_0c05ac3a(no | 0x100);
        for (i = 0; i < D_0c134208[no]; i++) D_0c134238[no][i] = D_0c1341dc[no][i] + base * 4;
    }
    for (i = 0; i < 4; i++) nlMvNotShadowObjPutPol(D_0c134238[no][i]);
    *out = D_0c134238[no];
    nlLocate(5, 20);
}

void FUN_0c05aa9a(int no, int **out)
{
    int i, base;

    if (D_0c2b78dc == 2 && D_0c1ea81c != 2) FUN_0c05ac3a(2);
    base = FUN_0c05ac3a(no | 0x300);
    for (i = 0; i < D_0c134824[no]; i++) D_0c134864[no][i] = D_0c1347e4[no][i] + base * 4;
    *out = D_0c134864[no];
}

void FUN_0c05ab06(int no, int **out)
{
    int i, base;

    base = FUN_0c05ac3a(no | 0x400);
    for (i = 0; i < D_0c134844[no]; i++) D_0c134884[no][i] = D_0c134804[no][i] + base * 4;
    *out = D_0c134884[no];
}

void FUN_0c05ab5e(void)
{
    while (D_0c2b78dc > 3) FUN_0c05b0dc();
    if (D_0c1ea820 == 2) {
        if (D_0c2b78dc == 3) FUN_0c05b0dc();
    } else if (D_0c2b78dc == 3 && D_0c2b74ec[2].no != 2) {
        FUN_0c05b0dc();
        FUN_0c05ac3a(2);
    } else if (D_0c2b78dc == 2) {
        FUN_0c05ac3a(2);
    }
    if (D_0c173d84 == 1 && D_0c1ea81c == 0) FUN_0c05b288(1);
    else FUN_0c05b288(0);
}

void FUN_0c05abf8(void)
{
    while (D_0c2b78dc > 0) FUN_0c05b0dc();
}

void FUN_0c05ac12(void)
{
    FUN_0c05b0dc();
    if (D_0c2b74ec[D_0c2b78dc - 1].keep == 1) FUN_0c05b0dc();
}

int FUN_0c05ac3a(int no)
{
    int i, kind;
    int *obj;
    TEX *tex;
    int nobj;
    char *objname, *texname;

    if (D_0c2b78dc >= 28) while (1);
    for (i = 0; i < D_0c2b78dc; i++) {
        if (D_0c2b74ec[i].no == no) {
            while (1) {
                nlLocate(5, 20);
                nlPrintf(D_0c10c870);
                FUN_0c06f240();
            }
        }
    }
    if (D_0c2b74ec[i].no != -1) while (1);
    switch (kind = no & 0xff00, kind) {
    case 0:
        obj = D_0c133e0c[no & 0xff];
        nobj = D_0c133e88[no & 0xff];
        tex = D_0c13d488[no & 0xff];
        objname = D_0c131074[no & 0xff];
        texname = D_0c131080[no & 0xff];
        D_0c2b74ec[D_0c2b78dc].size = D_0c133f04[no & 0xff];
        break;
    case 0x100:
        obj = D_0c133e18[no & 0xff];
        nobj = D_0c133e94[no & 0xff];
        tex = D_0c13d494[no & 0xff];
        objname = D_0c13108c[no & 0xff];
        texname = D_0c1310b8[no & 0xff];
        D_0c2b74ec[D_0c2b78dc].size = D_0c133f10[no & 0xff];
        break;
    case 0x200:
        obj = D_0c133e44[no & 0xff];
        nobj = D_0c133ec0[no & 0xff];
        tex = D_0c13d4c0[no & 0xff];
        objname = D_0c1310e4[no & 0xff];
        texname = D_0c1310e8[no & 0xff];
        D_0c2b74ec[D_0c2b78dc].size = D_0c133f3c[no & 0xff];
        D_0c2b74ec[D_0c2b78dc].keep = 1;
        break;
    case 0x300:
        obj = D_0c133e48[no & 0xff];
        nobj = D_0c133ec4[no & 0xff];
        tex = D_0c13d4c4[no & 0xff];
        objname = D_0c1310ec[no & 0xff];
        texname = D_0c13110c[no & 0xff];
        D_0c2b74ec[D_0c2b78dc].size = D_0c133f40[no & 0xff];
        break;
    case 0x400:
        obj = D_0c133e68[no & 0xff];
        nobj = D_0c133ee4[no & 0xff];
        tex = D_0c13d4e4[no & 0xff];
        objname = D_0c13112c[no & 0xff];
        texname = D_0c13114c[no & 0xff];
        D_0c2b74ec[D_0c2b78dc].size = D_0c133f60[no & 0xff];
        break;
    }
    if (D_0c2b74ec[D_0c2b78dc].size % 8) {
        while (1) {
            nlLocate(5, 30);
            nlPrintf(D_0c10c880);
            nlPrintf(D_0c10c8b4);
            switch (kind) {
            case 0:
                nlPrintf(D_0c10c8c0);
                break;
            case 0x100:
                nlPrintf(D_0c10c8c8);
                break;
            case 0x200:
                nlPrintf(D_0c10c8d0);
                break;
            case 0x300:
                nlPrintf(D_0c10c8e4);
                break;
            case 0x400:
                nlPrintf(D_0c10c8ec);
                break;
            }
            nlPrintf(D_0c10c8fc, no & 0xff);
            FUN_0c06f240();
        }
    }
    gdc_FileLoad(TEXBUF, texname, 0);
    gdc_FileLoad((char *)(D_0c2b74ec[D_0c2b78dc].base * 4), objname, 0);
    FUN_0c06e990(D_0c2b74ec[D_0c2b78dc].bank);
    if (kind == 0) {
        for (i = 0; i < nobj; i++) nlObjPutLoadTexture(obj[i], tex);
    } else {
        for (i = 0; i < nobj; i++) nlObjPutLoadTexture(D_0c2b74ec[D_0c2b78dc].base * 4 + obj[i], tex);
    }
    FUN_0c06e990(0);
    for (i = 0; tex[i].attr != -1; i++);
    D_0c2b74ec[D_0c2b78dc].ntex = i;
    D_0c2b74ec[D_0c2b78dc].no = no;
    D_0c2b74ec[D_0c2b78dc].obj = obj;
    D_0c2b74ec[D_0c2b78dc].nobj = nobj;
    D_0c2b74ec[D_0c2b78dc].tex = tex;
    D_0c2b78dc++;
    if (D_0c2b78dc < 28) {
        D_0c2b74ec[D_0c2b78dc].base = D_0c2b74ec[D_0c2b78dc - 1].base + D_0c2b74ec[D_0c2b78dc - 1].size;
        D_0c2b74ec[D_0c2b78dc].bank = D_0c2b74ec[D_0c2b78dc - 1].bank + D_0c2b74ec[D_0c2b78dc - 1].ntex;
    }
    return D_0c2b74ec[D_0c2b78dc - 1].base;
}

void FUN_0c05b0dc(void)
{
    int i;

    if (D_0c2b78dc > 0) {
        D_0c2b74ec[D_0c2b78dc].base = 0;
        D_0c2b74ec[D_0c2b78dc].bank = 0;
        D_0c2b78dc--;
    } else if (D_0c2b78dc == 0) {
        return;
    } else {
        while (1);
    }
    FUN_0c06e990(D_0c2b74ec[D_0c2b78dc].bank);
    if (!(D_0c2b74ec[D_0c2b78dc].no & 0xff00)) {
        for (i = 0; i < D_0c2b74ec[D_0c2b78dc].nobj; i++) FUN_0c0755f0(D_0c2b74ec[D_0c2b78dc].obj[i]);
    } else {
        for (i = 0; i < D_0c2b74ec[D_0c2b78dc].nobj; i++) FUN_0c0755f0(D_0c2b74ec[D_0c2b78dc].obj[i] + D_0c2b74ec[D_0c2b78dc].base * 4);
    }
    D_0c2b74ec[D_0c2b78dc].size = 0;
    D_0c2b74ec[D_0c2b78dc].ntex = 0;
    D_0c2b74ec[D_0c2b78dc].obj = 0;
    D_0c2b74ec[D_0c2b78dc].nobj = 0;
    D_0c2b74ec[D_0c2b78dc].tex = 0;
    D_0c2b74ec[D_0c2b78dc].no = -1;
    D_0c2b74ec[D_0c2b78dc].keep = 0;
    for (i = 0; i < 1; i++) if (D_0c2b78dc == D_0c2b78e4[i]) D_0c2b78e0[i] = 0;
    FUN_0c06e990(0);
}

void FUN_0c05b288(int no)
{
    TEX *tex;
    int i;

    if (no == D_0c2b78e8) return;
    if (D_0c2b74ec[0].no != 0 && D_0c2b78dc > 0) {
        while (1) {
            nlLocate(10, 30);
            nlPrintf(D_0c10c908);
            nlPrintf(D_0c10c91c);
            FUN_0c06f240();
        }
    }
    if (no == 0) gdc_FileLoad(TEXBUF, D_0c10c998, 0);
    else if (no == 1) gdc_FileLoad(TEXBUF, D_0c10c940, 0);
    else return;
    tex = D_0c13d488[0];
    FUN_0c06e990(0);
    for (i = 0; tex[i].attr != -1; i++) FUN_0c06ea00(1500 + i, tex, i);
    FUN_0c06e990(0);
    D_0c2b78e8 = no;
}

void FUN_0c05b372(void)
{
    nlLocate(5, 58);
    nlPrintf(D_0c10c94c, D_0c2b74ec[D_0c2b78dc].base * 4);
}
