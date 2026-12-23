/* @unit 0C0522E8-0C052474 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0522E8-0C052474: turn the fare time, time bonus and drop-off rating of the screen display on and off
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c2a5210;          /* which parts are shown, one bit each */
extern float D_0c2a5234, D_0c2a5238, D_0c2a61ec, D_0c2a61f0, D_0c2a61f4, D_0c2a61f8, D_0c2a61fc;
extern int *D_0c2a6200, D_0c2a6438, D_0c2a6420, D_0c2a64f8, D_0c2a64f0, D_0c2a523c, D_0c2a651c, D_0c1ebf30, D_0c2a652c;
extern short D_0c2a6528;
extern float D_0c2a6530, D_0c2a6534;
void Sound_Request(int id, int a);

void End_Pass_Default_Sprite(void)
{
    D_0c2a5210 &= ~0x80;
}

void PTime_Pos_Set(float x, float y)
{
    D_0c2a5234 = x;
    D_0c2a5238 = y;
}

void PTime_Scale_Set(float x, float y)
{
    D_0c2a61ec = x;
    D_0c2a61f0 = y;
}

void PTime_Color_Set(float r, float g, float b)
{
    D_0c2a61f4 = r;
    D_0c2a61f8 = g;
    D_0c2a61fc = b;
}

void Pass_Rideoff(void)
{
    int *time;

    D_0c2a6438 = 3;
    D_0c2a6420 = 1;
    time = D_0c2a6200;
    if (*time % 60 != 59) *time = *time - *time % 60 + 59;
}

void Pass_Angry(void)
{
    D_0c2a64f8 = 1;
}

void Start_Time_Bonus(void)
{
    D_0c2a5210 |= 0x100;
    D_0c2a64f0 = 0;
}

void End_Time_Bonus(void)
{
    D_0c2a5210 &= ~0x100;
}

void Start_Time_Plus(void)
{
    D_0c2a5210 |= 0x200;
}

void End_Time_Plus(void)
{
    D_0c2a5210 &= ~0x200;
}

void Start_Pass_Judgement2(int sec)
{
    D_0c2a5210 |= 0x800;
    D_0c2a523c = sec;
    D_0c2a651c = 0;
}

void End_Pass_Judgement2(void)
{
    D_0c2a5210 &= ~0x800;
}

void Start_Pass_Judgement(int sec)
{
    if (D_0c1ebf30 == 2) return;
    D_0c2a5210 |= 0x400;
    D_0c2a523c = sec;
    D_0c2a651c = 0;
    D_0c2a6528 = 0;
    D_0c2a652c = 1;
    D_0c2a6530 = 0.5f;
    D_0c2a6534 = 0.0f;
    Sound_Request(0x405a9, 0);
}

void End_Pass_Judgement(void)
{
    D_0c2a5210 &= ~0x400;
}
