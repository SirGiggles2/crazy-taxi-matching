/* @unit 0C0389B8-0C039718 +r01 -round=zero -extra=a=400 -macsave=1 */
/* Crazy Taxi 1 US 0C0389B8-0C039718: name entry for the high score table */

typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float f2c;                  /* 2C */
    int i30, flag;              /* 30 */
} SPR;

typedef struct { int money; char c4, face; char name[10]; } RANK;   /* one line of the high score table */
typedef struct { RANK rank[60]; } COURSERANK;                      /* the table of one course */

typedef struct {
    int on;                     /* 00: held */
    int trg;                    /* 04: just pressed */
    char p8[0xa0];
    float x;                    /* A8 */
    float l, r;                 /* AC */
} PAD;

extern int D_0c0ed6f0[45];      /* sprite of each letter on the drum */
extern int D_0c0ed7a4[4];       /* the blinking arrows */
extern int D_0c0ed7b4[4];
extern int D_0c0ed7c4;          /* how long left or right has been held */
extern int D_0c0ed7c8[];
extern int D_0c0ed7e0[];
extern char *D_0c08cbe8;
extern int D_0c176740;
extern int D_0c177208;
extern short D_0c1ebf30;
extern int D_0c1ebf58;
extern PAD D_0c1ebf6c[];
extern float D_0c1ec014, D_0c1ec018, D_0c1ec01c;
extern int D_0c1ec060;          /* the place reached */
extern unsigned int D_0c2841a8;          /* letter in front */
extern int D_0c2841ac;          /* how far the drum has turned, 0 to 16 */
extern int D_0c2841b0;          /* turning speed */
extern int D_0c2841b4;          /* the drum runs to END by itself */
extern int D_0c2841b8;          /* button pressed */
extern int D_0c2841bc;          /* stick, -4 to 4 */
extern int D_0c2841c0;          /* button held */
extern int D_0c2841c4;
extern float D_0c2841c8;
extern int D_0c2841cc;          /* frames left */
extern int D_0c2841d0;          /* letters entered */
extern void (*D_0c2841d4)(void);
extern char D_0c2841d8[4];      /* the name */
extern float D_0c2841dc;        /* size of the letter in front */
extern int D_0c2841e0;
extern COURSERANK D_0c28a020[2];

void D_0c07d018(SPR *spr);
void nlObjPutSetFadeColor(float r, float g, float b);
float nlFastSin(int ang);
void pfLocate(float x, float y);
void pfCleanString(void);
void pfAddNumber(int n, int width);
void pfPuts(char *s);
void pfSetFont(int font);
void pfSetFilterMode(int mode);
void pfSize(float w, float h);
void pfColor(int c0, int c1, int c2, int c3);
void pfOffsetColor(int c0, int c1, int c2, int c3);
void pfOffsetOff(void);
void Sound_Request(int no, int a);
void Voice_ShutUp(int ch);
void Voice_Request(int *voice, int ch, int vol, int pan);
void CarSel_SetBackColor(void);
void gdc_PlayStreamSong(int no);
void gdc_VolStreamSong(int vol);
void gdc_StopStreamSongAll(void);
void gdc_FadeStopStreamSong(int a, int time);
void gdc_FadeManStreamSong(void);
void ExecNameEntrySelect(void);
void ExecNameEntryScroll(void);
void ExecNameEntryDecide(void);

int num2char(int n)
{
    int c = ' ';

    if (n < 26) {
        return n + 'A';
    }
    if (n < 36) {
        return n + 22;
    }
    switch (n) {
    case 36: c = '.'; break;
    case 37: c = '&'; break;
    case 38: c = '!'; break;
    case 39: c = '?'; break;
    case 40: c = '@'; break;
    case 41: c = '*'; break;
    }
    return c;
}

int char2num(char c)
{
    int n = 42;

    if (c >= '0' && c <= '9') {
        return c - 22;
    }
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    }
    switch (c) {
    case '.': n = 36; break;
    case '&': n = 37; break;
    case '!': n = 38; break;
    case '?': n = 39; break;
    case '@': n = 40; break;
    case '*': n = 41; break;
    }
    return n;
}

