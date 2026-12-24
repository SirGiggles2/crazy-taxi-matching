/* @unit 0C04DBA8-0C04E178 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C04DBA8-0C04E178: moving things of the course: their shadows, the fountains with their sound, the transporters, two animated models
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int w0, w1; VEC center; } MODEL;
typedef struct { VEC pos; float ax, ay; } TRUCK;

extern int D_0c2a4b88, D_0c2a4b8c, D_0c2a4b90, D_0c2a4b94, D_0c2a4b98, D_0c2a4b9c, D_0c2a4ba0, D_0c2a4ba4;
extern int D_0c2a4ba8[30], D_0c2a4c20[30];
extern int CourseMode;
extern const int D_0c0c7240, D_0c0c7244, D_0c0c7248, D_0c0c724c;
extern const VEC D_0c0c7250, D_0c0c725c;
extern const short D_0c0c7268, D_0c0c726a;
extern MODEL *D_0c117380[30], *D_0c1173f8[30], *D_0c117470[30];
extern TRUCK D_0c1174e8[14];
extern MODEL *D_0c117600[20];
extern int D_0c117650;
extern VEC D_0c1775c0, D_0c5e0008, D_0c5e9fa8, D_0c5ecbb8;
extern MODEL D_0c4537f8, D_0c457018, D_0c4573c8, D_0c45e598;
extern int D_0c9efe54[], D_0c9f173c[];
void nlObjPutMvSetClosingMode(int mode);
void D_0c07a2d0(MODEL *m);
float nlLength(const VEC *a, VEC *b);
void nlObjPutUseViewMatrix(MODEL *m);
void Sound_Request(int no, int);
void nlPushMatrix(int);
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlTranslateV(const VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void FcvPlay(int *motion, int model, float frame);
void SetMVObjShadow(void);
void Put_Course_Obj_Sound(void);
void Put_Transporter(void);
void Put_Course_Obj_Fcv(void);

#define ANG(deg) ((int)((deg) * 65536.0f / 360.0f + 0.5f) & 0xffff)

void CourseObj_Init(void)
{
    int i;

    D_0c2a4b90 = 0;
    D_0c2a4b88 = 0;
    D_0c2a4b98 = 0;
    D_0c2a4b94 = 0;
    D_0c2a4b8c = 0;
    D_0c2a4b9c = 0;
    for (i = 0; i < D_0c0c724c; i++) {
        D_0c2a4ba8[i] = 0;
        D_0c2a4c20[i] = 0;
    }
    if (CourseMode == 0) {
        D_0c2a4ba0 = 0;
        D_0c2a4ba4 = 10;
    } else if (CourseMode == 1) {
        D_0c2a4ba0 = 10;
        D_0c2a4ba4 = 19;
    }
}

void Put_Course_Obj_Dist(void)
{
    if (CourseMode != 2) {
        SetMVObjShadow();
        Put_Course_Obj_Sound();
    }
    if (CourseMode == 0) {
        Put_Transporter();
        Put_Course_Obj_Fcv();
    }
}

void SetMVObjShadow(void)
{
    int i;
    float len;

    nlObjPutMvSetClosingMode(-1);
    for (i = D_0c2a4ba0; i < D_0c2a4ba4; i++) {
        len = nlLength(&D_0c117600[i]->center, &D_0c1775c0);
        if (len < 3000.0f) D_0c07a2d0(D_0c117600[i]);
    }
}

void Put_Course_Obj_Sound(void)
{
    float len;

    if (CourseMode == 0) {
        len = nlLength(&D_0c5e0008, &D_0c1775c0);
        if (len < 3000.0f) {
            nlObjPutUseViewMatrix(D_0c117380[D_0c2a4b90]);
            if (len < 400.0f) {
                if (D_0c2a4b98 == 0) {
                    D_0c2a4b98 = 1;
                    Sound_Request(0x211a9, 0);
                }
            } else if (D_0c2a4b98 == 1) {
                D_0c2a4b98 = 0;
                Sound_Request(0x311a9, 0);
            }
        }
        D_0c2a4b88 = (D_0c2a4b88 + 1) % 2;
        if (D_0c2a4b88 == 1) D_0c2a4b90 = (D_0c2a4b90 + 1) % D_0c0c7240;
    } else if (CourseMode == 1) {
        len = nlLength(&D_0c5e9fa8, &D_0c1775c0);
        if (len < 3000.0f) {
            nlObjPutUseViewMatrix(D_0c1173f8[D_0c2a4b90]);
            nlPushMatrix(0);
            nlTranslate(300.0f, 0.0f, 0.0f);
            nlObjPutUseViewMatrix(D_0c1173f8[D_0c2a4b90]);
            nlPopMatrix(1);
            if (len < 400.0f) {
                if (D_0c2a4b98 == 0) {
                    D_0c2a4b98 = 1;
                    Sound_Request(0x211a9, 0);
                }
            } else if (D_0c2a4b98 == 1) {
                D_0c2a4b98 = 0;
                Sound_Request(0x311a9, 0);
            }
        }
        D_0c2a4b88 = (D_0c2a4b88 + 1) % 2;
        if (D_0c2a4b88 == 1) D_0c2a4b90 = (D_0c2a4b90 + 1) % D_0c0c7244;
        len = nlLength(&D_0c5ecbb8, &D_0c1775c0);
        if (len < 3000.0f) {
            nlObjPutUseViewMatrix(D_0c117470[D_0c2a4b94]);
            nlPushMatrix(0);
            nlObjPutUseViewMatrix(D_0c117470[D_0c2a4b94]);
            nlPopMatrix(1);
            if (len < 400.0f) {
                if (D_0c2a4b9c == 0) {
                    D_0c2a4b9c = 1;
                    Sound_Request(0x211a9, 0);
                }
            } else if (D_0c2a4b9c == 1) {
                D_0c2a4b9c = 0;
                Sound_Request(0x311a9, 0);
            }
        }
        D_0c2a4b8c = (D_0c2a4b8c + 1) % 2;
        if (D_0c2a4b8c == 1) D_0c2a4b94 = (D_0c2a4b94 + 1) % D_0c0c7248;
    }
}

void Put_Transporter(void)
{
    int i;
    float len;

    for (i = 0; i < D_0c0c724c; i++) {
        len = nlLength(&D_0c1174e8[i].pos, &D_0c1775c0);
        if (len < 3000.0f) {
            nlPushUnitMatrix();
            nlTranslateV(&D_0c1174e8[i].pos);
            nlRotateAY(ANG(D_0c1174e8[i].ay));
            nlRotateAX(ANG(D_0c1174e8[i].ax));
            if (len > 500.0f) {
                nlObjPutUseViewMatrix(&D_0c4537f8);
                if (D_0c2a4c20[i] == 1) nlObjPutUseViewMatrix(&D_0c457018);
            } else {
                nlObjPutUseViewMatrix(&D_0c4573c8);
                if (D_0c2a4c20[i] == 1) nlObjPutUseViewMatrix(&D_0c45e598);
            }
            nlPopMatrix(1);
            D_0c2a4ba8[i]++;
            if (D_0c2a4ba8[i] > 50) {
                D_0c2a4c20[i] = (D_0c2a4c20[i] + 1) % 2;
                D_0c2a4ba8[i] = 0;
            }
        }
    }
}

void Put_Course_Obj_Fcv(void)
{
    float len = nlLength(&D_0c0c7250, &D_0c1775c0);

    if (len < 1500.0f) {
        nlPushUnitMatrix();
        nlTranslateV(&D_0c0c7250);
        nlTranslate(12.0f, 7.0f, -23.0f);
        nlRotateAY((unsigned short)D_0c0c7268);
        FcvPlay(D_0c9efe54, 14, (float)D_0c117650);
        nlPopMatrix(1);
        nlPushUnitMatrix();
        nlTranslateV(&D_0c0c725c);
        nlTranslate(-285.0f, 0.0f, -118.0f);
        nlRotateAY((unsigned short)D_0c0c726a);
        FcvPlay(D_0c9f173c, 15, (float)D_0c117650);
        nlPopMatrix(1);
    }
    D_0c117650 = (D_0c117650 + 1) % 10000;
}
