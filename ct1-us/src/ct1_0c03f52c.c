/* @unit 0C03F52C-0C03F680 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03F52C-0C03F680: the records menu
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { int depth, pos[6]; } CURSOR;
extern CURSOR D_0c29eee0[2];
extern int D_0c29f798, D_0c29f79c;
extern SPR D_0c29f75c;
void menuOpenStep(void);
void menuCursor(int no, int num, int off);
void menuPutFrame(void);
void menuPutSprites(void *a, void *b, int x, int y);
void menuPutHelpBar(float x, float y, int no);
void menuEnterStep(void);
typedef struct { float x, y; char c8[36]; } TEXT;
typedef struct { char c0[14]; unsigned char num, cf; char player[4][1928]; } SAVE;
extern SAVE D_0c2881f0;
extern char D_0c09fcb0[];
extern TEXT D_0c09e6a4[6];
void putLevelCTFontAssist(int color, TEXT *text, int num, int cur, int off);
void PutStringFixPfont(int color, float x, float y, char *s, float w, float h);

void menuRecordsHandler(void)
{
    int i, n, off = 0;
    float x;

    menuOpenStep();
    for (i = D_0c2881f0.num + 1; i < 5; i++)
        off |= 1 << i;
    menuCursor(0, 6, off);
    menuPutFrame();
    menuPutSprites(D_0c09fcb0, &D_0c29f75c, D_0c29f798 + 8, 24);
    menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    putLevelCTFontAssist(279, D_0c09e6a4, 6, (&D_0c29eee0[0])->pos[(&D_0c29eee0[0])->depth], off);
    for (i = 1; i < 5; i++) {
        n = D_0c29f79c;
        if (i & 1) x = n - 64;
        else x = -64 - n;
        PutStringFixPfont(23, D_0c09e6a4[i].x + x, D_0c09e6a4[i].y, D_0c2881f0.player[i - 1], 20.0f, 1.0f);
    }
    menuEnterStep();
}
