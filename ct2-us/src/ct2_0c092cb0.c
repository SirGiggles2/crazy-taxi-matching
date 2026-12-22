/* @unit 0C092CB0-0C092DA8 -align16 +abs=_FUN_0c088092=0C088792 */
int nlInvLightVector(void);
int nlPushMatrix(int);
int nlPopMatrix(int);
int nlMultiMatrixRevOrder8(int);
int FUN_0c088090(int, int);
int FUN_0c088092(int, int, float);
struct v3p { int pad; float x; float y; float z; };

void US_0c092cb0(int a4)
{
    int t;
    t = *(int *)a4;
    if (t >= 0) {
        t = ((int *)a4)[1];
        if ((t & 0x2) == 0) {
            nlInvLightVector();
        }
        nlPushMatrix(0x0);
        nlMultiMatrixRevOrder8(0xC2BDE68);
        FUN_0c088090(a4, 0xC2BDB10);
        nlPopMatrix(0x1);
    }
}

void FUN_0c092600(int a4, float f4)
{
    int t;
    t = *(int *)a4;
    if (t >= 0) {
        t = ((int *)a4)[1];
        if ((t & 0x2) == 0) {
            nlInvLightVector();
        }
        nlPushMatrix(0x0);
        nlMultiMatrixRevOrder8(0xC2BDE68);
        FUN_0c088092(a4, 0xC2BDB10, f4);
        nlPopMatrix(0x1);
    }
}

void US_0c092d60(float x, float y, float z)
{
    ((struct v3p *)0x0C145AA0)->x = x;
    ((struct v3p *)0x0C145AA0)->y = y;
    ((struct v3p *)0x0C145AA0)->z = z;
}

void US_0c092d70(float x, float y, float z)
{
    ((struct v3p *)0x0C145AB0)->x = x;
    ((struct v3p *)0x0C145AB0)->y = y;
    ((struct v3p *)0x0C145AB0)->z = z;
}
