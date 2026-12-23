/* Partial, not a build unit yet: 0C03DC94-0C03E148, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* codediff.py, with stand-in bodies in front for the callees Sega defined in the same source file
 * (menuPutSprites 0C03A4CA to PutWindow 0C03C6B4) and over 4 KB of padding: windowPause 0, windowTryAgain 0, windowRecordEntry 16,
 * windowNameSelect 51.
 * The source file starts at or before 0C03A490, so this links only together with it. */
/* Crazy Taxi 1 US 0C03DC94-0C03E148: menu windows: pause, try again, choosing a player's record and name
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int depth, pos[4], state, f18; } CURSOR;
typedef struct { char c[1928]; } PLAYER;
typedef struct { char c00[14]; unsigned char num; char c0f; PLAYER player[4]; } SAVE;

extern CURSOR D_0c29eee0[2];
extern int D_0c29eecc, D_0c29eed4, D_0c1ec050;
extern SAVE D_0c2881f0;
extern PLAYER D_0c288200[4];
extern unsigned char D_0c2881fe;
extern int D_0c0ee328[];
extern char D_0c29ef50[], D_0c29ef54[], D_0c09d624[], D_0c0a0eec[], D_0c09d5a0[], D_0c0a0bf8[], D_0c29f75c[];
void windowOpenStep(int n);
void windowEnterStep(int n);
void NextWindow(int no);
int D_0c0401f0(void);
void menuCursor(int a, int num, int off);
void putLevelCTFontAssist(int color, char *text, int num, int cur, int off);
void putString(int color, float x, float y, float size, char *text);
void PutVM_Message(int color, float x, float y, int no, PLAYER *p);
void Voice_Request(int *voice, int ch, int vol, int pan);
void memmove(void *to, void *from, int size);
void menuPutSprites(void *a, void *b, int x, int y);
void callNameEntry(void);
void callNameDelete(void);

void windowPause(void)
{
    int off = 0;

    windowOpenStep(1);
    if (!D_0c0401f0()) off = 8;
    if (!(D_0c29eed4 & 4)) menuCursor(1, 4, off);
    putLevelCTFontAssist(0x2020, D_0c09d624, 4, (&D_0c29eee0[1])->pos[(&D_0c29eee0[1])->depth], off);
    putString(36, 310.0f, 62.0f, 1.2f, D_0c0a0eec);
    windowEnterStep(20);
}

void windowTryAgain(void)
{
    CURSOR *p = &D_0c29eee0[1];
    int *v;
    int pad;
    int k;

    windowOpenStep(1);
    menuCursor(1, 2, 0);
    putLevelCTFontAssist(0x2026, D_0c09d5a0, 3, p->pos[p->depth], 0);
    if (p->state & 4) {
        k = D_0c29eed4;
        pad = k;
        v = D_0c0ee328;
        if ((k & 2) && p->pos[p->depth] == 0) {
            v[0] = 631;
            Voice_Request(D_0c0ee328, 0, 127, 0);
        } else if (((pad & 2) && p->pos[p->depth] == 1) || (pad & 4)) {
            v[0] = 605;
            Voice_Request(D_0c0ee328, 0, 127, 0);
            NextWindow(3);
        }
    }
    windowEnterStep(90);
}

void windowRecordEntry(void)
{
    CURSOR *p = &D_0c29eee0[1];
    unsigned int off;
    int i, row, color, n;

    windowOpenStep(10);
    off = 0xffffffff << D_0c2881f0.num;
    if (D_0c2881f0.num < 4) off &= ~0x10;
    off &= ~0x20;
    n = 6;
    menuCursor(1, 6, off);
    PutVM_Message(32, 223.0f, 112.0f, 29, 0);
    for (i = 0, row = 0; i < n; i++) {
        if (!((1 << i) & off)) {
            if (i == p->pos[p->depth]) color = 0x2044;
            else color = 0x2024;
            if (i < D_0c2881f0.num) {
                PutVM_Message(color, 240.0f, row * 32 + 144, 30, &D_0c2881f0.player[i]);
                row++;
            } else if (i == 4) {
                PutVM_Message(color, 240.0f, row * 32 + 144, 31, 0);
                row++;
            } else if (i == 5) {
                PutVM_Message(color, 240.0f, row * 32 + 144, 32, 0);
                row++;
            }
        }
    }
    if ((p->state & 4) && (D_0c29eed4 & 2)) {
        if (p->pos[p->depth] < 4) {
            D_0c29eecc = p->pos[p->depth];
            memmove(D_0c29ef50, &D_0c2881f0.player[D_0c29eecc], 4);
            memmove(D_0c29ef54, &D_0c2881f0.player[D_0c29eecc], 4);
        } else if (p->pos[p->depth] == 4) {
            D_0c29eecc = D_0c2881f0.num;
            callNameEntry();
            return;
        }
    }
    windowEnterStep(20);
}

void windowNameSelect(void)
{
    CURSOR *p, *r;
    int off, old;

    windowOpenStep(10);
    if ((&D_0c29eee0[0])->pos[(&D_0c29eee0[0])->depth] <= 1) off = 0;
    else if ((&D_0c29eee0[0])->pos[(&D_0c29eee0[0])->depth] == 2) off = ~(1 << D_0c2881fe);
    else if ((&D_0c29eee0[0])->pos[(&D_0c29eee0[0])->depth] <= 4) off = 0xffffffff << D_0c2881fe;
    else off = 15;
    p = &D_0c29eee0[1];
    old = p->pos[p->depth];
    menuCursor(1, 4, off);
    D_0c29eecc = p->pos[p->depth];
    if ((D_0c1ec050 & 16) || p->pos[p->depth] != old) {
        menuPutSprites(D_0c0a0bf8, D_0c29f75c, 400, D_0c29eecc * 80 + 136);
    }
    if ((p->state & 4) && (D_0c29eed4 & 2)) {
        memmove(D_0c29ef50, &D_0c288200[D_0c29eecc], 4);
        r = &D_0c29eee0[0];
        if (r->pos[r->depth] == 2) callNameEntry();
        else if (r->pos[r->depth] == 3) callNameDelete();
        else if (r->pos[r->depth] == 4) callNameEntry();
        else windowEnterStep(20);
        return;
    }
    windowEnterStep(20);
}
