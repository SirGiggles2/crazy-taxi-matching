/* @unit 0C0162D0-0C0163CC -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C0162D0-0C0163CC: the middle of a customer's stop area and its radius. Twin of GetStopPosCenter in
   ct1_0c024710.c. */

typedef struct { float x, y, z; } VEC;
typedef struct { int num; VEC *pts; } AREA;     /* the corners of a stop area */

extern AREA **D_0c126f80[];
extern int D_0c1ea820;          /* course */
extern int D_0c1ea824;          /* mini game */
extern VEC D_0c097b20;          /* zero */

void nlAddVector(VEC *a, VEC *b);
float nlLength(VEC *a, VEC *b);

void GetStopPosCenter(int no, VEC *out, float *r)
{
    int i, n;
    VEC *q;
    VEC v;
    float f, d, max;

    n = D_0c126f80[D_0c1ea820][D_0c1ea824][no].num;
    q = D_0c126f80[D_0c1ea820][D_0c1ea824][no].pts;
    v = D_0c097b20;
    for (i = 0; i < n; i++, q++) nlAddVector(&v, q);
    f = 1.0f / n;
    max = 0.0f;
    out->x = v.x *= f;
    out->y = v.y *= f;
    out->z = v.z *= f;
    q = D_0c126f80[D_0c1ea820][D_0c1ea824][no].pts;
    for (i = 0; i < n; i++) {
        d = nlLength(out, q);
        if (d > max) {
            max = d;
        }
        q += 1;
    }
    *r = max * 1.2f;
}
