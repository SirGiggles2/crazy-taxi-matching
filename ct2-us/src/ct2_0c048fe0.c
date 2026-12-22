/* @unit 0C048FE0-0C04B4F0 +res00 */
/* yam_course.c (the name is in its own error text at 0c10a40a): course manager, US 0C048FE0-0C04B4F0. */

typedef struct { float x, y, z; } VEC;

typedef struct {            /* one map object, 20 bytes */
    float r;                /* bounding radius */
    VEC pos;
    int id;                 /* -1 ends the list */
} MAPOBJ;

typedef struct {            /* player car */
    char pad0[124];
    VEC pos;                /* 124 */
    char pad1[112];
    unsigned short ang;     /* 248 */
} CAR;

typedef struct {            /* controller state */
    char pad0[16];
    unsigned int press;     /* 16 */
} PAD;

typedef struct {            /* run of objects drawn for one route, 12 bytes */
    int start;
    int num;
    float dist;
} OBJRUN;

extern float _builtin_sqrtf(float);

#define SQDIST(v) ((v).x * (v).x + (v).z * (v).z)

extern int D_0c1ea81c;              /* course mode */
extern int D_0c1ea840;              /* 0: demo camera */
extern int D_0c173d84;
extern MAPOBJ *D_0c1eae40;          /* map objects, kind 0 */
extern MAPOBJ *D_0c1eae44;          /* map objects, kind 1 */
extern CAR D_0c1739b4[];
extern VEC D_0c175e38;              /* eye position */
extern unsigned short D_0c175e50;   /* eye angle */
extern int D_0c175e58;
extern int D_0c175e5c;
extern int D_0c2aa3f4;
extern int D_0c09a87c[];

extern int D_0c2abfb4;              /* frame counter */
extern int D_0c2abfb8;              /* route number */
extern int D_0c2abfbc;
extern int D_0c2abfc0;
extern int D_0c2abfc4;              /* current area */
extern int D_0c2abfc8;
extern int D_0c2abfcc;
extern int D_0c2abfd0[15];          /* extra areas, -1 ends */
extern int D_0c2ac00c;
extern int D_0c2ac010;
extern int D_0c2ac014;
extern int D_0c2ac018;
extern short **D_0c2ac01c;          /* kind 0 lists by area */
extern short **D_0c2ac020;          /* kind 1 lists by area */
extern int D_0c2ac024;
extern int D_0c2ac030;
extern int D_0c2ac034;
extern float D_0c2ac038;
extern float D_0c2ac03c;
extern float D_0c2ac040;
extern float D_0c2ac044;
extern int D_0c2ac048;
extern int D_0c2ac04c;
extern int D_0c2ac050;
extern int D_0c2ac054;
extern short **D_0c2ac058;
extern short **D_0c2ac05c;
extern int D_0c2ac060;
extern int D_0c2ac064;
extern int D_0c2ac068;
extern int D_0c2ac06c;
extern int D_0c2ac070;
extern int D_0c2ac074;

extern OBJRUN D_0c1097a8[];
extern OBJRUN D_0c109850[];
extern int D_0c1098f8;
extern int D_0c109900[18];
extern int D_0c109948[22];
extern int D_0c1099a0[8];
extern int D_0c1099c0[19];
extern int D_0c109a0c;
extern int D_0c109a10[3];
extern int D_0c109a1c;
extern int D_0c109a20[38];
extern int D_0c109ab8[27];
extern int D_0c10a358[];
extern int D_0c10a394[];
extern short D_0c10a3d0[];
extern char D_0c10a3fc[], D_0c10a408[], D_0c10a420[], D_0c10a440[];
extern VEC D_0c10a468;
extern VEC D_0c10a474;
extern VEC D_0c10a480;
extern VEC D_0c10a48c;
extern int *D_0c12f010[38];
extern int *D_0c12f0a8[27];
extern int *D_0c12f114[];
extern int *D_0c12f150[];
extern unsigned short D_0c12f18c[];
extern float D_0c12f230;

extern int D_0c0f6398, D_0c12da74, D_0c12d9e4, D_0c12e464, D_0c12e504, D_0c0ff474;
extern int D_0c1012ac, D_0c1013ac;
extern short *D_0c12ddc4[], *D_0c12e114[], *D_0c12ebbc[], *D_0c12e860[], *D_0c12ef18[], *D_0c12eff0[];

extern int D_0c5c32b0[], D_0c5c3608, D_0c5c3b58[], D_0c5c40c0[], D_0c5c4450[], D_0c5f30c8[];
extern int D_0c5c4ba0, D_0c5c4fe0, D_0c5c5420, D_0c5c5878, D_0c5c60e0, D_0c5c6920, D_0c5c6d90, D_0c5c71d0;
extern int D_0c5c0000[], D_0c5c1958[], D_0c5c7610[], D_0c5c9c40[], D_0c5cb398[], D_0c5cbe90[], D_0c5cc360[];
extern int D_0c5ccb70[], D_0c5cd110[], D_0c5cd868[], D_0c5d0978[], D_0c5d0ed0[], D_0c5d1848[], D_0c5d1a18[];
extern int D_0c5d3328[], D_0c5d8dd0[], D_0c5e3758[], D_0c5ec3d8[], D_0c5ef500[];
extern int D_0c5f3468, D_0c5f6008, D_0c628d58, D_0c626438;

