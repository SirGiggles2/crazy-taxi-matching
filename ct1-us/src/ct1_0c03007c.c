/* @unit 0C03007C-0C0300E8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03007C-0C0300E8: clears the second texture coordinate of a model's strips. */

typedef struct {
    int flag;                       /* 00: 0 ends the list */
    int i4, i8, ic;
    float x, y, z, r;               /* 10: bounding ball */
    int i20;
    int tex;                        /* 24 */
    int pad[9];
    int size;                       /* 4C: bytes of strips after this header */
} MESH;
typedef struct { int flag; int num; } STRIP;
typedef struct { int flag; float x, y, z, r; int i14; MESH mesh[1]; } OBJ;

typedef struct { int flag; float x, y, z, u, v; int c, d; } XA;

void FUN_0c03007c(OBJ *obj)
{
    MESH *top;
    char *p, *data;
    char *c;
    int i, n, t, *q;

    if (obj->flag >= 0 && obj->mesh[0].flag != 0) {
        c = (char *)obj;
        c += 24;
        do {
            top = (MESH *)c;
            t = top->tex;
            p = (char *)top + 80;
            data = p;
            switch (top->tex) { case -3:
                for (;;) {
                    t = ((STRIP *)p)->flag;
                    if (t <= 0) break;
                    n = ((STRIP *)p)->num;
                    q = (int *)(p + 8);
                    for (i = 0; i < n; i++) {
                        if (*q & 1) {
                            *(int *)&((XA *)q)->v = 0;
                            q += 8;
                        } else {
                            q += 2;
                        }
                    }
                    p = (char *)q;
                }
            }
            c = data + top->size;
            t = *(int *)c;
        } while (t != 0);
    }
}