void CheckXWord(char *name)
{
    int i, x, blank;

    x = 0;
    blank = 0;
    if (name[0] == 'S' && name[1] == 'E' && name[2] == 'X') {
        goto hide;
    }
    for (i = 0; i < 3; i++) {
        if (name[i] == 'X') {
            x++;
        }
        if (name[i] == ' ' || name[i] == 0) {
            blank++;
        }
    }
    if (x + blank == 3 && x >= 2) {
        goto hide;
    }
    if (blank == 3 && name[2] == 0) {
        name[0] = '*';
        name[1] = 'C';
        name[2] = 'T';
    }
    return;
hide:
    for (i = 0; i < 3; i++) {
        name[i] = '*';
    }
}

void PutNameEntryScreen(void)
{
    SPR s;
    int i;

    s.sx = s.sy = 1.0f;
    s.u0 = s.v0 = 0.0f;
    s.u1 = s.v1 = 1.0f;
    s.ang = 0;
    s.f2c = 1.0f;
    s.flag = 0x705;
    s.i30 = 2;
    s.no = 293;
    s.x = 32.0f;
    s.y = 32.0f;
    s.z = 2.0f;
    D_0c07d018(&s);
    s.no = 294;
    s.x = 544.0f;
    D_0c07d018(&s);
    s.sx = s.sy = D_0c2841dc;
    s.no = D_0c0ed7a4[D_0c177208 & 3];
    s.x = 528.0f;
    s.y = 190.0f;
    s.flag = 9994;
    D_0c07d018(&s);
    s.no = D_0c0ed7b4[D_0c177208 & 3];
    s.y = 276.0f;
    D_0c07d018(&s);
    nlObjPutSetFadeColor(0.7f, 0.7f, 0.7f);
    s.no = 295;
    s.x = 320.0f;
    s.y = 190.0f;
    D_0c07d018(&s);
    s.no = 326;
    s.y = 320.0f;
    D_0c07d018(&s);
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    s.sx = s.sy = 1.0f;
    s.no = 93;
    s.y = 250.0f;
    for (i = 0; i < 10; i++) {
        s.x = i * 17.0f + 38.0f;
        D_0c07d018(&s);
    }
    s.no = 98;
    s.x = 0.0f;
    s.y = 112.0f;
    s.z = 3.0f;
    s.sx = 40.0f;
    s.sy = 30.0f;
    s.flag = 0x705;
    s.i30 = 0;
    D_0c07d018(&s);
}

void PutNameEntryRank(int n)
{
    SPR s;

    s.z = 1.0f;
    s.u0 = s.v0 = 0.0f;
    s.u1 = s.v1 = 1.0f;
    s.ang = 0;
    s.f2c = 1.0f;
    s.flag = 0x70a;
    s.i30 = 2;
    s.no = 75;
    s.x = 112.0f;
    s.y = 206.0f;
    s.sx = s.sy = D_0c2841dc * 0.75f;
    D_0c07d018(&s);
    s.no = n % 10 + 65;
    s.x = 120.0f;
    s.y = 204.0f;
    D_0c07d018(&s);
    if (n >= 10) {
        s.no = n / 10 + 65;
        s.x = 88.0f;
        D_0c07d018(&s);
    }
    switch (n) {
    case 1: s.no = 78; break;
    case 2: s.no = 76; break;
    case 3: s.no = 77; break;
    default: s.no = 79; break;
    }
    s.x = 168.0f;
    s.y = 214.0f;
    D_0c07d018(&s);
}

void PutNameEntryDrum(unsigned int no, float ofs)
{
    SPR s;
    int i;

    s.y = 420.0f;
    s.z = 1.0f;
    s.sx = s.sy = 1.0f;
    s.u0 = s.v0 = 0.0f;
    s.u1 = s.v1 = 1.0f;
    s.ang = 0;
    s.f2c = 1.0f;
    s.flag = 0x70e;
    s.i30 = 2;
    for (i = -10; i < 10; i++) {
        s.no = D_0c0ed6f0[(no + i + 45) % 45];
        s.x = (i + ofs) * 32.0f + 336.0f;
        if (i == 0) {
            s.x -= 16.0f - ofs * 16.0f;
            s.sx = s.sy = (2.0f - ofs) * D_0c2841dc;
        } else if (i == -1) {
            s.x -= 32.0f - ofs * 16.0f;
            s.sx = s.sy = ofs + 1.0f;
        } else {
            s.sx = s.sy = 1.0f;
            if (i < 0) {
                s.x -= 32.0f;
            }
        }
        D_0c07d018(&s);
    }
}

