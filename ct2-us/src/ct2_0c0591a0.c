/* @unit 0C0591A0-0C0592E0 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C0591A0-0C0592E0: put a mini game distance or combo record, centred.
 * From ct1_0c05fc1c.c (Crazy Taxi 1), whose first draft came from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern char *D_0c09e124;            /* text being built */
extern char D_0c10c700[], D_0c10c708[], D_0c10c70c[], D_0c10c710[], D_0c10c714[];
void FUN_0c028196(void);
void FUN_0c0281b6(char *s);
void FUN_0c0281d4(int n, int width);
float FUN_0c02806c(char *s);
void FUN_0c027fbe(float x, float y);
void FUN_0c02842e(char *s);

void FUN_0c058aa0(int x, int y, int dist, int unit)
{
    int whole, cent;
    float len;

    whole = (int)((float)dist * 0.01f);
    cent = dist % 100;
    FUN_0c028196();
    FUN_0c0281d4(whole, 0);
    FUN_0c0281b6(D_0c10c708);
    if (cent < 10) FUN_0c0281b6(D_0c10c700);
    FUN_0c0281d4(cent, 0);
    if (unit == 1) {
        FUN_0c0281b6(D_0c10c70c);
    } else if (unit == 2) {
        FUN_0c0281b6(D_0c10c710);
    }
    len = FUN_0c02806c(D_0c09e124);
    FUN_0c027fbe((float)x - len * 0.5f, (float)y);
    FUN_0c02842e(D_0c09e124);
}

void pfCrazyBoxRecordComboPut(int x, int y, int combo, int unit)
{
    float len;

    FUN_0c028196();
    FUN_0c0281d4(combo, 0);
    if (unit) FUN_0c0281b6(D_0c10c714);
    len = FUN_0c02806c(D_0c09e124);
    FUN_0c027fbe((float)x - len * 0.5f, (float)y);
    FUN_0c02842e(D_0c09e124);
}
