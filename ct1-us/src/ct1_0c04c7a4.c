/* Partial, not a build unit yet: 0C04C7A4-0C04DBA8, options +r01 -round=zero -extra=a=400. */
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

void putCourseGame(float dist)
{
    int i;
    VEC pt, proj;
    float d, far;

    D_0c2a4788 = 1.0f / nlFastSin(ANGLE(D_0c177624) + 1);
    getNearLineIndex(0, CourseSplineGet(0), CourseSplineNumGet(0), &D_0c2a4b80, &D_0c1775c0);
    Put_Course_Obj_Dist();
    switch (D_0c1ebf34) {
    case 9:
        for (i = 67; i < D_0c1231e8[D_0c117378][D_0c1ebf34] + 67; i++) {
            pt = D_0c1ec520[i].pos;
            nlProjectScreen3D(&pt, &proj);
            d = nlLength(&pt, &D_0c1775c0);
            if (D_0c0c71f8[i - 67] > d && CheckClipping(&pt, D_0c1ec520[i].radius)) gdc_CoursePut(i, 0, d);
        }
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 14:
        for (i = D_0c0c71bc[D_0c1ebf34]; i < D_0c1231e8[D_0c117378][D_0c1ebf34] + D_0c0c71bc[D_0c1ebf34]; i++) {
            pt = D_0c1ec520[i].pos;
            nlProjectScreen3D(&pt, &proj);
            d = nlLength(&pt, &D_0c1775c0);
            far = D_0c117338[D_0c1ebf34];
            if (far > d && CheckClipping(&pt, D_0c1ec520[i].radius)) gdc_CoursePut(i, 0, d);
        }
        break;
    default:
        d = 1000000.0f;
        pt = D_0c1ec520[D_0c117378].pos;
        nlProjectScreen3D(&pt, &proj);
        gdc_CoursePut(D_0c0c71bc[D_0c1ebf34], 0, d);
        break;
    }
}

void PutCourse_Sky(void)
{
    if (D_0c1ebf2c != 2) {
        if (D_0c2a4c98 != 2) {
            nlPushMatrix(0);
            nlTranslateV(&D_0c1775c0);
            nlScale(2.0f, 2.0f, 2.0f);
            nlSetScaleFactor(2.0f);
            nlObjPutUseViewMatrix(D_0c462b70);
            nlSetScaleFactor(2.0f);
            nlObjPutUseViewMatrix(D_0c46c730);
            do {                /* needed: keeps SHC from joining the two ends too early */
                nlPopMatrix(1);
                return;
            } while (0);
        }
    } else {
        if (D_0c1ebf34 != 0) {
            nlPushMatrix(0);
            nlTranslateV(&D_0c1775c0);
            nlScale(2.0f, 2.0f, 2.0f);
            nlSetScaleFactor(2.0f);
            nlObjPutUseViewMatrix(D_0c46c730);
            nlPopMatrix(1);
        }
    }
}

int findSplineSection(int *tbl, int *num, int *key)
{
    int lo = 0;
    int hi = *num - 1;
    int mid;

    while (lo <= hi) {
        mid = (lo + hi) / 2;
        if (tbl[mid] == *key) return mid;
        if (tbl[mid] < *key) lo = mid + 1;
        else hi = mid - 1;
    }
    if (mid > *num) return -1;
    if (tbl[mid] < *key) mid++;
    return mid;
}

void getPieceWindow(int *sec, int *tbl, int *num, int *num2, int max, int *start, int *end, int *count)
{
    if (*sec < 2) *start = (tbl[(*num + *sec - 2) % *num2] + 1) % max;
    else *start = (tbl[(*sec - 2) % *num2] + 1) % max;
    *end = tbl[(*sec + 1) % *num2];
    if (*end >= *start) *count = *end - *start + 1;
    else *count = *end - *start + max + 1;
}

