/* @unit 0C034B88-0C034EC8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C034B88-0C034EC8: the shining wall and the lines around the place where a customer wants to get off */
typedef struct { float x, y, z; } VEC;
typedef struct { int num; int color; VEC pt[13]; int flag; } AREA;
typedef struct { int num; VEC *pts; } GRIDAREA;
typedef struct { int i0[8]; int param; } TRI;

extern int D_0c1ebf30, MiniGame_No;
extern GRIDAREA *(*D_0c0ec7b8[])[];     /* the areas of a course */
extern float D_0c0ec710;            /* moves the picture on the wall and the lines */
extern TRI D_0c26fa38[];              /* the wall */
extern AREA D_0c271c18[];             /* the lines */
extern float D_0c26fa20;            /* how bright */
extern float D_0c26fa24;            /* height */
extern int D_0c26fa30;              /* the area that is built */
extern int D_0c2a5010;              /* 1 lines only */
void nlTriPutTextureInit(TRI *t, int tex, int n);
void nlTriPutSetAttrib(TRI *t, int a, int b, int c, float x, float y, float z, float w, float r, float g, float u, float v,
                       int d, int e, int f, int g2, int h, int n);
void nlTriPutSetAttribFaceColor(TRI *t, float r, float g, float b);
void nlTriPutSetPoint(TRI *t, int n, float x, float y, float z, float nx, float ny, float nz, float u, float v);
void nlTriPutSetClipping(TRI *t, float x, float y, float z, float r);
void nlMultiLineUseViewMatrixTrnsl(AREA *p);
void nlObjPutUseViewMatrix(TRI *t);
void nlPushMatrix(void *m);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);

#define AREAS (*D_0c0ec7b8[D_0c1ebf30])[MiniGame_No]

void PutKyakuStopArea(int no, int lines)
{
    float u = D_0c0ec710;
    float t;
    VEC *p, *top, *q;
    int num, i;

    if (D_0c26fa30 != no) {
        D_0c26fa30 = no;
        num = AREAS[no].num;
        D_0c26fa24 = 10.0f;
        if (D_0c2a5010 == 0) {
            p = top = AREAS[D_0c26fa30].pts;
            nlTriPutTextureInit(D_0c26fa38, -1, 0);
            nlTriPutSetAttrib(D_0c26fa38, 1, 0, -1, 1.0f, 0.8f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 0, 1, 1, 0, num * 2 + 2);
            nlTriPutSetClipping(D_0c26fa38, p->x, p->y, p->z, 2000.0f);
            {
                int *param = &D_0c26fa38->param;

                *param &= 0x03ffff3f;
                *param |= 0x300000c0;
            }
            nlTriPutSetPoint(D_0c26fa38, 0, top->x, top->y, top->z, 1.0f, 1.0f, 1.0f, u, 0.0f);
            nlTriPutSetPoint(D_0c26fa38, 1, top->x, top->y + D_0c26fa24, top->z, 1.0f, 1.0f, 1.0f, u, 0.98f);
            p++;
            u += 0.5f;
            for (i = 1; i < num; i++) {
                nlTriPutSetPoint(D_0c26fa38, i * 2, p->x, p->y, p->z, 1.0f, 1.0f, 1.0f, u, 0.0f);
                nlTriPutSetPoint(D_0c26fa38, i * 2 + 1, p->x, p->y + D_0c26fa24, p->z, 1.0f, 1.0f, 1.0f, u, 0.98f);
                u += 0.5f;
                p++;
            }
            nlTriPutSetPoint(D_0c26fa38, i * 2, top->x, top->y, top->z, 1.0f, 1.0f, 1.0f, u, 0.0f);
            nlTriPutSetPoint(D_0c26fa38, i * 2 + 1, top->x, top->y + D_0c26fa24, top->z, 1.0f, 1.0f, 1.0f, u, 0.98f);
        }
        q = AREAS[D_0c26fa30].pts;
        p = D_0c271c18->pt;
        top = p;
        D_0c271c18->num = num;
        D_0c271c18->color = 0xdf007f00;
        ((int *)D_0c271c18)[(num + 1) * 3 + 2] = 0;     /* the word behind the last point ends the lines */
        for (i = num; i; i--) *p++ = *q++;
        *p = *top;
    }
    t = D_0c0ec710;
    nlTriPutSetAttribFaceColor(D_0c26fa38, 0.0f, D_0c26fa20, 0.0f);
    D_0c271c18->color = (int)(D_0c26fa20 * 255.0f) << 8 | 0xdf000000;
    nlPushMatrix(0);
    if (D_0c2a5010 == 0) {
        nlObjPutUseViewMatrix(D_0c26fa38);
        nlTranslate(0.0f, t * 10.0f + 10.0f, 0.0f);
        for (i = lines; i; i--) {
            nlMultiLineUseViewMatrixTrnsl(D_0c271c18);
            nlTranslate(0.0f, 10.0f, 0.0f);
        }
    } else {
        nlTranslate(0.0f, 3.0f, 0.0f);
        nlMultiLineUseViewMatrixTrnsl(D_0c271c18);
    }
    nlPopMatrix(1);
}
