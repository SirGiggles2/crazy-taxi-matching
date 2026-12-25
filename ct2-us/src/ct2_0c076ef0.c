/* @unit 0C076EF0-0C076F84 +r13 -align16 -macsave=1 +abs=_FUN_0c0867b0=0C086EB0 */
/* The NAOMI library: draw a model with the current matrix, or with its own. */

extern int D_0c2bdb10[], D_0c2bde68[];
void nlPushMatrix(const void *m);
void nlPopMatrix(int n);
void nlMultiMatrixRevOrder8(const void *m);
void FUN_0c0767c0(int n);
void FUN_0c0867b0(int *m, int *view);

void FUN_0c0767f0(int *m)
{
    int n;

    n = *m;
    if (n >= 0) {
        nlPushMatrix(0);
        nlMultiMatrixRevOrder8(D_0c2bde68);
        FUN_0c0867b0(m, D_0c2bdb10);
        nlPopMatrix(1);
    }
}

void FUN_0c076830(int *m)
{
    int n;

    n = *m;
    if (n >= 0) {
        FUN_0c0767c0(n);
        FUN_0c0867b0(m, D_0c2bdb10);
        nlPopMatrix(1);
    }
}