PAD *pdGetPeripheral(int port);
int FUN_0c01f368(int id, int kind, float dist);
int FUN_0c01f4ca(int id, int kind, float dist);
void FUN_0c026bd6(VEC *v);
void FUN_0c026c02(void);
void FUN_0c0271d8(int on);
int FUN_0c04ba04(VEC *pos);
int FUN_0c04ba42(VEC *pos);
void FUN_0c04b73c(void);
void FUN_0c04bb7e(void);
void FUN_0c04bcce(void);
void FUN_0c04bd0e(void);
void FUN_0c04bfe0(void);
void FUN_0c04c0c4(void);
int FUN_0c04c11c(void);
void FUN_0c04c354(void);
void FUN_0c04c544(void);
void FUN_0c04c5b0(void);
void FUN_0c04c5bc(void);
void FUN_0c04d3f8(int route);
int FUN_0c05beca(VEC *pos, float r);
void FUN_0c06f240(void);
void FUN_0c06f550(int a, int b, int c);
void FUN_0c0702f0(void);
void FUN_0c0704c0(int a, int b, int c, float d);
void ETD_EntryRecvFunc(int a, int b);
void nlLocate(int x, int y);
void nlPrintf(char *fmt, ...);
void FUN_0c072230(VEC *src, VEC *dst);
void FUN_0c072290(VEC *src, VEC *dst);
void FUN_0c072b60(int *m);
void FUN_0c073360(void);
void FUN_0c073a30(float x, float y, float z);
void FUN_0c073a60(VEC *pos);
float FUN_0c073c80(VEC *v);
void nlPopMatrix(int n);
void nlPushMatrix(int m);
void nlRotateAY(int ang);
void nlScale(float x, float y, float z);
void nlSubVector3op(VEC *dst, VEC *a, VEC *b);
void nlUnitMatrix(void);
void FUN_0c074f20(float a);
void FUN_0c075c60(int *obj);
void FUN_0c075d50(void);
void FUN_0c075d60(int *obj);
void thunk_FUN_0c0765b0(void);
void nlObjPutUseViewMatrix(int *obj);
void nlObjPutSetLightDirectionV(VEC *v);

void FUN_0c0491d8(void);
void FUN_0c0494a4(void);
void FUN_0c049418(void);
void FUN_0c049f58(void);
int FUN_0c04afec(MAPOBJ *a, MAPOBJ *b, VEC *pos, int dist);
int FUN_0c04b0ba(int area);
int FUN_0c04b0e4(int area);
int FUN_0c04b12a(int area);
void FUN_0c04b180(int route);
void FUN_0c04b1e6(void);
void FUN_0c04b32c(void);
void FUN_0c04b432(int *obj);
void FUN_0c04b4c4(int *obj);
void FUN_0c04b586(void);
void FUN_0c04b592(void);

void FUN_0c0491d8(void)
{
    int i;
    int mode;

    D_0c2abfb8 = -1;
    D_0c2ac070 = -1;
    D_0c2ac074 = -1;
    switch (mode = D_0c1ea81c) {
    case 0:
        D_0c2ac010 = (int)&D_0c0f6398;
        D_0c2ac024 = 212;
        D_0c2ac018 = (int)&D_0c12da74;
        D_0c2ac014 = (int)&D_0c12d9e4;
        D_0c2ac01c = D_0c12ddc4;
        D_0c2ac020 = D_0c12e114;
        D_0c2ac030 = 6;
        D_0c2ac034 = 6;
        D_0c2ac038 = -11907.4004f;
        D_0c2ac03c = -14630.5996f;
        D_0c2ac040 = 4431.4668f;
        D_0c2ac044 = 4202.5332f;
        D_0c2ac048 = 0;
        D_0c2ac04c = 0;
        D_0c2ac050 = 1;
        D_0c2ac054 = 1;
        D_0c2ac00c = 0;
        D_0c2ac058 = 0;
        D_0c2ac05c = 0;
        break;
    case 1:
        D_0c2ac010 = (int)&D_0c0ff474;
        D_0c2ac024 = 215;
        D_0c2ac018 = (int)&D_0c12e504;
        D_0c2ac014 = (int)&D_0c12e464;
        D_0c2ac01c = D_0c12e860;
        D_0c2ac020 = D_0c12ebbc;
        D_0c2ac030 = 5;
        D_0c2ac034 = 8;
        D_0c2ac038 = -8736.86035f;
        D_0c2ac03c = -11384.2002f;
        D_0c2ac040 = 3183.53198f;
        D_0c2ac044 = 2761.7876f;
        D_0c2ac048 = (int)&D_0c1013ac;
        D_0c2ac04c = (int)&D_0c1012ac;
        D_0c2ac050 = 54;
        D_0c2ac054 = 8;
        D_0c2ac00c = 0;
        D_0c2ac058 = D_0c12ef18;
        D_0c2ac05c = D_0c12eff0;
        FUN_0c04c5b0();
        break;
    case 2:
        D_0c2ac010 = 0;
        D_0c2ac024 = 1;
        D_0c2ac018 = 0;
        D_0c2ac014 = 0;
        D_0c2ac01c = 0;
        D_0c2ac020 = 0;
        D_0c2ac030 = 1;
        D_0c2ac034 = 1;
        D_0c2ac038 = 0.0f;
        D_0c2ac03c = 0.0f;
        D_0c2ac040 = 1.0f;
        D_0c2ac044 = 1.0f;
        D_0c2ac00c = 0;
    default:
        for (;;) {
            FUN_0c06f550(0xff606060, 0xff606060, 0xff606060);
            nlLocate(10, 30);
            nlPrintf(D_0c10a3fc);
            nlPrintf(D_0c10a408);
            nlPrintf(D_0c10a420);
            nlPrintf(D_0c10a440);
            FUN_0c06f240();
        }
    }
    D_0c2abfc4 = D_0c2abfc8 = D_0c2abfcc = -1;
    D_0c2ac064 = D_0c2ac068 = D_0c2ac06c = -1;
    for (i = 0; i < 15; i++) {
        D_0c2abfd0[i] = -1;
    }
    D_0c2ac060 = 0;
    D_0c2abfbc = 0;
    D_0c2abfc0 = 0;
    D_0c2abfb4 = 0;
    FUN_0c04b586();
}

