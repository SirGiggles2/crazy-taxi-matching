/* @unit 0C05FD58-0C05FDD8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05FD58-0C05FDD8: loads the textures of a group of people
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c0d1ea8[];
extern void **D_0c133e3c[];
extern char D_0c140570[];
void nlObjPutLoadTexture(void *obj, void *list);

void LoadGroupTexture(int no)
{
    int first, last, i, j;

    if (no == 6) {
        first = 0;
        last = 6;
    } else {
        first = no;
        last = no + 1;
    }
    for (i = first; i < last; i++) {
        for (j = 0; j < D_0c0d1ea8[i]; j++) nlObjPutLoadTexture(D_0c133e3c[i][j], D_0c140570);
    }
}
