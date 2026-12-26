/* @unit 0C022DD4-0C02302C -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C022DD4-0C02302C: the customers still to serve in a mini game: a voice tells how many are left, and a row of
   small pictures under the title "remaining customer(s)" shows them, bright for those that are left and dim for the others. */

typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float alpha;                /* 2C */
    int fade, flag;             /* 30 */
} SPR;

extern SPR D_0c26eac0;                  /* the small picture */
extern int D_0c26eb10;                  /* customers left, as last announced */
extern int D_0c26eb14;                  /* frames until the voice, -1 none */
extern char D_0c09d178[];               /* "remaining customer(s)" */
extern int D_0c1232d0[], D_0c1232e8[], D_0c123300[], D_0c123318[], D_0c123330[], D_0c123348[], D_0c123360[], D_0c123378[], D_0c123390[];

void FUN_0c058f64(int *voice, int ch, int vol, int pan);
void FUN_0c027f28(int font);
void pfSize(float x, float y);
void FUN_0c02803a(int c0, int c1, int c2, int c3);
void pfTextCenterPut(int x, int y, char *text);
void FUN_0c076230(float r, float g, float b);
void FUN_0c07ada0(SPR *spr);
void FUN_0c026ce6(void);

/* Start with this many customers; init also sets up the picture. */
void FUN_0c022d9c(int count, int init)
{
    if (init) {
        D_0c26eac0.z = 0.3f;
        D_0c26eac0.sx = 1.0f;
        D_0c26eac0.sy = 1.0f;
        D_0c26eac0.u0 = 0.0f;
        D_0c26eac0.v0 = 0.0f;
        D_0c26eac0.u1 = 1.0f;
        D_0c26eac0.v1 = 1.0f;
        D_0c26eac0.ang = 0;
        D_0c26eac0.flag = 0x200A;
        D_0c26eac0.alpha = 1.0f;
        D_0c26eac0.fade = 2;
    }
    D_0c26eb10 = count;
    D_0c26eb14 = -1;
}

/* One frame: tell the number 180 frames after it went down, then draw the title and the row when show is set. */
void FUN_0c022de2(int left, int count, int show)
{
    int i;

    if (left < D_0c26eb10) {
        D_0c26eb10 = left;
        D_0c26eb14 = 180;
    }
    if (D_0c26eb14 >= 0) D_0c26eb14--;
    if (D_0c26eb14 == 0) {
        switch (left) {
        case 25:
            FUN_0c058f64(D_0c1232d0, 0, 120, 0);
            break;
        case 20:
            FUN_0c058f64(D_0c1232e8, 0, 120, 0);
            break;
        case 15:
            FUN_0c058f64(D_0c123300, 0, 120, 0);
            break;
        case 10:
            FUN_0c058f64(D_0c123318, 0, 120, 0);
            break;
        case 5:
            FUN_0c058f64(D_0c123330, 0, 120, 0);
            break;
        case 4:
            FUN_0c058f64(D_0c123348, 0, 120, 0);
            break;
        case 3:
            FUN_0c058f64(D_0c123360, 0, 120, 0);
            break;
        case 2:
            FUN_0c058f64(D_0c123378, 0, 120, 0);
            break;
        case 1:
            FUN_0c058f64(D_0c123390, 0, 120, 0);
            break;
        default:
            break;
        }
    }
    if (show) {
        FUN_0c027f28(0);
        pfSize(1.2f, 1.2f);
        FUN_0c02803a(0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00);
        pfTextCenterPut(510, 32, D_0c09d178);
        D_0c26eac0.no = 630;
        for (i = 0; i < count; i++) {
            if (i < left) FUN_0c076230(1.0f, 1.0f, 1.0f);
            else FUN_0c076230(0.5f, 0.5f, 0.5f);
            D_0c26eac0.x = 600.0f - (float)(i % 4) * 36.0f;
            D_0c26eac0.y = 68.0f;
            FUN_0c07ada0(&D_0c26eac0);
        }
        FUN_0c026ce6();
    }
}