/* 1 if a piece is near enough to draw, by the grid the car is in (pos is not used) */
int PutCourse_CheckPiece(int no, int grid, float dist, float sx, float r, int type, VEC *pos)
{
    int area;
    CAR *car = &D_0c176e4c;

    if (grid >= 0 && grid <= 25) {
        if (dist < 3000.0f) return 1;
        else return 0;
    }
    if (grid >= 26 && grid <= 50) {
        if (type == 1) {
            if (grid >= 42 && grid <= 45) {
                if (dist < 4200.0f) return 1;
                else return 0;
            }
            if (dist < 3000.0f) return 1;
            else return 0;
        }
        if (grid >= 43 && grid <= 49) {
            if (dist < 4000.0f) return 1;
            else return 0;
        }
        if (dist < 3000.0f) return 1;
        else return 0;
    }
    if (grid >= 58 && grid <= 78) {
        if (type == 0) {
            if (no == 35 && dist < 4500.0f) return 1;
            if ((no >= 51 && no <= 53) || no == 28) {
                if (dist < 4000.0f) return 1;
                else return 0;
            }
            if (dist < 3000.0f) return 1;
            else return 0;
        }
        if (dist < 3000.0f) return 1;
        else return 0;
    }
    if (grid >= 80 && grid <= 95) {
        if (dist < 2500.0f) return 1;
        else return 0;
    }
    if (grid >= 107 && grid <= 137) {
        if (no >= 69 && no <= 71 && type == 0) {
            if (dist < 3500.0f) return 1;
            else return 0;
        }
        if (dist < 2500.0f) return 1;
        else return 0;
    }
    if (grid >= 138 && grid <= 159) {
        if (type == 0) {
            if (no == 95 || no == 96 || no == 98 || no == 100 || no == 104 || no == 110 || no == 116) {
                if (dist < 7000.0f) return 1;
                else return 0;
            }
            if (dist < 4100.0f) return 1;
            else return 0;
        }
        if (no == 108 || no == 110) {
            if (dist < 6000.0f) return 1;
            else return 0;
        }
        if (dist < 3000.0f) return 1;
        else return 0;
    }
    if (grid >= 160 && grid <= 204) {
        if (type == 0) {
            if (no == 141 || no == 142) {
                if (dist < 4500.0f) return 1;
                else return 0;
            }
            if (no == 132) {
                if (dist < 4500.0f) return 1;
                return 0;
            } else if (no == 133) {
                if (dist < 5500.0f) return 1;
                else return 0;
            } else if (grid >= 181) {
                if (grid >= 189 && no == 151) {
                    if (dist < 3800.0f) return 1;
                    else return 0;
                }
                if (no == 145 || (no >= 147 && no <= 149)) {
                    if (dist < 3700.0f) return 1;
                    else return 0;
                } else {
                    if (dist < 3000.0f) return 1;
                    else return 0;
                }
            }
            if (dist < 3000.0f) return 1;
            else return 0;
        }
        if (no == 115 && dist < 3000.0f) return 1;
        if (dist < 2500.0f) return 1;
        else return 0;
    }
    if (grid >= 205 && grid <= 238) {
        if (grid == 225 && car->grid == 244 && type == 1 && dist < 3000.0f && car->pos.y < -500.0f) return 1;
        if (type == 1) return 0;
        if (dist < 4500.0f) return 1;
        else return 0;
    }
    if (grid >= 239 && grid <= 267) {
        if (grid == 243 && car->grid == 225 && type == 1 && car->pos.y < -500.0f) return 1;
        if (type == 0 && grid <= 244) {
            if (grid >= 240 && grid <= 241 && no == 153) {
                if (dist < 6000.0f) return 1;
                else return 0;
            }
            if (dist < 4500.0f) return 1;
            else return 0;
        }
        if (dist < 3000.0f) {
            if ((grid == 244 || car->grid == 244) && type == 1) {
                if (car->pos.y < -500.0f) return 1;
                else return 0;
            }
            return 1;
        }
        return 0;
    }
    if (grid >= 268 && grid <= 290) {
        if (dist < 3500.0f) return 1;
        else return 0;
    }
    if (grid >= 291 && grid <= 314) {
        if (dist < 3500.0f) return 1;
        else return 0;
    }
    if (grid >= 315 && grid <= 334) {
        if (dist < 3000.0f) return 1;
        else return 0;
    }
    if ((grid >= 335 && grid <= 354) || car->grid == 327 || car->grid == 328) {
        if (car->grid == 327 || car->grid == 328) {
            area = CheckAreaGrid(&car->pos, D_0c2a4b7c);
            if (area != -1) D_0c2a4b7c = area;
            if (D_0c2a4b7c == 23 || D_0c2a4b7c == 22) return 1;
        }
        if (grid >= 342 && grid <= 347) {
            if (((no >= 220 && no <= 222) || no == 224) && type == 0 && dist < 4500.0f) return 1;
            if (no == 207 && type == 1) return 1;
            if (dist < 2500.0f) return 1;
            else return 0;
        }
        if (dist < 2500.0f) return 1;
        else return 0;
    }
    if (grid >= 355 && grid <= 386) {
        if (grid >= 366 && grid <= 375 && dist < 2000.0f) return 1;
        else if (type == 0 && no == 235) {
            if (dist < 3500.0f) return 1;
            else return 0;
        }
        if (800.0f > _builtin_fabsf(sx) - r && dist < 2800.0f) return 1;
        else return 0;
    }
    if (dist < 3000.0f) return 1;
    else return 0;
}
