/* @unit 0C0762A0-0C076428 +r13 -align16 -macsave=1 +asmfunc=FUN_0c075c90 */
/* FUN_0c075c90 is kept as the game's own bytes: the C does the same, but Sega takes two addresses in the other order. */
/* The NAOMI library: the cheap shadows (kmSetCheapShadowMode): their mode, and drawing a model's shadow volume. */

typedef int Sint32;
typedef unsigned int Uint32;

typedef struct {
    Sint32 flag;                    /* below 0: nothing to draw */
    Sint32 pad[5];
    Uint32 tex;
} NLMODEL;

extern Uint32 *D_0c2cee9c;          /* the draw lists */
extern Uint32 D_0c2c23a0[2];
extern Uint32 D_0c2bdb10, D_0c2bdb14, D_0c2bdb18;
extern Sint32 D_0c2bdf2c;           /* which volume, as bits 29 to 31 */
extern Sint32 D_0c2bdf30;

void kmSetCheapShadowMode();
void FUN_0c0767b0(NLMODEL *m);
void FUN_0c0767c0(NLMODEL *m);
void FUN_0c087480(NLMODEL *m, Uint32 *param, Sint32 add, Sint32 mode);
void nlPopMatrix(Sint32 n);
void FUN_0c075bd0(Sint32 n);
void FUN_0c075c00(Sint32 n);
void FUN_0c075c90(NLMODEL *m, Sint32 add);

void FUN_0c075ba0(void)
{
    kmSetCheapShadowMode();
    FUN_0c075bd0(1);
    FUN_0c075c00(1);
}

void thunk_kmSetCheapShadowMode(Sint32 depth)
{
    kmSetCheapShadowMode(depth);
}

void FUN_0c075bd0(Sint32 n)
{
    if (n != 2) {
        n = 1;
    }
    D_0c2bdf2c = n << 29;
}

Sint32 FUN_0c075bf0(void)
{
    return D_0c2bdf2c >> 29;
}

void FUN_0c075c00(Sint32 n)
{
    if (n != -1) {
        n = 1;
    }
    D_0c2bdf30 = n;
}

Sint32 FUN_0c075c10(void)
{
    return D_0c2bdf30;
}

void FUN_0c075c20(NLMODEL *m)
{
    FUN_0c0767b0(m);
    FUN_0c075c90(m, 0);
}

void FUN_0c075c40(NLMODEL *m)
{
    FUN_0c0767b0(m);
    FUN_0c075c90(m, -1);
}

void FUN_0c075c60(NLMODEL *m)
{
    FUN_0c0767c0(m);
    FUN_0c075c90(m, 0);
}

void FUN_0c075c80(NLMODEL *m)
{
    FUN_0c0767c0(m);
    FUN_0c075c90(m, -1);
}

void FUN_0c075c90(NLMODEL *m, Sint32 add)
{
    Uint32 tex, area;

    tex = m->tex;
    if (m->flag >= 0 && tex != 0) {
        area = D_0c2cee9c[1] >> 24;
        *(Uint32 *)0xFF000038 = area;
        *(Uint32 *)0xFF00003C = area;
        tex |= D_0c2c23a0[0];
        tex &= 0x30000;
        tex |= 0x818C0000;
        D_0c2bdb10 = tex;
        D_0c2bdb14 = 0;
        D_0c2bdb18 = D_0c2bdf2c;
        FUN_0c087480(m, &D_0c2bdb10, add, D_0c2bdf30);
    }
    nlPopMatrix(1);
}