void FUN_0c0494a4(void)
{
    int m;

    FUN_0c04c354();
    FUN_0c0702f0();
    ETD_EntryRecvFunc(8, 8);
    FUN_0c04bfe0();
    m = D_0c173d84;
    switch (D_0c1ea81c) {
    case 0:
        if (m == 1) {
            FUN_0c04b432(&D_0c5f3468);
        } else {
            FUN_0c04b432(&D_0c5f6008);
        }
        FUN_0c04bcce();
        FUN_0c04c544();
        FUN_0c04b592();
        FUN_0c049418();
        break;
    case 1:
        if (m == 1) {
            FUN_0c04b432(&D_0c628d58);
        } else {
            FUN_0c04b432(&D_0c626438);
        }
        FUN_0c04bcce();
        FUN_0c04bd0e();
        FUN_0c04c0c4();
        FUN_0c04c5bc();
        FUN_0c04b73c();
        FUN_0c049f58();
        break;
    case 2:
        D_0c2abfc4 = 1;
        D_0c2abfd0[0] = 1;
        FUN_0c04b4c4(&D_0c5c3608);
        if (D_0c2abfb8 < 0) {
            D_0c2abfb8 = 0;
        }
        FUN_0c04d3f8(D_0c2abfb8);
        FUN_0c04b32c();
        FUN_0c04bb7e();
        break;
    }
    D_0c2abfb4++;
}

