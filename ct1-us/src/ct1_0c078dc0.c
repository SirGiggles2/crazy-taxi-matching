/* @unit 0C078DC0-0C078E18 -align16 */
/* Second half of the nl projection file: the hand-written matrix routine at 0C078D50 ends the pool of the first half. */
typedef struct { int w0; int w4; float *cur; } NLSTACK;                /* matrix stack: cur is the top matrix */
typedef struct { char p0[0x1C]; float f1c; float f20; float f24; float scale; } NLDRAW;

extern float D_0c2b08b0[16];                    /* projection matrix */
extern NLSTACK D_0c2b06a0[], D_0c2b0694[];
extern NLDRAW D_0c2b5060;

void nlPushMatrix(float *m);
void nlMultiMatrix(float *m);
void nlMultiPushedMatrix(void);
void nlDecMatrixPtr(int n);

void nlMakeFastModelProjectMatrixVM(void)
{
    nlPushMatrix(D_0c2b08b0);
    nlMultiMatrix(D_0c2b06a0[0].cur);
    nlMultiMatrix(D_0c2b0694[0].cur);
    nlMultiPushedMatrix();
    nlDecMatrixPtr(1);
}

void nlSetScaleFactor(float scale)
{
    D_0c2b5060.scale = scale;
}
