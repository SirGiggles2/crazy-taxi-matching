/* @unit 0C04C7A4-0C04D01C +r01 -round=zero -extra=a=400 +asmfunc=putCourseCity */
/* Crazy Taxi 1 US 0C04C7A4-0C04DBA8: the course pieces to draw in a frame */

typedef struct { float x, y, z; } VEC;
typedef struct { float radius; VEC pos; float pad; } PIECE;     /* one course piece, 20 bytes */
typedef struct {
    char pad00[0x60];
    int grid;           /* 0x60 */
    char pad64[0x14];
    VEC pos;            /* 0x78 */
} CAR;

extern int D_0c1ebf2c;                  /* CourseMode */
extern int D_0c1ebf34;                  /* MiniGame_No */
extern int D_0c117378;                  /* number of the course */
extern CAR D_0c176e4c;
extern VEC D_0c1775c0;                  /* the camera */
extern float D_0c177624;                /* its angle of view */
extern float D_0c2a4788;
extern int D_0c2a4b7c;                  /* area of the car */
extern int D_0c2a4b80;                  /* nearest point of the course line */
typedef struct { unsigned char no[96]; } AREA;          /* pieces of an area */
extern AREA *D_0c2a4b84;       /* pieces of the area */
extern int D_0c2a4c98;
extern int D_0c2a71f8;                  /* subway camera */
extern PIECE *D_0c1ec520, *D_0c1ec524;  /* pieces of kind 0 and 1 */
extern int D_0c0c71b8;
extern int D_0c0c71bc[];                /* first piece of a mini game */
extern float D_0c0c71f8[];
extern int D_0c0c7270, D_0c0c7274, D_0c0c7278;
extern int D_0c0f3290[380][34];         /* pieces by grid, kind 0 */
extern int D_0c0ffc70[380][34];         /* pieces by grid, kind 1 */
extern AREA D_0c110408[];      /* pieces by area, 96 each */
extern int D_0c117308[];
extern float D_0c117338[];
extern int D_0c123060[], D_0c123100[], D_0c123150[];
extern int *D_0c1231e8[];
extern int D_0c462b70[], D_0c46c730[];

int CourseSplineNumGet(int no);
VEC *CourseSplineGet(int no);
float getNearLineIndex(int mode, VEC *point, int num, int *index, VEC *pos);
void CourseObj_Init(void);
void Put_Course_Obj_Dist(void);
void Put_Build_Patch(void);
void nlPushMatrix(void *m);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void nlScale(float x, float y, float z);
void nlSetScaleFactor(float s);
void nlObjPutUseViewMatrix(int *model);
void nlProjectScreen3D(VEC *in, VEC *out);
float nlLength(VEC *a, VEC *b);
float nlFastSin(int ang);
int CheckClipping(VEC *p, float r);
int CheckAreaGrid(VEC *pos, int down);
int getAreaFromPos(VEC *pos, int down);
void gdc_CoursePut(int no, int type, float dist);

void PutCourse_Sky(void);
void putCourseSpline(float dist);
void putCourseCity(float dist);
void putCourseGame(float dist);
int findSplineSection(int *tbl, int *num, int *key);
void getPieceWindow(int *sec, int *tbl, int *num, int *num2, int max, int *start, int *end, int *count);
int PutCourse_CheckPiece(int no, int grid, float dist, float sx, float r, int type, VEC *pos);

#define ANGLE(deg) ((int)((deg) * 32768.0f / 360.0f + 0.5f) & 0xffff)

void PutCourse_Init(int course)
{
    D_0c117378 = course;
    D_0c2a4788 = 0.0f;
    D_0c2a4b7c = 0;
    getNearLineIndex(0, CourseSplineGet(0), CourseSplineNumGet(0), &D_0c2a4b80, &D_0c1775c0);
    CourseObj_Init();
}

void PutCourse(void)
{
    PutCourse_Sky();
    switch (D_0c1ebf2c) {
    case 0:
        putCourseSpline(3000.0f);
        break;
    case 1:
        putCourseCity(2500.0f);
        break;
    case 2:
        putCourseGame(3000.0f);
        break;
    }
}

