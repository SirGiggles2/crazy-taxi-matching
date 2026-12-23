/* @unit 0C05FC1C-0C05FD58 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05FC1C-0C05FD58: put a Crazy Box distance or combo record, centred
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern char *D_0c08cbe8;            /* text being built */
extern char D_0c0d1e8c[], D_0c0d1e94[], D_0c0d1e98[], D_0c0d1e9c[], D_0c0d1ea0[];
void pfCleanString(void);
void pfAddString(char *s);
void pfAddNumber(int n, int width);
float pfLength(char *s);
void pfLocate(float x, float y);
void pfPuts(char *s);
extern int D_0c29eec8;
float nlFraction(float f);

void pfCrazyBoxRecordDistPut(int x, int y, int unit, float dist)
{
    int whole, cent;
    float len;

    whole = (int)dist;
    cent = (int)(nlFraction(dist) * 100.0f);
    pfCleanString();
    pfAddNumber(whole, 0);
    pfAddString(D_0c0d1e94);
    if (cent < 10) pfAddString(D_0c0d1e8c);
    pfAddNumber(cent, 0);
    if (unit) {
        if (D_0c29eec8 == 1) {
            pfAddString(D_0c0d1e98);
        } else {
            pfAddString(D_0c0d1e9c);
        }
    }
    len = pfLength(D_0c08cbe8);
    pfLocate((float)x - len * 0.5f, (float)y);
    pfPuts(D_0c08cbe8);
}

void pfCrazyBoxRecordComboPut(int x, int y, int combo, int unit)
{
    float len;

    pfCleanString();
    pfAddNumber(combo, 0);
    if (unit) pfAddString(D_0c0d1ea0);
    len = pfLength(D_0c08cbe8);
    pfLocate((float)x - len * 0.5f, (float)y);
    pfPuts(D_0c08cbe8);
}
