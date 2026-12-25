/* @unit 0C035024-0C0354FC -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C035024-0C0354FC: the big arrow over the destination. It flies in from the camera, turns over the place, and flies back
   when the taxi is there. */
typedef struct { float x, y, z; } VEC;
typedef struct { int i0[25], area; } CAR;

extern VEC D_0c271f30;              /* the arrow */
extern VEC D_0c271f3c;              /* the destination */
extern int D_0c271f48;              /* 0 off, 1 flies in, 2 turns, 3 flies back */
extern int D_0c271f4c;              /* area of the destination */
extern float D_0c271f50;            /* way flown, 0 to 1 */
extern float D_0c271f54;            /* size */
extern int D_0c271f58;              /* angle */
extern CAR D_0c176e4c[];
extern int CourseMode, MiniGame_No;
extern int D_0c1775e4[];
extern VEC D_0c095be0;
extern int D_0c46bab8[];
int CheckAreaGrid(VEC *pos, int down);
int CheckClipping(VEC *p, float r);
void Sound_Request(int no, int a);
void Bezier(VEC *p, float t, VEC *out);
void nlPushMatrix(void *m);
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlCalcPoint(VEC *from, VEC *to);
void nlSubVector3op(VEC *to, VEC *a, VEC *b);
void nlScaleVector(VEC *to, VEC *from, float s);
void nlAddVector(VEC *to, VEC *v);
float nlScalor(VEC *v);
void nlVoidUnitVector(VEC *v);
float nlFastCos(int ang);
void nlTranslateV(VEC *v);
void nlRotateV(VEC *axis, VEC *dir);
void nlRotateAZ(int ang);
void nlScale(float x, float y, float z);
void nlSetScaleFactor(float s);
void nlObjPut(void *obj);

void InitArrow(VEC *pos)
{
    D_0c271f3c = *pos;
    D_0c271f48 = 0;
    D_0c271f50 = 0.0f;
    D_0c271f54 = 100.0f;
    D_0c271f58 = 0;
    D_0c271f4c = CheckAreaGrid(pos, D_0c176e4c->area);
}

int ExecArrow(int on, float dist)
{
    VEC p[4];
    VEC c, d;
    int show = 1;
    float h, w;

    w = dist * 0.1f + 200.0f;
    h = w;
    if (h < 100.0f) h = 100.0f;
    if (on) {
        if (D_0c271f48 == 0) {
            D_0c271f48++;
            if (CourseMode != 2 || (CourseMode == 2 && (MiniGame_No == 8 || MiniGame_No == 5 || MiniGame_No == 9 || MiniGame_No == 13 || MiniGame_No == 6 || MiniGame_No == 7))) Sound_Request(0x805a9, 0);
        }
    } else {
        if (D_0c176e4c->area <= 1 && D_0c271f4c > 1) show = 0;
        else if (D_0c176e4c->area < 13 && D_0c271f4c == 14) show = 0;
        if ((CourseMode == 2 && (MiniGame_No == 3 || MiniGame_No == 11 || MiniGame_No == 1 || MiniGame_No == 13 || MiniGame_No == 10) && D_0c271f48 == 0)
            || (CourseMode == 2 && !(MiniGame_No == 3 || MiniGame_No == 11 || MiniGame_No == 1 || MiniGame_No == 13 || MiniGame_No == 10) && D_0c271f48 == 0 && dist < 1000.0f)
            || (CourseMode != 2 && D_0c271f48 == 0 && dist < 1200.0f)) {
            if (show && CheckClipping(&D_0c271f3c, -25.0f)) {
                D_0c271f48++;
                if (CourseMode != 2 || (CourseMode == 2 && (MiniGame_No == 8 || MiniGame_No == 5 || MiniGame_No == 9 || MiniGame_No == 13 || MiniGame_No == 6 || MiniGame_No == 7))) Sound_Request(0x805a9, 0);
            }
        } else if ((D_0c271f48 == 1 || D_0c271f48 == 2) && (!show || !CheckClipping(&D_0c271f3c, 0.0f))) {
            D_0c271f48 = 3;
        }
    }
    p[0].x = 0.0f;
    p[0].y = 20.0f;
    p[0].z = -70.0f;
    p[1].x = 0.0f;
    p[1].y = 0.1f * 1000.0f;
    p[1].z = -870.0f;
    nlPushMatrix(D_0c1775e4);
    c = D_0c271f3c;
    c.y += 100.0f;
    nlCalcPoint(&c, &p[3]);
    p[2] = p[3];
    nlCalcPoint(&D_0c271f3c, &c);
    nlPopMatrix(1);
    if (D_0c271f48 == 3) {
        D_0c271f54 -= 50.0f;
        if (D_0c271f54 < 100.0f) D_0c271f54 = 100.0f;
    } else {
        D_0c271f54 += 25.0f;
        if (D_0c271f54 > 600.0f) D_0c271f54 = 600.0f;
    }
    switch (D_0c271f48) {
    case 0:
        D_0c271f50 = 0.0f;
        return 0;
    case 1:
        D_0c271f50 += 0.025f;
        D_0c271f58 = 0;
        if (D_0c271f50 >= 1.0f) {
            D_0c271f50 = 1.0f;
            D_0c271f48++;
        }
        Bezier(p, D_0c271f50, &D_0c271f30);
        break;
    case 2:
        D_0c271f58 += 0x200;
        D_0c271f30 = p[3];
        break;
    case 3:
        if (D_0c271f58) D_0c271f58 = (D_0c271f58 + 0x1000) & 0xf000;
        nlSubVector3op(&d, p, &D_0c271f30);
        nlScaleVector(&d, &d, 0.1f);
        nlAddVector(&D_0c271f30, &d);
        if (nlScalor(&d) < 1.0f) {
            D_0c271f48 = 0;
            D_0c271f50 = 0.0f;
        }
        break;
    }
    nlSubVector3op(&d, &c, &D_0c271f30);
    nlVoidUnitVector(&d);
    if (D_0c271f48 == 2) {
        nlScaleVector(&c, &d, (nlFastCos(D_0c271f58 * 4) - 1.0f) * h * 0.1f);
        nlAddVector(&D_0c271f30, &c);
    }
    nlPushUnitMatrix();
    nlTranslateV(&D_0c271f30);
    nlRotateV(&D_0c095be0, &d);
    nlRotateAZ(D_0c271f58);
    nlScale(D_0c271f54, D_0c271f54, D_0c271f54);
    nlSetScaleFactor(D_0c271f54);
    nlObjPut(D_0c46bab8);
    nlPopMatrix(1);
    return 1;
}
