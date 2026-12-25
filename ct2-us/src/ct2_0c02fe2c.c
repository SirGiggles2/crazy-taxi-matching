/* @unit 0C02FE2C-0C0300E4 -macsave=1 +res00 +asmfunc=FUN_0c02ff06 */
/* Crazy Taxi 2 US 0C02FE2C-0C0300E4: street objects that a car can knock over: which groups are out, and their tables.
 * From ct1_0c036ed0.c (Crazy Taxi 1).
 * FUN_0c02ff06 stays Sega's bytes: its two loops over the tables test at the top, the C tests at the bottom. */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC v[2]; } ROT;
typedef struct { char p0[0x20]; unsigned int attr; char p24[0x20]; float alpha; } OBJ;
typedef struct { VEC pos; VEC n; float y; int hit; } COL;
typedef struct { int weight; float size; } PART;

struct FLY;

typedef struct {                /* one kind of object */
    VEC *pts;                   /* 00 */
    PART *part;                 /* 04 */
    int num;                    /* 08 */
    int ang;                    /* 0C */
    void (*func)(struct FLY *); /* 10 */
    int sound;                  /* 14 */
    float mass;                 /* 18 */
    float len;                  /* 1C */
    float grip;                 /* 20 */
} KIND;

typedef struct FLY {            /* one object */
    VEC pos;                    /* 00 */
    VEC vel;                    /* 0C */
    float dist;                 /* 18 */
    float power;                /* 1C */
    int hit;                    /* 20 */
    int p24;
    ROT *rotp;                  /* 28 */
    int p2c;
    ROT rot;                    /* 30 */
    VEC spin;                   /* 48 */
    KIND *kind;                 /* 54 */
    VEC v58;                    /* 58 */
    OBJ *obj;                   /* 64 */
    int state;                  /* 68 */
    int no;                     /* 6C */
} FLY;

typedef struct PLACE {          /* a place on the map, or the head of a group */
    VEC pos;                    /* 00 */
    int ang;                    /* 0C */
    short kind;                 /* 10, a group: how many */
    short no;                   /* 12 */
    struct PLACE *next;         /* 14 */
    int p18;
    FLY *fly;                   /* 1C */
} PLACE;

typedef struct { int *mem; char p4[0x10]; PLACE *grp; FLY *fly; } GROUP;
typedef struct { char p0[0x7c]; VEC pos; } CAR;

extern float D_0c277160;                        /* nearer: put the group out */
extern float D_0c277164;                        /* farther: take an object away */
extern CAR D_0c1739b4[];
extern KIND D_0c127140[29];
extern int D_0c1ea81c;                          /* game mode */
extern int D_0c2abfb8;                          /* mini game */
extern int D_0c277168;                          /* first group */
extern int D_0c27716c;                          /* last group + 1 */
extern PLACE *D_0c12713c;                       /* the groups */

float nlLength(VEC *a, VEC *b);
float FUN_0c073c60(VEC *v);
void nlCloseEvent(void *e);
void *set_event(int size, void (*func)());
void *nlMalloc(int size);

void FUN_0c02fcdc(GROUP *e);

void setObjGroupOpen(PLACE *g)
{
    GROUP *e;
    int *p;
    int i;

    if ((e = set_event(sizeof(GROUP), FUN_0c02fcdc)) != 0) {
        if ((p = nlMalloc(g->kind * sizeof(FLY) + 4)) != 0) {
            e->mem = p;
            *p = 0;
            p++;
            e->grp = g;
            e->fly = g->fly = (FLY *)p;
            for (i = 0; i < g->kind; i++) {
                e->fly[i].state = -1;
            }
        } else {
            nlCloseEvent(e);
        }
    }
}

void FUN_0c02fe92(void)
{
    int i;

    for (i = D_0c277168; i < D_0c27716c; i++) {
        if (D_0c12713c[i].kind > 0 && D_0c12713c[i].fly == 0) {
            if (nlLength(&D_0c12713c[i].pos, &D_0c1739b4->pos) < D_0c277160) {
                setObjGroupOpen(&D_0c12713c[i]);
            }
        }
    }
}

void FUN_0c02ff06(void)
{
    int i, j;
    VEC *pts;
    PART *part;
    float r, len;

    for (i = 0; i < 29; i++) {
        r = 0.0f;
        pts = D_0c127140[i].pts;
        part = D_0c127140[i].part;
        for (j = 0; j < D_0c127140[i].num; j++) {
            len = FUN_0c073c60(pts++);
            if (part->size > 0.0f) {
                len += part->size;
            }
            if (len > r) {
                r = len;
            }
            part++;
        }
        D_0c127140[i].len = r;
        D_0c127140[i].grip = 2.5f / (r * r);
    }
    for (i = 0; i < 127; i++) {
        D_0c12713c[i].fly = 0;
    }
    D_0c277160 = 1800.0f;
    D_0c277164 = 2000.0f;
    switch (D_0c1ea81c) {
    case 0:
    case 1:
        D_0c277168 = 0;
        D_0c27716c = 128;
        break;
    case 2:
        switch (D_0c2abfb8) {
        case 3:
            D_0c277168 = 1;
            D_0c27716c = 20;
            D_0c277160 = 10800.0f;
            D_0c277164 = 10000.0f;
            break;
        case 13:
            D_0c277168 = 20;
            D_0c27716c = 40;
            D_0c277160 = 3000.0f;
            D_0c277164 = 3200.0f;
            break;
        default:
            D_0c277168 = 0;
            D_0c27716c = 1;
            break;
        }
        break;
    }
}

/* the table was made for address 0D5F0000: move its links to where it is */
void FUN_0c030094(void)
{
    PLACE *p;
    int d;

    p = D_0c12713c;
    d = D_0c12713c - (PLACE *)0x0d5f0000;
    for (; p < (PLACE *)0x0ce98000; p++) {
        if (p->next != 0) {
            p->next += d;
        }
    }
}