void PutNameEntryName(void)
{
    SPR s;
    int i;
    float x;

    x = 320.0f - D_0c2841dc * 66.0f;
    s.y = 190.0f;
    s.z = 0.5f;
    s.sx = s.sy = D_0c2841dc * 2.0f;
    s.u0 = s.v0 = 0.0f;
    s.u1 = s.v1 = 1.0f;
    s.ang = 0;
    s.f2c = 1.0f;
    s.flag = 0x70a;
    s.i30 = 2;
    for (i = 0; i < 3; i++) {
        if (D_0c2841d8[i] == 0) {
            break;
        }
        s.no = D_0c0ed6f0[char2num(D_0c2841d8[i])];
        s.x = x;
        D_0c07d018(&s);
        x += D_0c2841dc * 66.0f;
    }
}

void CheckNameEntryPad(void)
{
    float x, a, d;
    int on;

    if ((D_0c1ebf6c[0].trg & 4) || D_0c1ec018 > 0.7f || D_0c1ec01c > 0.7f) {
        if (D_0c2841c0 == 0) {
            D_0c2841b8 = 1;
        }
        D_0c2841c0 = 1;
    } else {
        D_0c2841c0 = 0;
    }
    x = D_0c1ec014;
    on = D_0c1ebf6c[0].on | D_0c1ebf6c[0].trg;
    if (D_0c1ebf6c[0].trg != 0) {
        D_0c0ed7c4 = 0;
    }

    if (on & 0xc0) {
        if (D_0c0ed7c4 <= 100) {
            D_0c0ed7c4++;
        }
        d = D_0c0ed7c4 * 0.01f;
        if (on & 0x40) {
            x -= d;
        } else if (on & 0x80) {
            x += d;
        }
        if (x < -1.0f) {
            x = -1.0f;
        } else if (x > 1.0f) {
            x = 1.0f;
        }
    }
    a = _builtin_fabsf(x);
    if (a > D_0c2841c8) {
        D_0c2841c8 = a;
    }
    if (D_0c2841c8 > a * 1.3f) {
        D_0c2841c8 = a * 1.3f;
    }
    if (D_0c2841c8 < 0.1f) {
        D_0c2841c8 = 0.1f;
    }
    if (a > D_0c2841c8 * 0.9f) {
        D_0c2841c8 *= 0.98f;
        if (x > 0.9f) {
            D_0c2841bc = 4;
        } else if (x > 0.2f) {
            D_0c2841bc = 2;
        } else if (x > 0.0f) {
            D_0c2841bc = 1;
        } else if (x < -0.9f) {
            D_0c2841bc = -4;
        } else if (x < -0.2f) {
            D_0c2841bc = -2;
        } else if (x < 0.0f) {
            D_0c2841bc = -1;
        }
    } else {
        D_0c2841bc = 0;
    }
}

void ExecNameEntrySelect(void)
{
    CheckNameEntryPad();
    if (--D_0c2841cc <= 0) {
        D_0c2841cc = 0;
        D_0c2841b8 = D_0c2841bc = 0;
    }
    pfLocate(560.0f, 420.0f);
    pfCleanString();
    pfAddNumber(D_0c2841cc / 60, 0);
    pfPuts(D_0c08cbe8);
    if (D_0c2841b0 == 0) {
        if (D_0c2841b8 == 0) {
            goto stick;
        }
        /* The two gotos in case 44 are never taken: they stop SHC keeping the letter number in a register. */
        switch (D_0c2841a8) {
        case 44:
            D_0c2841cc = 0;
            while (0) goto stick2;
            if (0) goto letter;
            Sound_Request(0x405a9, 0);
            D_0c2841d4 = ExecNameEntryScroll;
            break;
        default:
        letter:
            if (D_0c2841a8 == 43) {
                if (--D_0c2841d0 < 0) {
                    D_0c2841d0 = 0;
                }
                D_0c2841d8[D_0c2841d0] = 0;
                Sound_Request(0x405a9, 0);
                D_0c2841d4 = ExecNameEntryScroll;
            } else {
                D_0c2841d8[D_0c2841d0++] = num2char(D_0c2841a8);
                if (D_0c2841d0 >= 3) {
                    D_0c2841b4 = 1;
                    D_0c2841b0 = 1;
                }
                Sound_Request(0x405a9, 0);
                D_0c2841d4 = ExecNameEntryScroll;
            }
            break;
        }
        goto check;
    stick:
    stick2:
        if (D_0c2841bc > 0 && (D_0c2841d0 < 3 || D_0c2841a8 != 44)) {
            D_0c2841b0 = -D_0c2841bc;
            D_0c2841ac = 16;
            D_0c2841a8++;
            Sound_Request(0x304a9, 0);
        }
        if (D_0c2841bc < 0 && (D_0c2841d0 < 3 || D_0c2841a8 != 43)) {
            D_0c2841b0 = -D_0c2841bc;
            Sound_Request(0x304a9, 0);
        }
    } else if (D_0c2841b4 != 0) {
        if (++D_0c2841a8 == 44) {
            D_0c2841b4 = 0;
            D_0c2841b0 = 0;
        }
        Sound_Request(0x304a9, 0);
    } else {
        D_0c2841ac += D_0c2841b0;
        if (D_0c2841ac <= 0 || D_0c2841ac >= 16) {
            D_0c2841ac = 0;
            if (D_0c2841b0 > 0) {
                D_0c2841a8--;
            }
            D_0c2841b0 = 0;
        }
        D_0c2841a8 = (D_0c2841a8 + 45) % 45;
    }
check:
    if (D_0c2841cc <= 0 && D_0c2841b0 == 0) {
        CheckXWord(D_0c2841d8);
        Voice_ShutUp(0);
        Voice_Request(D_0c0ed7c8, 0, 127, 0);
        D_0c2841d4 = ExecNameEntryDecide;
        D_0c2841cc = 230;
    }
}

