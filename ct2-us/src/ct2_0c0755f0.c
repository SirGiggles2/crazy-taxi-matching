/* @unit 0C0755F0-0C075648 -align16 +res00 */
/* Second half of the nl projection file: the hand-written matrix routine at 0C075580 ends the pool of the first half. */
typedef struct { int w0; int w4; float *cur; } NLSTACK;                /* matrix stack: cur is the top matrix */
typedef struct { char p0[0x1C]; float f1c; float f20; float f24; float scale; } NLDRAW;

extern float D_0c2bddd0[16];                    /* projection matrix */
extern NLSTACK D_0c2bdbc4[], D_0c2bdbb8[];
extern NLDRAW D_0c2c3000;

void nlPushMatrix(float *m);
void nlMultiMatrix(float *m);
void FUN_0c072fe0(void);                        /* nlMultiPushedMatrix */
void FUN_0c073220(int n);                       /* nlDecMatrixPtr */

void nlMakeFastModelProjectMatrixVM(void)
{
    nlPushMatrix(D_0c2bddd0);
    nlMultiMatrix(D_0c2bdbc4[0].cur);
    nlMultiMatrix(D_0c2bdbb8[0].cur);
    FUN_0c072fe0();
    FUN_0c073220(1);
}

void FUN_0c074f20(float scale)                  /* nlSetScaleFactor */
{
    D_0c2c3000.scale = scale;
}