void FUN_0c049418(void)
{
    VEC posa, posb;
    int unused[3];
    PAD *pad[4];
    VEC dir, d;
    unsigned short flag[394];
    VEC f;
    MAPOBJ *obja, *objb;
    float far, dist;
    int area, i;
    short *q;

    pad[0] = pdGetPeripheral(0);
    pad[1] = pdGetPeripheral(6);
    pad[2] = pdGetPeripheral(12);
    pad[3] = pdGetPeripheral(18);
    if (pad[0]->press & 32) {
    }

    if (D_0c1ea840 == 0) {
        if (D_0c175e50 > 0x2000 && D_0c175e50 < 0x6000) {
            far = 2250000.0f;
        } else {
            far = 25000000.0f;
        }
        if (D_0c2abfb4 > 3860 && D_0c2abfb4 < 3940) {
            far = 4000000.0f;
        }
        FUN_0c073360();
        dir = D_0c10a468;
        FUN_0c073a60(&D_0c1739b4->pos);
        nlRotateAY(D_0c1739b4->ang);
        FUN_0c073a30(0.0f, 0.0f, 0.0f);
        FUN_0c072230(&dir, &posa);
        FUN_0c073a30(0.0f, 0.0f, -700.0f);
        FUN_0c072230(&dir, &posb);
        nlPopMatrix(1);
        if (D_0c2abfb4 > 500 && D_0c2abfb4 < 580) {
            FUN_0c01f4ca(106, 0, -3000.0f);
            FUN_0c01f4ca(107, 0, -3000.0f);
            FUN_0c01f4ca(108, 0, -3000.0f);
        }
        if (D_0c2abfb4 > 540 && D_0c2abfb4 < 640) {
            FUN_0c01f4ca(182, 0, -3000.0f);
        }
    } else {
        nlSubVector3op(&dir, &D_0c1739b4->pos, &D_0c175e38);
        if (D_0c2aa3f4 == 0) {
            if (FUN_0c073c80(&dir) > 1000000.0f) {
                far = 1440000.0f;
            } else if (D_0c175e58 == 0) {
                far = 100000000.0f;
            } else if (D_0c175e50 > 0x1800 && D_0c175e50 < 0x7800) {
                far = 100000000.0f;
            } else {
                far = 6250000.0f;
            }
        } else {
            far = 6250000.0f;
        }
        FUN_0c073360();
        d = D_0c10a474;
        FUN_0c073a60(&D_0c1739b4->pos);
        nlRotateAY(D_0c1739b4->ang);
        FUN_0c073a30(0.0f, 0.0f, -100.0f);
        FUN_0c072230(&d, &posa);
        FUN_0c073a30(0.0f, 0.0f, -500.0f);
        FUN_0c072230(&d, &posb);
        nlPopMatrix(1);
    }

    nlPushMatrix(0);
    nlUnitMatrix();
    FUN_0c072b60(&D_0c175e5c);
    FUN_0c026bd6(&dir);
    FUN_0c072290(&dir, &dir);
    nlObjPutSetLightDirectionV(&dir);
    thunk_FUN_0c0765b0();
    FUN_0c075d50();

    obja = D_0c1eae40;
    objb = D_0c1eae44;
    area = D_0c2abfc4;
    if (area < 0) {
        FUN_0c04afec(obja, objb, &posa, 9000000);
    } else {
        for (q = D_0c2ac01c[area]; *q != -1; q++) {
            nlSubVector3op(&f, &obja[*q].pos, &posa);
            dist = SQDIST(f);
            if (FUN_0c05beca(&obja[*q].pos, obja[*q].r)) {
                if (dist < far) {
                    FUN_0c01f368(*q, 0, _builtin_sqrtf(dist));
                } else {
                    nlSubVector3op(&f, &obja[*q].pos, &posb);
                    FUN_0c01f4ca(*q, 0, _builtin_sqrtf(SQDIST(f)));
                }
            } else if (dist < 4000000.0f) {
                nlSubVector3op(&f, &obja[*q].pos, &posb);
                FUN_0c01f4ca(*q, 0, _builtin_sqrtf(SQDIST(f)) * 2.0f);
            }
        }
        for (i = 190; i < 300; i++) {
            flag[i] = 1;
        }
        for (q = D_0c2ac020[area]; *q != -1; q++) {
            nlSubVector3op(&f, &objb[*q].pos, &D_0c1739b4->pos);
            dist = SQDIST(f);
            if (FUN_0c05beca(&objb[*q].pos, objb[*q].r)) {
                if (dist < far) {
                    if (FUN_0c01f368(*q, 1, _builtin_sqrtf(dist))) {
                        flag[*q] = 0;
                    }
                } else {
                    nlSubVector3op(&f, &objb[*q].pos, &posb);
                    FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)));
                }
            } else if (dist < 4000000.0f) {
                nlSubVector3op(&f, &objb[*q].pos, &posb);
                FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)) * 2.0f);
            }
        }
        while (*++q != -2) {
            if (FUN_0c05beca(&objb[*q].pos, objb[*q].r)) {
                nlSubVector3op(&f, &objb[*q].pos, &posb);
                FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)));
            } else {
                nlSubVector3op(&f, &objb[*q].pos, &D_0c1739b4->pos);
                if (SQDIST(f) < 4000000.0f) {
                    nlSubVector3op(&f, &objb[*q].pos, &posb);
                    FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)) * 2.0f);
                }
            }
        }
        if (D_0c2abfc4 == 120 || D_0c2abfc4 == 135 || D_0c2abfc4 == 136 || D_0c2abfc4 == 137
            || D_0c2abfc4 == 138 || D_0c2abfc4 == 139 || D_0c2abfc4 == 140 || D_0c2abfc4 == 150
            || D_0c2abfc4 == 108 || D_0c2abfc4 == 109 || D_0c2abfc4 == 177 || D_0c2abfc4 == 178
            || D_0c2abfc4 == 179 || D_0c2abfc4 == 180 || D_0c2abfc4 == 181 || D_0c2abfc4 == 182
            || D_0c2abfc4 == 170 || D_0c2abfc4 == 171 || D_0c2abfc4 == 172 || D_0c2abfc4 == 173
            || D_0c2abfc4 == 174 || D_0c2abfc4 == 171 || D_0c2abfc4 == 170 || D_0c2abfc4 == 177
            || D_0c2abfc4 == 167 || D_0c2abfc4 == 168 || D_0c2abfc4 == 169 || D_0c2abfc4 == 110
            || D_0c2abfc4 == 111) {
            if (D_0c2abfc4 != 168 && D_0c2abfc4 != 169) {
                FUN_0c075d60(D_0c5d3328);
                FUN_0c075d60(D_0c5d8dd0);
                FUN_0c075d60(D_0c5e3758);
                if (D_0c2abfc4 != 178 && D_0c2abfc4 != 177 && D_0c2abfc4 != 170 && D_0c2abfc4 != 171
                    && D_0c2abfc4 != 172 && D_0c2abfc4 != 173 && D_0c2abfc4 != 174 && D_0c2abfc4 != 171
                    && D_0c2abfc4 != 170 && D_0c2abfc4 != 177 && D_0c2abfc4 != 167) {
                    FUN_0c075d60(D_0c5ef500);
                }
                if (flag[297]) {
                    FUN_0c075d60(D_0c5d1a18);
                }
            }
            if (D_0c2abfc4 != 110 && D_0c2abfc4 != 111) {
                FUN_0c075d60(D_0c5ec3d8);
            }
            if (flag[190]) {
                FUN_0c075d60(D_0c5cb398);
            }
            if (flag[191]) {
                FUN_0c075d60(D_0c5cbe90);
            }
            if (flag[192]) {
                FUN_0c075d60(D_0c5cc360);
            }
            if (flag[194]) {
                FUN_0c075d60(D_0c5ccb70);
            }
            if (flag[195]) {
                FUN_0c075d60(D_0c5cd110);
            }
            if (flag[196]) {
                FUN_0c075d60(D_0c5cd868);
            }
            if (flag[197]) {
                FUN_0c075d60(D_0c5d0978);
            }
            if (flag[199]) {
                FUN_0c075d60(D_0c5d0ed0);
            }
            if (flag[201]) {
                FUN_0c075d60(D_0c5d1848);
            }
            if (D_0c2abfc4 >= 120 && D_0c2abfc4 <= 150) {
                FUN_0c075d60(D_0c5c7610);
            } else {
                FUN_0c075d60(D_0c5c9c40);
            }
            if (D_0c173d84 == 1) {
                FUN_0c075d60(D_0c5c1958);
            } else {
                FUN_0c075d60(D_0c5c0000);
            }
        }
    }
    nlPopMatrix(1);
    FUN_0c026c02();
}

