/* Partial CT2 0C0581EC-0C0582B4. R03 -macsave=1 +res00. Address of D_0c2a274c uses R0 instead of R3. */
/* Request rumble. Adapted from CT1 ndPuru2Start.
 * CT2 US 0C05820C-0C058230 adds two guards. Pool 0C058278-0C0582B4. */
extern int D_0c1ea840, D_0c1ea844, D_0c2aa3f0, D_0c2a274c[];
extern char D_0c28cea0;
extern int D_0c2b1538, D_0c2b1510;
extern int D_0c130634, D_0c130638, D_0c13063c, D_0c130640;

void FUN_0c057aec(int port, unsigned int kind, int n)
{
    if ((D_0c1ea840 == 1 && D_0c1ea844 == 1) || (D_0c1ea840 == 3 && D_0c1ea844 == 1)) {
        if (D_0c2aa3f0 == 1) return;
        if (D_0c28cea0 != 0) {
            if (D_0c2a274c[0] != 0) {
                if (kind != 1) return;
            }
            if (D_0c2b1538 != 0) return;
            if (kind == 0x10000000 || D_0c2b1510 != 0x10000000) {
                D_0c2b1538 |= kind;
                if (kind == 0x10000000) {
                    D_0c130634 = n;
                } else if (kind == 0x1000000) {
                    D_0c130638 = n;
                } else if (kind == 0x1000) {
                    D_0c13063c = n;
                } else if (kind == 0x10000) {
                    D_0c130640 = n;
                }
            }
        }
    }
}
