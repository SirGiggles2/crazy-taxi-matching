/* @unit 0C050CA8-0C051254 @data 0C0CF69C-0C0CF6A8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C050CA8-0C051254: set up and draw the pictures of the driver select screen
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { float x, y, z; } VEC;
extern SPR D_0c2a5018;              /* bar */
extern SPR D_0c2a5050;              /* panel */
extern SPR D_0c2a5088;              /* car icon */
extern SPR D_0c2a50c0;              /* driver tile */
extern SPR D_0c2a50f8;              /* front */
extern float D_0c2a5130, D_0c2a5134, D_0c2a5138, D_0c2a513c;
extern int *D_0c2a514c;             /* driver picked */
extern int D_0c2a51cc;              /* step */
extern int D_0c2a51f4;
extern int *D_0c12f1a4[], *D_0c12f1d4[], *D_0c12f2d0[], *D_0c12f2e0[], D_0c12f430[];
void D_0c07d018(SPR *s);
void HomingPosX(float *x, float rate, float to);
void menuPutHelpBar(float x, float y, int n);
void selectInitBarSprite(void);
void selectInitPanelSprite(void);
void selectInitIconSprite(void);
void selectInitTileSprite(void);
void selectInitFrontSprite(void);
void selectDrawBar(void);
void selectDrawPanels(void);
void selectDrawCarIcons(void);
void selectDrawDriverTiles(void);
void selectPutHelpBar(void);

void selectInitSprites(void)
{
    selectInitBarSprite();
    selectInitPanelSprite();
    selectInitIconSprite();
    selectInitTileSprite();
    selectInitFrontSprite();
}

void selectInitBarSprite(void)
{
    SPR *s = &D_0c2a5018;

    s->tex = 98;
    s->z = 501.0f;
    s->x = 0.0f;
    s->y = 0.0f;
    s->w = 40.0f;
    s->h = 8.5f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->turn = 0;
    s->attr = 5;
    s->alpha = 1.0f;
    s->fade = 2;
}

void selectInitPanelSprite(void)
{
    SPR *s = &D_0c2a5050;

    s->y = 72.0f;
    s->z = 500.9f;
    s->w = 1.0f;
    s->h = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->turn = 0;
    s->attr = 10;
    s->alpha = 1.0f;
    s->fade = 2;
}

void selectInitIconSprite(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        D_0c2a5088.x = 0.0f;
        D_0c2a5088.y = 0.0f;
        D_0c2a5088.z = 500.8f;
        D_0c2a5088.w = 1.0f;
        D_0c2a5088.h = 1.0f;
        D_0c2a5088.u0 = 0.0f;
        D_0c2a5088.v0 = 0.0f;
        D_0c2a5088.u1 = 1.0f;
        D_0c2a5088.v1 = 1.0f;
        D_0c2a5088.turn = 0;
        D_0c2a5088.attr = 10;
        D_0c2a5088.alpha = 1.0f;
        D_0c2a5088.fade = 2;
    }
}

void selectInitTileSprite(void)
{
    SPR *s = &D_0c2a50c0;

    s->x = 0.0f;
    s->y = 0.0f;
    s->z = 500.0f;
    s->w = 1.0f;
    s->h = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->turn = 0;
    s->attr = 10;
    s->alpha = 1.0f;
    s->fade = 2;
}

void selectInitFrontSprite(void)
{
    SPR *s = &D_0c2a50f8;

    s->z = 499.5f;
    s->w = 1.0f;
    s->h = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->turn = 0;
    s->attr = 10;
    s->alpha = 1.0f;
    s->fade = 2;
}

void selectDrawSprites(void)
{
    selectDrawBar();
    selectDrawPanels();
    selectDrawCarIcons();
    selectDrawDriverTiles();
    selectPutHelpBar();
}

void selectDrawBar(void)
{
    D_0c2a5018.turn = 0;
    D_0c07d018(&D_0c2a5018);
}

void selectDrawPanels(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (*D_0c2a514c == 3 && i == 2) break;
        if (D_0c2a51cc == 1) {
            if (D_0c2a513c < 0.0f) D_0c2a513c += 30.0f;
            else HomingPosX(&D_0c2a513c, 0.6f, 0.0f);
        }
        D_0c2a5050.x = i * 128 + 80 + D_0c2a513c;
        D_0c2a5050.tex = D_0c12f1a4[*D_0c2a514c][i];
        D_0c2a5050.turn = 0;
        D_0c07d018(&D_0c2a5050);
    }
}

void selectDrawCarIcons(void)
{
    int i, off;

    for (i = 0; i <= 3; i++) {
        if (i == *D_0c2a514c) {
            off = 0;
            D_0c2a5088.w = 0.5f;
            D_0c2a5088.h = 0.5f;
        } else {
            off = 1;
            D_0c2a5088.w = 1.0f;
            D_0c2a5088.h = 1.0f;
        }
        D_0c2a5088.x = i * 72 + 376;
        D_0c2a5088.y = 42.0f;
        D_0c2a5088.tex = D_0c12f1d4[i][off];
        D_0c2a5088.turn = 0;
        D_0c07d018(&D_0c2a5088);
    }
}

void selectDrawDriverTiles(void)
{
    int i, j, y = 0;
    VEC v = { 1.0f, 0.0f, 0.0f };

    if (D_0c2a51cc == 0) {
        if (D_0c2a5130 < 0.0f) D_0c2a5130 += 90.0f;
        else HomingPosX(&D_0c2a5130, 0.6f, 0.0f);
    } else if (D_0c2a51cc == 1) {
        if (D_0c2a5130 > 0.0f) D_0c2a5130 -= 60.0f;
        else HomingPosX(&D_0c2a5130, 0.6f, 0.0f);
        if (D_0c2a5138 < 0.0f) D_0c2a5138 += 2.0f;
        else HomingPosX(&D_0c2a5138, 0.6f, 0.0f);
    }
    if (D_0c2a51cc == 2) {
        if (D_0c2a5130 < 0.0f) D_0c2a5130 += 30.0f;
        else HomingPosX(&D_0c2a5130, 0.6f, 0.0f);
        if (D_0c2a5138 > 0.0f) D_0c2a5138 -= 1.0f;
        else D_0c2a5138 = 0.0f;
        if (D_0c2a5130 >= 0.0f && D_0c2a5130 < 0.01f) {
            if (D_0c2a5134 > 0.0f) D_0c2a5134 -= 49.0f;
            else if (D_0c2a5134 < 0.0f) D_0c2a5134 += 10.0f;
            else D_0c2a5134 = 0.0f;
        }
    }
    if (*D_0c2a514c == 3) y = -24;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (i != 3 || j != 2 || D_0c2a51f4 != 1) {
            D_0c2a50c0.x = (int)((float)((i - 2) * 128 + 334) + D_0c2a5130);
            D_0c2a50c0.y = (int)((j - 1) * 128 - D_0c12f430[*D_0c2a514c] + y + 280 + D_0c2a5134);
            D_0c2a50c0.turn = 0;
            if (D_0c2a51f4 == 0) D_0c2a50c0.tex = D_0c12f2d0[*D_0c2a514c][j * 4 + i];
            else D_0c2a50c0.tex = D_0c12f2e0[0][j * 4 + i];
            D_0c07d018(&D_0c2a50c0);
            }
        }
    }
}

void selectPutHelpBar(void)
{
    menuPutHelpBar(0.0f, 416.0f, 3);
}