void FUN_0c049f58(void)
{
    VEC posa, posb, dir, d;
    short flag[444];
    VEC f, e;
    MAPOBJ *obja, *objb;
    float far, dist;
    int area, ina, inb, sub, n, i, id, cnt, ang;
    short *q, *p;
    int *t;
    MAPOBJ *o;

    if (D_0c1ea840 == 0) {
        if (D_0c2abfb4 < 4670) {
            if (D_0c175e50 > 0x2000 && D_0c175e50 < 0x6000) {
                far = 2250000.0f;
            } else {
                far = 25000000.0f;
            }
        } else {
            far = 25000000.0f;
        }
        FUN_0c073360();
        dir = D_0c10a480;
        FUN_0c073a60(&D_0c1739b4->pos);
        nlRotateAY(D_0c1739b4->ang);
        FUN_0c073a30(0.0f, 0.0f, -100.0f);
        FUN_0c072230(&dir, &posa);
        FUN_0c073a30(0.0f, 0.0f, -500.0f);
        FUN_0c072230(&dir, &posb);
        nlPopMatrix(1);

        if (D_0c2abfb4 > 2220 && D_0c2abfb4 < 2300) {
            FUN_0c01f4ca(25, 0, -2600.0f);
            FUN_0c01f4ca(26, 0, -2800.0f);
            FUN_0c01f4ca(27, 0, -3000.0f);
        }
        if (D_0c2abfb4 > 2360 && D_0c2abfb4 < 2450) {
            FUN_0c01f4ca(61, 1, -2600.0f);
            FUN_0c01f4ca(62, 1, -2600.0f);
        }
        if (D_0c2abfb4 > 4250 && D_0c2abfb4 < 4700) {
            FUN_0c01f4ca(115, 0, -2900.0f);
            FUN_0c01f4ca(108, 0, -2900.0f);
        }
        if (D_0c2abfb4 > 4560 && D_0c2abfb4 < 4900) {
            FUN_0c01f4ca(195, 1, -2800.0f);
            FUN_0c01f4ca(196, 1, -2800.0f);
            FUN_0c01f4ca(197, 1, -3000.0f);
        }
        if (D_0c2abfb4 > 1850 && D_0c2abfb4 < 2050) {
            FUN_0c01f4ca(54, 0, -2600.0f);
            FUN_0c01f4ca(59, 0, -2500.0f);
        }
    } else {
        nlSubVector3op(&dir, &D_0c1739b4[0].pos, &D_0c175e38);
        if (D_0c2aa3f4 == 0) {
            if (FUN_0c073c80(&dir) > 1000000.0f) {
                far = 1440000.0f;
            } else if (D_0c175e58 == 0) {
                far = 100000000.0f;
            } else if (D_0c175e50 > 0x1800 && D_0c175e50 < 0x7800) {
                far = 100000000.0f;
            } else {
                far = 6250000.0f;
            }
        } else {
            far = 6250000.0f;
        }
        FUN_0c073360();
        d = D_0c10a48c;
        FUN_0c073a60(&D_0c1739b4->pos);
        nlRotateAY(D_0c1739b4->ang);
        FUN_0c073a30(0.0f, 0.0f, -100.0f);
        FUN_0c072230(&d, &posa);
        FUN_0c073a30(0.0f, 0.0f, -500.0f);
        FUN_0c072230(&d, &posb);
        nlPopMatrix(1);
    }

    nlPushMatrix(0);
    nlUnitMatrix();
    FUN_0c072b60(&D_0c175e5c);
    FUN_0c026bd6(&dir);
    FUN_0c072290(&dir, &dir);
    nlObjPutSetLightDirectionV(&dir);
    thunk_FUN_0c0765b0();
    FUN_0c075d50();

    obja = D_0c1eae40;
    objb = D_0c1eae44;
    area = D_0c2abfc4;
    ina = FUN_0c04ba04(&D_0c175e38);
    inb = FUN_0c04ba42(&D_0c175e38);
    ang = FUN_0c04b0ba(area);
    sub = FUN_0c04b0e4(area);
    sub = sub + ang;
    if (FUN_0c04b12a(area)) {
        FUN_0c01f368(215, 0, 100.0f);
    }

    if (D_0c2abfcc == -1 && D_0c2abfbc > 0) {
        q = D_0c2ac058[D_0c2abfc8];
        FUN_0c0271d8(1);
        while (*q != -1) {
            FUN_0c01f368(*q++, 0, 100.0f);
        }
        FUN_0c0271d8(0);
    } else if (ina || inb) {
        if (ina) {
            for (i = 0; i < sizeof(D_0c1099a0) / sizeof(D_0c1099a0[0]); i++) {
                if (FUN_0c05beca(&obja[D_0c1099a0[i]].pos, obja[D_0c1099a0[i]].r)) {
                    FUN_0c01f368(D_0c1099a0[i], 0, 100.0f);
                }
            }
        } else {
            for (i = 0; i < sizeof(D_0c1099c0) / sizeof(D_0c1099c0[0]); i++) {
                if (FUN_0c05beca(&obja[D_0c1099c0[i]].pos, obja[D_0c1099c0[i]].r)) {
                    FUN_0c01f368(D_0c1099c0[i], 0, 100.0f);
                }
            }
        }
        q = D_0c2ac01c[area];
        while (*q != -1) {
            float dist;
            int i;
            nlSubVector3op(&d, &obja[*q].pos, &posa);
            dist = SQDIST(d);
            if (FUN_0c05beca(&obja[*q].pos, obja[*q].r)) {
                if (ina) {
                    for (i = 0; i < sizeof(D_0c1099a0) / sizeof(D_0c1099a0[0]); i++) {
                        if (D_0c1099a0[i] == *q) {
                            i = -1;
                            q++;
                            break;
                        }
                    }
                } else {
                    for (i = 0; i < sizeof(D_0c1099c0) / sizeof(D_0c1099c0[0]); i++) {
                        if (D_0c1099c0[i] == *q) {
                            i = -1;
                            q++;
                            break;
                        }
                    }
                }
                if (i < 0) {
                    continue;
                }
                if (dist < 1000000.0f) {
                    FUN_0c01f368(*q, 0, _builtin_sqrtf(dist));
                } else {
                    nlSubVector3op(&d, &obja[*q].pos, &posb);
                    FUN_0c01f4ca(*q, 0, _builtin_sqrtf(SQDIST(d)));
                }
            } else if (dist < 2560000.0f) {
                nlSubVector3op(&d, &obja[*q].pos, &posb);
                FUN_0c01f4ca(*q, 0, _builtin_sqrtf(SQDIST(d)) * 2.0f);
            }
            q++;
        }
        for (q = D_0c2ac020[area]; *q != -1; q++) {
            float dist;
            nlSubVector3op(&d, &objb[*q].pos, &posa);
            dist = SQDIST(d);
            if (FUN_0c05beca(&objb[*q].pos, objb[*q].r)) {
                if (dist < 1000000.0f) {
                    FUN_0c01f368(*q, 1, _builtin_sqrtf(dist));
                } else {
                    nlSubVector3op(&d, &objb[*q].pos, &posb);
                    FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(d)));
                }
            } else if (dist < 2560000.0f) {
                nlSubVector3op(&d, &objb[*q].pos, &posb);
                FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(d)) * 2.0f);
            }
        }
        while (*++q != -2) {
            if (FUN_0c05beca(&objb[*q].pos, objb[*q].r)) {
                nlSubVector3op(&d, &objb[*q].pos, &posb);
                FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(d)));
            } else {
                nlSubVector3op(&d, &objb[*q].pos, &posa);
                if (SQDIST(d) < 2560000.0f) {
                    nlSubVector3op(&d, &objb[*q].pos, &posb);
                    FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(d)) * 2.0f);
                }
            }
        }
    } else if (area < 0) {
        FUN_0c04afec(obja, objb, &posa, 6250000);
    } else {
        if (D_0c2abfcc != -1) {
            q = D_0c2ac05c[D_0c2abfcc];
            FUN_0c0271d8(1);
            if (D_0c2abfcc == 7 && D_0c175e38.y > -100.0f) {
                for (; *q != -1; q++) {
                    if ((D_0c09a87c[*q] == 410 || D_0c09a87c[*q] == 411) && FUN_0c05beca(&obja[*q].pos, obja[*q].r)) {
                        FUN_0c01f368(*q, 0, 100.0f);
                    } else {
                        FUN_0c01f4ca(*q, 0, 100.0f);
                    }
                }
            } else {
                for (q = D_0c2ac05c[D_0c2abfcc]; *q != -1; q++) {
                    nlSubVector3op(&f, &obja[*q].pos, &posa);
                    dist = SQDIST(f);
                    if (FUN_0c05beca(&obja[*q].pos, obja[*q].r) && dist < far) {
                        FUN_0c01f368(*q, 0, 100.0f);
                    }
                }
            }
            FUN_0c0271d8(0);
        }

        q = D_0c2ac01c[area];
        if (D_0c2abfc4 == 47 && D_0c175e38.y < -100.0f) {
            for (; *q != -1; q++) {
                if (*q == 46 || *q == 48) {
                    FUN_0c01f368(*q, 0, 100.0f);
                } else {
                    FUN_0c01f4ca(*q, 0, 200.0f);
                }
            }
        } else {
            if (sub) {
                t = D_0c12f114[D_0c12f18c[D_0c2abfc4 - 115]];
                cnt = D_0c10a358[D_0c12f18c[D_0c2abfc4 - 115]];
                for (i = 100; i < 200; i++) {
                    flag[i] = 0;
                }
                for (i = 0; i < cnt; i++) {
                    flag[t[i]] = 1;
                }
            }
            for (; *q != -1; q++) {
                float dist;
                nlSubVector3op(&f, &obja[*q].pos, &posa);
                dist = SQDIST(f);
                if (FUN_0c05beca(&obja[*q].pos, obja[*q].r)) {
                    if (dist < far) {
                        if (FUN_0c01f368(*q, 0, _builtin_sqrtf(dist))) {
                            flag[*q] = 0;
                        }
                    } else {
                        nlSubVector3op(&f, &obja[*q].pos, &posb);
                        FUN_0c01f4ca(*q, 0, _builtin_sqrtf(SQDIST(f)));
                    }
                } else if (dist < 2560000.0f) {
                    nlSubVector3op(&f, &obja[*q].pos, &posb);
                    FUN_0c01f4ca(*q, 0, _builtin_sqrtf(SQDIST(f)) * 2.0f);
                }
            }
            if (sub) {
                for (i = 0; i < sizeof(D_0c109a20) / sizeof(D_0c109a20[0]); i++) {
                    if (flag[D_0c109a20[i]]) {
                        if (FUN_0c05beca(&obja[D_0c109a20[i]].pos, obja[D_0c109a20[i]].r)) {
                            FUN_0c075d60(D_0c12f010[i]);
                        }
                    }
                }
            }
        }

        q = D_0c2ac020[area];
        if (D_0c2abfc4 == 47 && D_0c175e38.y < -100.0f) {
            for (; *q != -1; q++) {
                nlSubVector3op(&e, &objb[*q].pos, &posa);
                FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(e)));
            }
            q++;
            for (; *q != -2; q++) {
                nlSubVector3op(&f, &objb[*q].pos, &posa);
                FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)));
            }
        } else if (D_0c2abfc4 == 47 && FUN_0c04c11c()) {
            for (; *q != -1; q++) {
                nlSubVector3op(&f, &objb[*q].pos, &posa);
                FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)));
            }
            q++;
            for (; *q != -2; q++) {
                nlSubVector3op(&f, &objb[*q].pos, &posa);
                FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)));
            }
            for (q = D_0c10a3d0; *q != -1; q++) {
                if (FUN_0c05beca(&objb[*q].pos, objb[*q].r)) {
                    nlSubVector3op(&f, &objb[*q].pos, &posa);
                    if (FUN_0c01f368(*q, 1, _builtin_sqrtf(SQDIST(f)))) {
                    }
                }
            }
        } else {
            if (sub) {
                t = D_0c12f150[D_0c12f18c[D_0c2abfc4 - 115]];
                cnt = D_0c10a394[D_0c12f18c[D_0c2abfc4 - 115]];
                for (i = 200; i < 350; i++) {
                    flag[i] = 0;
                }
                for (i = 0; i < cnt; i++) {
                    flag[t[i]] = 1;
                }
            }
            for (; *q != -1; q++) {
                float dist;
                nlSubVector3op(&f, &objb[*q].pos, &posa);
                dist = SQDIST(f);
                if (FUN_0c05beca(&objb[*q].pos, objb[*q].r)) {
                    if (dist < far) {
                        if (*q == 234 || *q == 235 || *q == 197) {
                            dist *= 0.2f;
                        }
                        if (FUN_0c01f368(*q, 1, _builtin_sqrtf(dist))) {
                            flag[*q] = 0;
                        }
                    } else {
                        nlSubVector3op(&f, &objb[*q].pos, &posb);
                        FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)));
                    }
                } else if (dist < 2560000.0f) {
                    nlSubVector3op(&f, &objb[*q].pos, &posb);
                    FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)) * 2.0f);
                }
            }
            while (*++q != -2) {
                if (FUN_0c05beca(&objb[*q].pos, objb[*q].r)) {
                    nlSubVector3op(&f, &objb[*q].pos, &posb);
                    FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)));
                } else {
                    nlSubVector3op(&f, &objb[*q].pos, &D_0c1739b4->pos);
                    if (SQDIST(f) < 2560000.0f) {
                        nlSubVector3op(&f, &objb[*q].pos, &posb);
                        FUN_0c01f4ca(*q, 1, _builtin_sqrtf(SQDIST(f)) * 2.0f);
                    }
                }
            }
            if (sub) {
                for (i = 0; i < sizeof(D_0c109ab8) / sizeof(D_0c109ab8[0]); i = i + 1) {
                    if (flag[D_0c109ab8[i]]) {
                        o = &objb[D_0c109ab8[i]];
                        if (FUN_0c05beca(&o->pos, o->r)) {
                            FUN_0c075d60(D_0c12f0a8[i]);
                        }
                    }
                }
            }
        }
    }
    nlPopMatrix(1);
    FUN_0c026c02();
}

