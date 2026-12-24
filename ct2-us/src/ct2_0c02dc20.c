/* @unit 0C02DC20-0C02DF6C -macsave=1 +res00 */
/* CT1 US 0C0354FC port. CT2 US 0C02DF08-0C02DF6C supplies calls and globals.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int x, y, z; } ANG;
typedef struct { VEC v; float w; } ROW;
typedef struct { VEC x; float xw; VEC y; float yw; VEC z; float zw; VEC pos; float w; } MAT;
typedef struct { VEC z, y; } ROT;            /* two rows of a matrix */
typedef struct { VEC pos, speed, target; float pull, keep; } HOMING;
/* The exact load order needs volatile pos and long target. Sega's own declaration is not known. */
typedef struct {
    struct { volatile int x, y, z; } pos;
    struct { int x, y, z; } speed;
    struct { long x, y, z; } target;
    float pull, keep;
} HOMINGANG;
extern ROW D_0c126fd0[4];
extern VEC D_0c0a33cc;              /* zero */
float _builtin_sqrtf(float a);
ROW *nlGetMatrix8(int no);
void nlLoadMatrix8(int no);
void nlUnitMatrix(void);
void FUN_0c073360(void);
void nlPopMatrix(int n);
void nlMultiMatrix8(ROW *m);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
int nlArcTan2(float y, float x);
void FUN_0c072290(VEC *in, VEC *out);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
void nlScaleUnitVector(VEC *out, VEC *in, float len);
void FUN_0c073e90(VEC *v);
float FUN_0c073c60(VEC *v);
void FUN_0c074f20(float s);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlGetAverageVector(VEC *out, VEC *a, float wa, VEC *b, float wb);
void nlAddVector(VEC *a, VEC *b);

void GetAng4Mat(ANG *a)
{
    MAT *m;
    VEC v;
    float x, z;

    m = (MAT *)nlGetMatrix8(0);
    a->y = nlArcTan2(m->z.x, m->z.z);
    x = m->z.x;
    z = m->z.z;
    a->x = -nlArcTan2(m->z.y, _builtin_sqrtf(x * x + z * z));
    v = m->x;
    nlUnitMatrix();
    nlRotateAX(-a->x);
    nlRotateAY(-a->y);
    FUN_0c072290(&v, &v);
    a->z = nlArcTan2(v.y, v.x);
}

void MultiRot4Vec(ROT *rot)
{
    ROW *m;

    nlOuterProduct(&rot->y, &rot->z, &D_0c126fd0[0].v);
    m = &D_0c126fd0[1];
    m->v = rot->y;
    m++;
    m->v = rot->z;
    m -= 2;
    nlMultiMatrix8(m);
}

void GetRotVec(VEC *rot)
{
    ROW *m = nlGetMatrix8(0);

    rot[0] = m[2].v;
    rot[1] = m[1].v;
}

void GetRotVec4Ang(VEC *rot, int ax, int ay, int az)
{
    FUN_0c073360();
    nlRotateAY(ay);
    nlRotateAX(ax);
    nlRotateAZ(az);
    GetRotVec(rot);
    nlPopMatrix(1);
}

void CalcShadow4Normal(VEC *out, VEC *normal)
{
    float k, x, z;

    if (normal->y > 0.999999f) {
        out->x = 1.0f;
        out->z = out->y = 0.0f;
    } else {
        k = 1.0f / normal->y;
        out->x = normal->x;
        out->z = normal->z;
        x = normal->x;
        z = normal->z;
        out->y = (-(x * x) - z * z) * k;
        nlScaleUnitVector(out, out, k);
    }
}

void CalcShadow2Matrix(VEC *dir)
{
    ROW *m = nlGetMatrix8(0);
    VEC v;

    m[0].v = *dir;
    v.x = -dir->z;
    v.z = dir->x;
    v.y = 0.0f;
    FUN_0c073e90(&v);
    m[2].v = v;
    nlLoadMatrix8(0);
    FUN_0c074f20(FUN_0c073c60(dir));
}

void CalcHomingVector(HOMING *h)
{
    VEC d;

    nlSubVector3op(&d, &h->target, &h->pos);
    nlGetAverageVector(&h->speed, &d, h->keep, &h->speed, h->pull);
    nlAddVector(&h->pos, &h->speed);
}

void CalcHomingAngle(HOMINGANG *h)
{
    int d;

    d = (int)h->target.x - h->pos.x;
    if ((short)d > (short)d + 0x8000) d = -d;
    h->speed.x = h->speed.x * h->keep + (short)d * h->pull;
    h->pos.x = (unsigned short)(h->pos.x + h->speed.x);
    d = h->target.y - h->pos.y;
    if ((short)d > (short)d + 0x8000) d = -d;
    h->speed.y = h->speed.y * h->keep + (short)d * h->pull;
    h->pos.y = (unsigned short)(h->pos.y + h->speed.y);
    d = h->target.z - h->pos.z;
    if ((short)d > (short)d + 0x8000) d = -d;
    h->speed.z = h->speed.z * h->keep + (short)d * h->pull;
    h->pos.z = (unsigned short)(h->pos.z + h->speed.z);
}

void FUN_0c02deca(HOMING *h, VEC *pos)
{
    h->pos = h->target = *pos;
    h->speed = D_0c0a33cc;
    h->pull = 1.0f;
    h->keep = 0.0f;
}