void ExecNameEntryScroll(void)
{
    CheckNameEntryPad();
    if (--D_0c2841cc <= 0) {
        D_0c2841cc = 0;
        D_0c2841b8 = D_0c2841bc = 0;
    }
    pfLocate(560.0f, 420.0f);
    pfCleanString();
    pfAddNumber(D_0c2841cc / 60, 0);
    pfPuts(D_0c08cbe8);
    D_0c2841dc *= 0.9f;
    if (D_0c2841dc < 1.0f) {
        D_0c2841dc = 1.5f - nlFastSin(D_0c2841e0 << 10) * 0.5f;
    }
    if (++D_0c2841e0 > 16) {
        D_0c2841e0 = 0;
        D_0c2841dc = 1.0f;
        D_0c2841d4 = ExecNameEntrySelect;
        D_0c2841b8 = 0;
    }
}

void ExecNameEntryDecide(void)
{
    char *p, *q;
    int i;

    if (--D_0c2841cc <= 0) {
        p = D_0c28a020[D_0c1ebf30].rank[D_0c1ec060 - 1].name;
        q = D_0c2841d8;
        for (i = 3; i != 0; i--) {
            if (*q == 0) {
                *q = ' ';
            }
            *p++ = *q++;
        }
        D_0c176740++;
        gdc_StopStreamSongAll();
        pfSetFilterMode(0);
        pfOffsetOff();
        D_0c1ebf58 = 2;
    } else if (D_0c2841cc == 200) {
        gdc_FadeStopStreamSong(0, 300);
    }
}

void gameState14(void)
{
    Voice_ShutUp(0);
    Voice_Request(D_0c0ed7e0, 0, 127, 0);
    CarSel_SetBackColor();
    gdc_PlayStreamSong(1);
    gdc_VolStreamSong(127);
    D_0c2841a8 = D_0c2841ac = D_0c2841b0 = D_0c2841b4 = 0;
    D_0c2841b8 = D_0c2841bc = D_0c2841c0 = D_0c2841c4 = 0;
    D_0c2841c8 = 0.4f;
    D_0c2841dc = 1.0f;
    D_0c2841e0 = 0;
    D_0c2841cc = 1860;
    D_0c2841d4 = ExecNameEntrySelect;
    D_0c2841d8[0] = D_0c2841d8[1] = D_0c2841d8[2] = D_0c2841d8[3] = 0;
    D_0c2841d0 = 0;
    pfSetFont(0);
    pfSetFilterMode(1);
    pfSize(2.0f, 2.0f);
    pfColor(-1, -1, -1, -1);
    pfOffsetColor(0x3f3f3f, 0x3f3f3f, 0x3f3f3f, 0x3f3f3f);
    D_0c1ebf58++;
}

void gameState15(void)
{
    if (D_0c1ec060 < 1 || D_0c1ec060 > 20) {
        D_0c1ec060 = 1;
    }
    pfOffsetColor(0x3f3f3f, 0x3f3f3f, 0x3f3f3f, 0x3f3f3f);
    PutNameEntryScreen();
    PutNameEntryDrum(D_0c2841a8, D_0c2841ac / 16.0f);
    PutNameEntryName();
    PutNameEntryRank(D_0c1ec060);
    D_0c2841d4();
    pfOffsetOff();
    gdc_FadeManStreamSong();
}