int FUN_0c04afec(MAPOBJ *a, MAPOBJ *b, VEC *pos, int range)
{
    VEC d;
    float far, dist, r;
    int i, n;

    n = i = 0;
    far = 16000000.0f;
    for (; a->id != -1; a++, i++) {
        nlSubVector3op(&d, &a->pos, pos);
        dist = SQDIST(d);
        if (dist < range) {
            FUN_0c01f368(i, 0, _builtin_sqrtf(dist));
            n++;
        }
    }
    i = 0;
    for (; b->id != -1; b++, i++) {
        nlSubVector3op(&d, &b->pos, pos);
        dist = SQDIST(d);
        if (b->r > 1400.0f) {
            r = far;
        } else {
            r = range;
        }
        if (dist < r) {
            FUN_0c01f368(i, 1, _builtin_sqrtf(dist));
            n++;
        }
    }
    return n;
}

int FUN_0c04b0ba(int area)
{
    int i;

    if (area < 121 || area > 173) {
        return 0;
    }
    for (i = 0; i < sizeof(D_0c109900) / sizeof(D_0c109900[0]); i++) {
        if (area == D_0c109900[i]) {
            return 1;
        }
    }
    return 0;
}

int FUN_0c04b0e4(int area)
{
    int i;

    if (area < 115 || area > 181) {
        return 0;
    }
    for (i = 0; i < sizeof(D_0c109948) / sizeof(D_0c109948[0]); i++) {
        if (area == D_0c109948[i]) {
            return 1;
        }
    }
    return 0;
}