/* a course along a line (dist is not used) */
void putCourseSpline(float dist)
{
    int sec, start, end, count;
    int i = 0;
    CAR *car = &D_0c176e4c;
    VEC pt, proj;
    int no;
    float d;

    D_0c2a4788 = 1.0f / nlFastSin(ANGLE(D_0c177624) + 1);
    getNearLineIndex(0, CourseSplineGet(0), CourseSplineNumGet(0), &D_0c2a4b80, &D_0c1775c0);
    if ((sec = findSplineSection(D_0c123060, &D_0c0c7270, &D_0c2a4b80)) == -1) return;
    getPieceWindow(&sec, D_0c123100, &D_0c0c7270, &D_0c0c7274, 255, &start, &end, &count);
    Put_Course_Obj_Dist();
    if (car->grid <= 50 || (car->grid >= 58 && car->grid <= 78) || (car->grid >= 117 && car->grid <= 122)
        || (car->grid >= 138 && car->grid <= 379)) {
        while (D_0c0f3290[car->grid][i] != -1) {
            no = D_0c0f3290[car->grid][i];
            pt = D_0c1ec520[no].pos;
            nlProjectScreen3D(&pt, &proj);
            d = nlLength(&pt, &D_0c1775c0);
            if (CheckClipping(&pt, D_0c1ec520[no].radius)) {
                if (PutCourse_CheckPiece(no, D_0c2a4b80, d, proj.x, D_0c1ec520[no].radius, 0, &pt) == 1) gdc_CoursePut(no, 0, d);
            }
            i++;
        }
    } else {
        while (i < count) {
            no = (start + i) % 255;
            pt = D_0c1ec520[no].pos;
            nlProjectScreen3D(&pt, &proj);
            d = nlLength(&pt, &D_0c1775c0);
            if (CheckClipping(&pt, D_0c1ec520[no].radius)) {
                if (PutCourse_CheckPiece(no, D_0c2a4b80, d, proj.x, D_0c1ec520[no].radius, 0, &pt) == 1) gdc_CoursePut(no, 0, d);
            }
            i++;
        }
    }
    getPieceWindow(&sec, D_0c123150, &D_0c0c7270, &D_0c0c7278, 240, &start, &end, &count);
    i = 0;
    if (car->grid <= 52 || (car->grid >= 150 && car->grid <= 155) || (car->grid >= 159 && car->grid <= 171)
        || (car->grid >= 205 && car->grid <= 300) || (car->grid >= 332 && car->grid <= 354)) {
        while (D_0c0ffc70[car->grid][i] != -1) {
            no = D_0c0ffc70[car->grid][i];
            pt = D_0c1ec524[no].pos;
            nlProjectScreen3D(&pt, &proj);
            d = nlLength(&pt, &D_0c1775c0);
            if (CheckClipping(&pt, D_0c1ec524[no].radius)) {
                if (PutCourse_CheckPiece(no, D_0c2a4b80, d, proj.x, D_0c1ec524[no].radius, 1, &pt) == 1) gdc_CoursePut(no, 1, d);
            }
            i++;
        }
    } else {
        while (i < count) {
            no = (start + i) % 240;
            pt = D_0c1ec524[no].pos;
            nlProjectScreen3D(&pt, &proj);
            d = nlLength(&pt, &D_0c1775c0);
            if (CheckClipping(&pt, D_0c1ec524[no].radius)) {
                if (PutCourse_CheckPiece(no, D_0c2a4b80, d, proj.x, D_0c1ec524[no].radius, 1, &pt) == 1) gdc_CoursePut(no, 1, d);
            }
            i++;
        }
    }
}

/* the city: the pieces are listed by area */
void putCourseCity(float dist)
{
    int i = 0;
    int type = 0;
    CAR *car = &D_0c176e4c;
    VEC pt, proj, unused;
    int area, no;
    float r, d;

    car->grid;          /* Sega loads the address and never uses it */
    Put_Course_Obj_Dist();
    area = getAreaFromPos(&D_0c1775c0, D_0c2a4b7c) >= 0 ? getAreaFromPos(&D_0c1775c0, D_0c2a4b7c) : 0;
    if (area == 76 || area == 77) Put_Build_Patch();
    D_0c2a4b84 = D_0c110408;
    D_0c2a4b84 += area;
    if (area == 20 || area == 24) dist = 2200.0f;
    while (D_0c2a4b84->no[i] != 254) {
        no = D_0c2a4b84->no[i];
        if (type == 0 && no == 255) {   /* pieces of kind 1 follow */
            type++;
            i++;
            continue;
        }
        if (type != 0) {
            pt = D_0c1ec524[no].pos;
            r = D_0c1ec524[no].radius;
        } else {
            pt = D_0c1ec520[no].pos;
            r = D_0c1ec520[no].radius;
        }
        nlProjectScreen3D(&pt, &proj);
        d = nlLength(&pt, &D_0c1775c0);
        if (dist > nlLength(&pt, &D_0c1775c0) && CheckClipping(&pt, r) && _builtin_fabsf(proj.x) < r + 1500.0f) {
            if (D_0c2a71f8 >= 1 && type == 0 && no >= 9 && no <= 28) gdc_CoursePut(no, type, d);
            if (type == 0 && no <= 8) gdc_CoursePut(no, type, d);
            if (D_0c2a71f8 != 2 && (type != 0 || (type == 0 && no >= 29))) gdc_CoursePut(no, type, d);
        }
        i++;
    }
    if (area == 5 || area == 6 || area == 50 || area == 51 || area == 62 || (area >= 13 && area <= 15)
        || (area >= 25 && area <= 28) || (area >= 36 && area <= 40)) {
        for (i = 0; i < D_0c0c71b8; i++) {
            if ((area >= 37 && area <= 40 && D_0c117308[i] != 109 && D_0c117308[i] != 110) || area < 37 || area > 40) {
                pt = D_0c1ec520[D_0c117308[i]].pos;
                gdc_CoursePut(D_0c117308[i], 0, nlLength(&pt, &D_0c1775c0));
            }
        }
    }
    if (area >= 67 && area <= 70) {
        pt = D_0c1ec524[111].pos;
        r = D_0c1ec524[111].radius;
        if (CheckClipping(&pt, r)) gdc_CoursePut(111, 1, nlLength(&pt, &D_0c1775c0));
    }
}
