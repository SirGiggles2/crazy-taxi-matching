/* @unit 0C034A88-0C034B88 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C034A88-0C034B88: the pulsing colour of the passenger stop area.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/game_p.c and game_c.c (European release). */

extern float D_0c0ec710;            /* phase */
extern int D_0c0ec714;              /* angle */
extern int D_0c0ec718;              /* step, 0 to 14 */
extern float D_0c26fa20;            /* colours */
extern float D_0c26fa28;
extern float D_0c26fa2c;
extern int D_0c26fa30;
extern int D_0c1ebf2c;
extern int D_0c1ebf34;
float nlFraction(float x);
float nlFastSin(int ang);

void ExecKyakuArea(void)
{
    D_0c0ec710 = nlFraction(D_0c0ec710 + 0.05f);
    D_0c0ec714 += 0x800;
    D_0c26fa20 = nlFastSin(D_0c0ec714) * 0.25f + 0.5f;
    if (D_0c1ebf2c == 2 && D_0c1ebf34 == 19) {
        if (D_0c0ec718 < 2) {
            D_0c26fa28 = nlFastSin(D_0c0ec714) * 0.25f + 0.5f;
        } else if (D_0c0ec718 < 4) {
            D_0c26fa20 = nlFastSin(D_0c0ec714) * 0.25f + 0.5f;
        } else {
            D_0c26fa2c = nlFastSin(D_0c0ec714) * 0.25f + 0.5f;
        }
        D_0c0ec718 = (D_0c0ec718 + 1) % 15;
    } else {
        D_0c26fa20 = nlFastSin(D_0c0ec714) * 0.25f + 0.5f;
    }
}

void InitKyakuStopArea(void)
{
    D_0c26fa30 = -1;
}
