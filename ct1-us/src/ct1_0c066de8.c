/* @unit 0C066DE8-0C066FB4 @data 0C0D4370-0C0D4390 +r01 -round=zero -extra=a=400 */
/* Motion curves, the last function of the file (the front is a draft, ct1_0c065008.c): bend a leg or an arm so that it reaches a point. */

typedef struct { float x, y, z; } VEC;

void nlRotateAX(int ang);
void nlRotateV(VEC *v, VEC *out);
void nlCalcVector(VEC *v, VEC *out);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
float nlUnitVectorsd(VEC *v, VEC *out);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
float nlInnerProduct(VEC *a, VEC *b);
int nlArcTan2(float y, float x);
int nlArcCos(float x);
extern VEC vecAxisX;
extern VEC D_0c0d43a8;
extern VEC D_0c0d43b4;

/* Turns the matrix from one joint towards the target and gives the two bend angles of the limb. */
void fcvSolveIK(int leg, VEC *from, VEC *to, int *a, int *b)
{
    float upper[2] = { 2.5079758167266846f, 4.050958633422852f };
    float lower[2] = { 2.514476776123047f, 4.2466278076171875f };
    float upper2[2] = { 6.2899434f, 16.410268783569336f };
    float lower2[2] = { 6.322594165802002f, 18.033849f };
    VEC ax, ay, az;
    VEC vx, vy, vz;
    VEC way, dir;
    float len, len2;
    float c0, c1;

    nlCalcVector(&vecAxisX, &ax);
    nlCalcVector(&D_0c0d43a8, &ay);
    nlCalcVector(&D_0c0d43b4, &az);
    nlSubVector3op(&way, to, from);
    len = nlUnitVectorsd(&way, &vx);
    len2 = len * len;
    nlOuterProduct(&az, &vx, &vy);
    nlOuterProduct(&vx, &vy, &vz);
    dir.x = nlInnerProduct(&vx, &ax);
    dir.y = nlInnerProduct(&vx, &ay);
    dir.z = nlInnerProduct(&vx, &az);
    nlRotateV(&vecAxisX, &dir);
    nlCalcVector(&vecAxisX, &vx);
    nlCalcVector(&D_0c0d43a8, &vy);
    nlCalcVector(&D_0c0d43b4, &vz);
    nlRotateAX(-nlArcTan2(nlInnerProduct(&ay, &vz), nlInnerProduct(&az, &vz)));
    c0 = (upper2[leg] - lower2[leg] + len2) / (upper[leg] * len * 2.0f);
    c1 = (len2 - lower2[leg] - upper2[leg]) / (lower[leg] * upper[leg] * 2.0f);
    *a = nlArcCos(c0);
    *b = -nlArcCos(c1);
}