int FUN_0c04b12a(int area)
{
    int i, found;

    found = 0;
    for (i = 0; i < D_0c109a0c; i++) {
        if (D_0c1099c0[i] == area) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        for (i = 0; i < D_0c109a1c; i++) {
            if (D_0c109a10[i] == area) {
                found = 1;
                break;
            }
        }
    }
    if (found) {
        return 1;
    }
    return 0;
}

void FUN_0c04b180(int route)
{
    if (route < 0 || route >= D_0c1098f8) {
        D_0c2abfb8 = 0;
    } else {
        D_0c2abfb8 = route;
    }
    D_0c2ac010 = 0;
    D_0c2ac024 = 1;
    D_0c2ac018 = D_0c2ac014 = 0;
    D_0c2ac01c = D_0c2ac020 = 0;
    D_0c2ac030 = D_0c2ac034 = 1;
    D_0c2ac038 = D_0c2ac03c = 0.0f;
    D_0c2ac040 = D_0c2ac044 = 1.0f;
    D_0c2ac048 = D_0c2ac04c = 0;
    D_0c2ac050 = D_0c2ac054 = 1;
    D_0c2ac058 = D_0c2ac05c = 0;
    FUN_0c04b586();
}

void FUN_0c04b1e6(void)
{
    VEC d, dir;
    OBJRUN *run;
    MAPOBJ *obj;
    int i, end;
    float range, dist;

    run = &D_0c1097a8[D_0c2abfb8];
    end = run->num;
    i = run->start;
    *(volatile int *)((char *)run + 8);
    end += i;
    for (; i < end; i++) {
        FUN_0c01f4ca(i, 0, _builtin_sqrtf(range));
    }
    if (D_0c109850[D_0c2abfb8].start != -1) {
        range = D_0c109850[D_0c2abfb8].dist;
        i = D_0c109850[D_0c2abfb8].start;
        end = i + D_0c109850[D_0c2abfb8].num;
        range *= range;
        for (obj = &D_0c1eae44[i]; i < end; obj++, i++) {
            nlSubVector3op(&d, &obj->pos, &D_0c1739b4->pos);
            dist = SQDIST(d);
            if (dist < range) {
                FUN_0c01f4ca(i, 1, _builtin_sqrtf(dist));
            }
        }
    }
}

