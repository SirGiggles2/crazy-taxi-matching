/* Straight-line functions with calls and guards (batch gen_amu): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

int nlMultiMatrix8(int);
int nlOuterProduct(int, int, int, float, float, float);
struct mv3 { int w[3]; };
void MultiRot4Vec(struct mv3 *v, float f4, float f5, float f6);

struct mrow { struct mv3 v; int w; };
extern struct mmat { struct mrow r[4]; } MultiMat;
void MultiRot4Vec(struct mv3 *v, float f4, float f5, float f6)
{
    int p;

    nlOuterProduct((int)v + 12, (int)v, (int)&MultiMat, f4, f5, f6);
    p = (int)&MultiMat.r[1];
    *(struct mv3 *)p = v[1];
    p += 16;
    *(struct mv3 *)p = v[0];
    p -= 32;
    nlMultiMatrix8(p);
}
