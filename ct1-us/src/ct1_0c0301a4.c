/* @unit 0C0301A4-0C03022C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0301A4-0C03022C: run a function on every object of a group; load four models' textures.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/game_f.c and gen_f.c (European release). */

extern int D_0c0d1ea8[];
extern void **D_0c133e3c[];
extern int D_0c140570[];
extern int D_0c0e93c8[], D_0c0e9a10[], D_0c0ea130[], D_0c0ea510[];
void D_0c079a00(void *obj, void *tex);     /* nlObjPutLoadTexture */

void ChangeObjGroup(int group, void (*func)(void *))
{
    int i;

    for (i = 0; i < D_0c0d1ea8[group]; i++) {
        func(D_0c133e3c[group][i]);
    }
}

void PatchPolygon(void)
{
    D_0c079a00(D_0c0e93c8, D_0c140570);
    D_0c079a00(D_0c0e9a10, D_0c140570);
    D_0c079a00(D_0c0ea130, D_0c140570);
    D_0c079a00(D_0c0ea510, D_0c140570);
}
