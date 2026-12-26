/* @unit 0C040B70-0C040E40 -macsave=1 +res00 */
/* Moves a height up and down in time with a frame counter: a jump arc (half a sine wave) after a random or given wait, plus a pull that follows the player's speed. */

typedef struct {
    char pad[0x160];
    float speed;
} CAR;

extern CAR D_0c1739b4[];
extern int D_0c2a98d8;      /* frames since the move began */
extern float D_0c2a98e0;    /* height */

extern int FUN_0c062270(void);      /* random number */
extern float FUN_0c072140(int ang); /* sine */

void FUN_0c040f22(float base, int step, float amp, float limit);
void FUN_0c040fb4(float base, int step, float amp, float limit);

void FUN_0c040d68(void)
{
    CAR *car = D_0c1739b4;

    if (car->speed > 4.0f) {
        D_0c2a98e0 += (car->speed - 4.0f) * 0.01f;
    }
}

void FUN_0c040d90(int unused, int level)
{
    if (level < 0) level = 0;
    FUN_0c040f22(8.0f, 16, (float)(FUN_0c062270() + level) * 8.0f, 1.0f);
    D_0c2a98d8++;
}

void FUN_0c040dc8(int unused, int level)
{
    if (level < 0) level = 0;
    FUN_0c040f22(3.0f, 8, (float)(FUN_0c062270() + level) * 1.0f, 1.0f);
    D_0c2a98d8++;
}

void FUN_0c040e02(int unused, int level)
{
    if (level < 0) level = 0;
    FUN_0c040f22(6.0f, 8, (float)(FUN_0c062270() + level) * 6.0f, 1.0f);
    D_0c2a98d8++;
}

void FUN_0c040e3a(int unused, int level)
{
    if (level < 0) level = 0;
    else if (level > 2) level = 2;
    FUN_0c040f22(1.0f, 16, 0.0f, 0.2f);
    D_0c2a98d8++;
}

void FUN_0c040e5c(int unused, int level)
{
    if (level < 0) level = 0;
    else if (level > 2) level = 2;
    FUN_0c040fb4(-6.0f, 16, -1.0f - (float)level, -0.05f);
    D_0c2a98d8++;
}

void FUN_0c040ec4(int unused, int level)
{
    if (level < 0) level = 0;
    else if (level > 2) level = 2;
    FUN_0c040fb4(-9.0f, 16, -0.1f - (float)level, -0.05f);
    D_0c2a98d8++;
}

void FUN_0c040efe(int unused, int level)
{
    if (level < 0) level = 0;
    else if (level > 2) level = 2;
    FUN_0c040fb4(-3.0f, 8, 0.0f, -0.05f);
    D_0c2a98d8++;
}

void FUN_0c040f22(float base, int step, float amp, float limit)
{
    int ang;
    float move;

    ang = (D_0c2a98d8 * 0x8000) / step + 0xC000;
    if (ang > 0x14000) ang = 0x14000;
    move = base + amp * (FUN_0c072140(ang) + 1.0f) * 0.5f;
    if (move > limit) {
        D_0c2a98e0 += move;
    } else {
        D_0c2a98e0 += limit;
    }
}

void FUN_0c040fb4(float base, int step, float amp, float limit)
{
    int ang;
    float move;

    if (D_0c2a98d8 <= 1) D_0c2a98e0 += base;
    ang = (D_0c2a98d8 * 0x8000) / step + 0x4000;
    if (ang > 0xC000) ang = 0xC000;
    move = amp * (FUN_0c072140(ang) + 1.0f) * 0.5f;
    if (move < limit) {
        D_0c2a98e0 += move;
    }
}
