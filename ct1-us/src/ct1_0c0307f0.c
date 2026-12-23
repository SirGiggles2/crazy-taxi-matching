/* @unit 0C0307F0-0C030868 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0307F0-0C030868: which landmark sign is showing
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c1ebf30, D_0c26c0a0, D_0c0ec098, D_0c0ec09c;

void InitLandmark(void)
{
    D_0c26c0a0 = -1;
    D_0c0ec09c = 3;
    D_0c0ec098 = -1;
}

void SetLandmark(int mark)
{
    int now;

    if (D_0c1ebf30 == 2) return;
    if (D_0c0ec09c != 4) D_0c0ec09c = mark;
    now = D_0c26c0a0;
    if (mark == 0) {
        if (now > 4) {
            D_0c26c0a0 = 5;
        } else if (now > 0) {
            D_0c26c0a0 = 3;
        }
        D_0c0ec09c = 4;
    } else if (mark == 3 || mark == 2) {
        if (now > 0 && now < 3) D_0c26c0a0 = 3;
    }
}