void FUN_0c04b32c(void)
{
    VEC d, dir;
    OBJRUN *run;
    MAPOBJ *obj;
    int i, end;
    float range, dist;

    nlPushMatrix(0);
    nlUnitMatrix();
    FUN_0c072b60(&D_0c175e5c);
    FUN_0c026bd6(&dir);
    FUN_0c072290(&dir, &dir);
    nlObjPutSetLightDirectionV(&dir);
    thunk_FUN_0c0765b0();
    FUN_0c075d50();
    run = &D_0c1097a8[D_0c2abfb8];
    end = run->num;
    i = run->start;
    *(volatile int *)((char *)run + 8);
    end += i;
    for (; i < end; i++) {
        FUN_0c01f368(i, 0, _builtin_sqrtf(range));
    }
    if (D_0c109850[D_0c2abfb8].start != -1) {
        range = D_0c109850[D_0c2abfb8].dist;
        i = D_0c109850[D_0c2abfb8].start;
        end = i + D_0c109850[D_0c2abfb8].num;
        obj = D_0c1eae44;
        obj += i;
        range *= range;
        for (; i < end; obj++, i++) {
            nlSubVector3op(&d, &obj->pos, &D_0c1739b4->pos);
            dist = SQDIST(d);
            if (dist < range) {
                FUN_0c01f368(i, 1, _builtin_sqrtf(dist));
            }
        }
    }
    nlPopMatrix(1);
}

void FUN_0c04b432(int *obj)
{
    if (D_0c1ea81c == 1 && D_0c2abfcc == -1 && D_0c2abfbc > 0) {
        return;
    }
    nlPushMatrix(0);
    nlObjPutUseViewMatrix(obj);
    nlPopMatrix(1);
}

void FUN_0c04b4c4(int *obj)
{
    nlPushMatrix(0);
    switch (D_0c2abfb8) {
    case 4:
    case 6:
    case 11:
    case 12:
        FUN_0c0704c0(0xff000000, 0xff000000, 0xff000000, 100000.0f);
        nlPopMatrix(1);
        return;
    case 1:
        FUN_0c0704c0(0xffff0000, 0xffff0000, 0xffff0000, 100000.0f);
        FUN_0c073a30(0.0f, 0.0f, -2000.0f);
        nlRotateAY(0x1000);
        nlScale(2.0f, 2.0f, 2.0f);
        FUN_0c074f20(2.0f);
        break;
    case 0:
    case 2:
    case 3:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 13:
    default:
        FUN_0c073a60(&D_0c175e38);
        nlRotateAY(0x1000);
        break;
    }
    nlObjPutUseViewMatrix(obj);
    nlPopMatrix(1);
}

void FUN_0c04b586(void)
{
    D_0c12f230 = D_0c1739b4[0].pos.y;
}

void FUN_0c04b592(void)
{
    int i;
    int list[30];
    int *p;
    int *s;
    int area;

    if ((area = D_0c2abfc4, area) == 111 || area == 112) {
        FUN_0c075c60((int *)0x0c5c3b58);
    } else if (area == 118) {
        FUN_0c075c60((int *)0x0c5c40c0);
        nlObjPutUseViewMatrix((int *)0x0c5f30c8);
    } else if (area == 124) {
        FUN_0c075c60((int *)0x0c5c32b0);
    } else if (area == 148) {
        FUN_0c075c60((int *)0x0c5c4450);
    } else {
        s = D_0c2abfd0;
        list[0] = area;
        i = 1;
        while (*s != -1) {
            list[i] = *s;
            i++;
            s++;
        }
        list[i] = -1;
        for (p = list; *p != -1; p++) {
            switch (*p) {
            case 74:
                FUN_0c075c60((int *)0x0c5c32b0);
                break;
            case 108:
                FUN_0c075c60((int *)0x0c5c3b58);
                break;
            case 118:
                nlObjPutUseViewMatrix((int *)0x0c5f30c8);
                break;
            case 135:
                FUN_0c075c60((int *)0x0c5c40c0);
                break;
            case 151:
                FUN_0c075c60((int *)0x0c5c4450);
                break;
            }
        }
    }
    if (D_0c2abfc4 >= 190 && D_0c2abfc4 <= 211) {
        FUN_0c075c60((int *)0x0c5c4ba0);
        FUN_0c075c60((int *)0x0c5c4fe0);
        FUN_0c075c60((int *)0x0c5c5420);
        FUN_0c075c60((int *)0x0c5c5878);
        FUN_0c075c60((int *)0x0c5c60e0);
        FUN_0c075c60((int *)0x0c5c6920);
        FUN_0c075c60((int *)0x0c5c6d90);
        FUN_0c075c60((int *)0x0c5c71d0);
    }
}
