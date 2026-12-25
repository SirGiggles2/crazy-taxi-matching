/* @unit 0C0300E8-0C0301A4 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=TggleObjShadow */
/* Crazy Taxi 1 US 0C0300E8-0C0301A4: find the size of a model from its parts; switch the shadow bits of a model.
 * TggleObjShadow keeps its original instructions (+asmfunc): its C has two constants in each other's
 * register and loads one value again. */

typedef struct {                    /* one part of a model: this head, then "size" bytes */
    int flag;                       /* 0 ends the list; C0 are the shadow bits */
    float f4[4];
    float y, z;                     /* 14 */
    float r;                        /* 1C */
    int i20[11];
    int size;                       /* 4C */
} PART;

typedef struct {
    int no;                         /* below 0: not loaded */
    int i4[2];
    float r;                        /* 0C */
    int i10[2];
    PART part;                      /* 18 */
} OBJ;

/* half of highest top plus lowest bottom */
void FUN_0c0300e8(OBJ *o)
{
    PART *p, *q;
    int f;
    float hi = -3.40282347e+38f, lo = 3.40282347e+38f;

    if (o->no < 0) return;
    if (o->part.flag == 0) return;
    q = &o->part;
    do {
        p = q++;
        if (p->y + p->r > hi) hi = p->y + p->r;
        if (p->y - p->r < lo) lo = p->y - p->r;
        q = (PART *)((char *)q + p->size);
        f = q->flag;
    } while (f);
    o->r = (hi + lo) * 0.5f;
}

void TggleObjShadow(OBJ *o)
{
    PART *p, *q;
    int f;

    if (o->no < 0) return;
    if (o->part.flag == 0) return;
    q = &o->part;
    do {
        p = q++;
        if (p->flag & 0xc0) p->flag &= ~0xc0;
        else p->flag = (p->flag & ~0xc0) | 0x80;
        q = (PART *)((char *)q + p->size);
        f = q->flag;
    } while (f);
}
