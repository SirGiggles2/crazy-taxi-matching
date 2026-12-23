/* @unit 0C040D94-0C040FF8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C040D94-0C040FF8: secret flags, the pause picture, menu position, going to the menu */

typedef struct MENUNODE {               /* row 0: drawing function and number of items; then one row for each item */
    struct MENUNODE *next;
    void (*func)(int on, int no);
} MENUNODE;
typedef struct { int depth, pos[4], state; MENUNODE *node; } CURSOR;
typedef struct { unsigned int score; int time; char kind, no; short pad; } RANK;                 /* 12 bytes */
typedef struct {
    char mark[4];
    int box;                    /* Crazy Box courses done */
    RANK normal[4][10];         /* 008 */
    RANK rule[4][10];           /* 1E8 */
    RANK mini[16][5];           /* 3C8 */
} PLAYER;                       /* 1928 bytes */
typedef struct { unsigned char secret; char c1[13]; unsigned char num; char cf; PLAYER player[4]; } SAVE;
typedef struct { int push, rep, trig; } MENUPAD;

extern CURSOR D_0c29eee0[2];
extern int D_0c1ebf54;
extern int D_0c1ebf58;
extern SAVE D_0c2881f0;                /* save data */
extern int D_0c29eeb8;                /* pause: now, one frame ago */
extern int D_0c29eebc;                /* pause: now, one frame ago */
extern int D_0c29eecc;                /* player */
extern MENUPAD D_0c29eed4;
extern void *D_0c29ef18;                /* open window */
extern int D_0c29ef1c;
extern int D_0c29ef30;                /* mode and step to go back to */
extern int D_0c29ef34;                /* mode and step to go back to */
extern int D_0c29ef3c;                /* secrets to announce */
extern PLAYER D_0c29ef60;                /* records of all players */
extern int D_0c09d358[];

void nlRenderTextureBegin(int n);
void nlRenderTextureEnd(void);
void pfSetAspectRatio(float ratio);
void SetWindow(int no);
void ExecWindow(void);
void menuReadPad(int port);
void MotionBlurOff(void);
void SetMotionBlurColor(float r, float g, float b);
void PutRenderTexture(int no);
void TitleWaitSet(int on);

void SetMenuClass(int no);
int GetMenuMode(int no);

void CheckSecretFlag(void)
{
    int i, j, m, n;
    PLAYER *p;
    PLAYER *t = &D_0c29ef60;

    for (i = 0; i < 4; i++) {
        m = 2 << i;
        if ((D_0c2881f0.secret & m) == 0) {
            for (j = 0; j < 16; j++)
                if (t->mini[j][0].kind != i) break;
            if (j >= 16) {
                D_0c2881f0.secret |= m;
                D_0c29ef3c |= m;
            }
        }
    }
    if ((D_0c2881f0.secret & 32) == 0) {
        n = 0;
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 5; j++) {
                if (t->mini[i][j].kind == 2 || t->mini[i][j].kind == 6) n++;
                else break;
            }
        }
        if (n >= 80) {
            D_0c2881f0.secret |= 32;
            D_0c29ef3c |= 32;
        }
    }
    p = &D_0c2881f0.player[D_0c29eecc];
    if ((D_0c2881f0.secret & 1) == 0 && (p->box & 0xffff) == 0xffff) {
        D_0c2881f0.secret |= 1;
        D_0c29ef3c |= 1;
    }
}

int Pause_ExecRenderTexture1st(void)
{
    int push;

    menuReadPad(1);
    if (push = D_0c29eed4.push & 1, D_0c29eebc == 0) {
        if (push != 0 && D_0c29ef1c == 0) callPause();
        if (D_0c29eeb8 == 1) {
            D_0c29eebc = D_0c29eeb8;
            MotionBlurOff();
            SetMotionBlurColor(0.4f, 0.4f, 0.4f);
            pfSetAspectRatio(0.8f);
            nlRenderTextureBegin(0);
        }
    } else {
        if (D_0c29ef18 == D_0c09d358 && push != 0) D_0c29eeb8 = 0;
        if (D_0c29eeb8 == 0) {
            D_0c29eebc = D_0c29eeb8;
            SetWindow(0);
        } else {
            PutRenderTexture(3);
            ExecWindow();
            return 1;
        }
    }
    return 0;
}

void Pause_ExecRenderTexture2nd(void)
{
    if (D_0c29eeb8 == 1) {
        nlRenderTextureEnd();
        pfSetAspectRatio(1.0f);
        PutRenderTexture(3);
    }
}

int GetMenuMode(int no)
{
    return D_0c29eee0[0].pos[no];
}

void SetMenuClass(int no)
{
    D_0c29eee0[0].depth = no;
}

void GotoMenu(void)
{
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    D_0c1ebf54 = 3;
    D_0c1ebf58 = 0;
    TitleWaitSet(0);
}
