/* @unit 0C04E178-0C04E298 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C04E178-0C04E298: draw four extra building parts
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern float D_0c117654[3];
extern int D_0c5bde50[], D_0c5c55d8[];  /* models */
void nlPushMatrix(int m);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlScale(float x, float y, float z);
void nlSetScaleFactor(float s);
void nlObjPutUseViewMatrix(int *model);

void Put_Build_Patch(void)
{
    int i;

    nlPushMatrix(0);
    nlTranslate(-3666.0f, 103.5f, -3888.0f);
    nlRotateAY(0xC000);
    nlRotateAX(0x4AAA);
    nlScale(25.0f, 25.0f, 25.0f);
    nlSetScaleFactor(25.0f);
    nlObjPutUseViewMatrix(D_0c5bde50);
    nlPopMatrix(1);
    for (i = 0; i < 3; i++) {
        nlPushMatrix(0);
        nlTranslate(-3845.00977f, 118.668198f, D_0c117654[i]);
        nlRotateAY(0xC000);
        nlRotateAX(0xAAA);
        nlScale(7.0f, 3.5f, 3.5f);
        nlSetScaleFactor(7.0f);
        nlObjPutUseViewMatrix(D_0c5c55d8);
        nlPopMatrix(1);
    }
}
