/* @unit 0C0581D8-0C05831C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0581D8-0C05831C: drop the lowest of the 80 low scores, and set up the result screen sprite
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { int score, time; } LOWRANK;
typedef struct { char top[320]; LOWRANK low[80]; } TABLE;
typedef struct { char c[0x1e30]; TABLE table[1]; } SAVE;
extern SAVE D_0c2881f0;
extern int D_0c1ebf30;
extern SPR D_0c2a6c20;

void Result_Drop_Lowest_Rank(void)
{
    int i, low = 0;

    for (i = 1; i < 80; i++)
        if ((unsigned int)D_0c2881f0.table[D_0c1ebf30].low[low].time > (unsigned int)D_0c2881f0.table[D_0c1ebf30].low[i].time) low = i;
    if (low != 79) {
        for (i = low; i < 79; i++) {
            D_0c2881f0.table[D_0c1ebf30].low[i].score = D_0c2881f0.table[D_0c1ebf30].low[i + 1].score;
            D_0c2881f0.table[D_0c1ebf30].low[i].time = D_0c2881f0.table[D_0c1ebf30].low[i + 1].time;
        }
    }
    D_0c2881f0.table[D_0c1ebf30].low[79].score = 0;
    D_0c2881f0.table[D_0c1ebf30].low[79].time = 0;
}

void Init_Result_Standard_Sprite(void)
{
    D_0c2a6c20.x = 320.0f;
    D_0c2a6c20.y = 240.0f;
    D_0c2a6c20.z = 0.2f;
    D_0c2a6c20.w = 1.0f;
    D_0c2a6c20.h = 1.0f;
    D_0c2a6c20.u0 = 0.0f;
    D_0c2a6c20.v0 = 0.0f;
    D_0c2a6c20.u1 = 1.0f;
    D_0c2a6c20.v1 = 1.0f;
    D_0c2a6c20.turn = 0;
    D_0c2a6c20.attr = 10;
    D_0c2a6c20.alpha = 1.0f;
    D_0c2a6c20.fade = 2;
}
