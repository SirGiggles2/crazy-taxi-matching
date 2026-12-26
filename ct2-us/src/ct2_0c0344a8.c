/* @unit 0C0344A8-0C0345F8 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C0344A8-0C0345F8: drawing a menu screen: its background and its frame at two depths, once half clear and
   once in a darker colour, and the page that is open in front of them. */

typedef struct {
    int tex;                    /* 00 */
    float x, y, z;              /* 04 */
    float w, h;                 /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int turn;                   /* 28 */
    float alpha;                /* 2C */
    int fade, attr;             /* 30 */
    int w38[6];
} SPR;

typedef struct { unsigned char w, h; short x; int attr, a, b; } PIC;

extern int D_0c1ea840;                  /* next step of the game */
extern SPR D_0c2a3908;
extern float D_0c2a3958;                /* depth the sprites are drawn at */
extern int D_0c2a395c;                  /* texture of the open page */
extern PIC D_0c0b8220, D_0c0b8230, D_0c0b8280;

void FUN_0c03346e(PIC *pic, SPR *spr, int tex, int attr);
void FUN_0c076230(float r, float g, float b);
void FUN_0c026ce6(void);

void FUN_0c03449c(void)
{
    float z = D_0c2a3958;

    if (D_0c1ea840 == 1) return;
    D_0c2a3958 = 100.0f;
    D_0c2a3908.alpha = 0.5f;
    FUN_0c03346e(&D_0c0b8220, &D_0c2a3908, 0, 0);
    D_0c2a3908.alpha = 0.0f;
    D_0c2a3958 = 99.0f;
    FUN_0c03346e(&D_0c0b8230, &D_0c2a3908, 54, 95);
    D_0c2a3908.alpha = 1.0f;
    D_0c2a3958 = z;
}

void FUN_0c0344f6(void)
{
    float z = D_0c2a3958;
    SPR save;

    save = D_0c2a3908;
    D_0c2a3958 = 1000.0f;
    D_0c2a3908.alpha = 0.5f;
    D_0c2a3908.attr |= 0x2000;
    FUN_0c076230(0.4f, 0.4f, 0.4f);
    FUN_0c03346e(&D_0c0b8220, &D_0c2a3908, 0, 0);
    D_0c2a3908.alpha = 1.0f;
    D_0c2a3958 = 999.0f;
    FUN_0c03346e(&D_0c0b8230, &D_0c2a3908, 54, 95);
    D_0c2a3908.alpha = 1.0f;
    FUN_0c026ce6();
    D_0c2a3958 = z;
    D_0c2a3908 = save;
}

void FUN_0c03457c(void)
{
    float z = D_0c2a3958;

    D_0c2a3958 = 99.0f;
    FUN_0c03346e(&D_0c0b8280, &D_0c2a3908, D_0c2a395c, 0);
    D_0c2a3958 = z;
}
