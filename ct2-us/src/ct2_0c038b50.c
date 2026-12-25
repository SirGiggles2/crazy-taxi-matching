/* @unit 0C038B50-0C03A778 -macsave=1 +res00 +asmfunc=FUN_0c038c54,FUN_0c038cf6,FUN_0c038e3a,FUN_0c038f76,FUN_0c0390d8,FUN_0c0391d2,FUN_0c039282,FUN_0c039342,FUN_0c0393ea,FUN_0c03a004 */
/* Crazy Taxi 2 US 0C0396E8-0C039F00: the "You've got ..." window for a new reward, and the list of replay files on a memory card. */

typedef struct { float x, y; int tex; } PIECE;          /* a picture in pieces, tex -1 ends the list */

typedef struct {
    int i0, i4, i8, ic, i10, i14, i18;
    int flag;                       /* 1C */
    int i20, i24;
    int time;                       /* 28 */
} WINDOW;                           /* 44 bytes */

typedef struct {
    int bank;                       /* 00: the card has banks */
    int sys;                        /* 04: C_TAXI02.SYS is on it */
    int free;                       /* 08: free blocks */
    int course;                     /* 0C: C_TAXI02.C00 or .C01 is on it */
    int num;                        /* 10: replay files */
    int size;                       /* 14: their blocks */
    unsigned char no[100];          /* 18: their numbers, in order of date */
} CARD;                             /* 124 bytes */

typedef struct {                    /* PDS_PERIPHERAL */
    unsigned int id, support, on, off, press, release;
    unsigned short r, l;
    short x1, y1, x2, y2;
    char *name;                     /* 24 */
    void *extend;
    unsigned int old;
    void *info;
} PERIPHERAL;

typedef struct {                    /* BUS_TIME */
    unsigned short year;
    unsigned char month, day, hour, minute, second, dayofweek;
} BUTIME;

typedef struct {                    /* BUS_FILEINFO */
    unsigned int type;
    unsigned int blocks;
    unsigned short head;
    BUTIME time;                    /* 0A */
    unsigned short pad;
} FILEINFO;                         /* 20 bytes */

extern int D_0c2a3990;              /* frames the window stays */
extern int D_0c2a3994;              /* its state */
extern int D_0c2a3094;              /* new rewards, a bit each */
extern int D_0c0be51c[5];           /* frames per reward */
extern int D_0c0be530[5];           /* voice per reward */
extern PIECE D_0c0be544[], D_0c0be598[], D_0c0be5ec[], D_0c0be628[];
extern char *D_0c129618[10];
extern WINDOW D_0c2a27ac[];
extern CARD D_0c2a27f0[];
extern int D_0c1291e4[8];           /* pad port of each card */
extern char D_0c1283ca[];           /* "C_TAXI02.R00" */
extern char D_0c0be474[];           /* "C_TAXI02.C00" */
extern char D_0c0be484[];           /* "C_TAXI02.C01" */
extern char D_0c0be494[];           /* "C_TAXI02.SYS" */
extern char D_0c0be670[];           /* "BANK Memory Unit 04" */

void FUN_0c076230(float r, float g, float b);
void FUN_0c03341c(float z);
void FUN_0c027fdc(float z);
void FUN_0c02803a(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
void FUN_0c027f28(int font);
void pfSize(float x, float y);
float FUN_0c02806c(char *text);
void FUN_0c07c8be(int sound);
void FUN_0c03e806(int voice, int time);
int FUN_0c034320(int window, int wait);
void FUN_0c0339c0(int a);
int FUN_0c0343b8(int window, int wait);
int FUN_0c0333c0(char *s);
int FUN_0c07ffac(int x);            /* abs */
PERIPHERAL *pdGetPeripheral(int port);
int memcmp(const void *a, const void *b, unsigned int n);
int buIsExistFile(int drive, char *name);
int buGetDiskFree(int drive, int flag);
int buFindFirstFile(int drive, char *name);
int buFindNextFile(int drive, char *name);
int buGetFileInfo(int drive, char *name, FILEINFO *info);
int buGetFileSize(int drive, char *name);

/* The functions named in +asmfunc are not solved yet: the build keeps Sega's instructions for them. Their stand-ins here only
   have the size, so that the compiler sees the calls at their real distance. */
extern void _builtin_sleep(void);
#define S1 _builtin_sleep();
#define S10 S1 S1 S1 S1 S1 S1 S1 S1 S1 S1

void FUN_0c038c54(void)
{
    S10 S10 S10 S10 S10 S10 S10 S1 S1 S1 S1 S1 S1 S1 S1 S1
}

void FUN_0c038cf6(float size, float z)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
}

void FUN_0c038e3a(void)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S1 S1 S1 S1 S1 S1
}

void FUN_0c038f76(float x, float y, int time, int wait, float size, float big, char *text)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S1 S1 S1 S1 S1
}

void FUN_0c0390d8(float x, float y, int time, float size, float big, char *text)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S1 S1 S1
}

void FUN_0c0391d2(float x, float y, float z, int time, float size, float big, int ang, PIECE *p)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S1 S1 S1 S1 S1 S1
}

void FUN_0c039282(float x, float y, float z, int time, int len, float size, float big, int ang, int spin, PIECE *p)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S1 S1 S1 S1
}

void FUN_0c039342(void)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S1 S1
}

void FUN_0c0393ea(int time, int wait, float size)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
}

static void US_0c039b82(void);

void FUN_0c0397ec(int on, int kind)
{
    char str[32];
    float f;

    if (on) {
        D_0c2a3994 = 10;
        D_0c2a3990 = D_0c0be51c[kind];
        FUN_0c03e806(D_0c0be530[kind], 120);
        return;
    }
    f = (float)(D_0c0be51c[kind] - D_0c2a3990) / 16.0f;
    if (f > 1.0f) {
        FUN_0c038cf6(1.0f, 0.96f);
    } else {
        FUN_0c076230(f, f, f);
        FUN_0c038cf6(1.0f, 0.96f);
        FUN_0c076230(1.0f, 1.0f, 1.0f);
    }
    FUN_0c03341c(0.3f);
    FUN_0c027fdc(0.3f);
    FUN_0c02803a(0xffcf0000, 0xffcf0000, 0xffcf0000, 0xffcf0000);
    FUN_0c027f28(3);
    switch (kind) {
    case 0:
        FUN_0c039282(486.0f, 300.0f, 0.32f, 180 - D_0c2a3990, 20, 0.6f, 0.73f, 0xf800, 7311, D_0c0be544);
        pfSize(1.0f, 1.0f);
        FUN_0c038f76(-(FUN_0c02806c(D_0c129618[5]) * 0.9f) + 190.0f, 270.0f, D_0c0be51c[0] - D_0c2a3990 - 56, 4, 1.8f, 2.8f, D_0c129618[5]);
        FUN_0c0390d8(190.0f, 240.0f, D_0c0be51c[0] - D_0c2a3990 - 48, 1.0f, 1.5f, D_0c129618[2]);
        FUN_0c0390d8(190.0f, 216.0f, D_0c0be51c[0] - D_0c2a3990 - 40, 1.0f, 1.5f, D_0c129618[0]);
        break;
    case 1:
        FUN_0c039282(486.0f, 300.0f, 0.32f, 180 - D_0c2a3990, 20, 0.6f, 0.73f, 0xf800, 7311, D_0c0be598);
        pfSize(1.0f, 1.0f);
        FUN_0c038f76(-(FUN_0c02806c(D_0c129618[6]) * 0.9f) + 190.0f, 270.0f, D_0c0be51c[1] - D_0c2a3990 - 56, 4, 1.8f, 2.8f, D_0c129618[6]);
        FUN_0c0390d8(190.0f, 240.0f, D_0c0be51c[1] - D_0c2a3990 - 48, 1.0f, 1.5f, D_0c129618[2]);
        FUN_0c0390d8(190.0f, 216.0f, D_0c0be51c[1] - D_0c2a3990 - 40, 1.0f, 1.5f, D_0c129618[0]);
        break;
    case 2:
        FUN_0c0391d2(420.0f, 340.0f, 0.32f, 180 - D_0c2a3990, 1.0f, 1.2f, 0, D_0c0be628);
        if (D_0c2a3990 == 170) FUN_0c07c8be(0x000a05a9);
        pfSize(1.0f, 1.0f);
        FUN_0c038f76(130.0f, 170.0f, D_0c0be51c[2] - D_0c2a3990 - 56, 4, 1.8f, 2.8f, D_0c129618[7]);
        FUN_0c0390d8(100.0f, 181.0f, D_0c0be51c[2] - D_0c2a3990 - 48, 1.0f, 1.5f, D_0c129618[1]);
        FUN_0c0390d8(100.0f, 145.0f, D_0c0be51c[2] - D_0c2a3990 - 40, 1.0f, 1.5f, D_0c129618[0]);
        break;
    case 3:
        FUN_0c0391d2(450.0f, 300.0f, 0.32f, 180 - D_0c2a3990, 1.0f, 1.2f, 0, D_0c0be5ec);
        if (D_0c2a3990 == 170) FUN_0c07c8be(0x000b05a9);
        pfSize(1.0f, 1.0f);
        FUN_0c038f76(80.0f, 170.0f, D_0c0be51c[3] - D_0c2a3990 - 56, 4, 1.7f, 2.7f, D_0c129618[8]);
        FUN_0c0390d8(50.0f, 181.0f, D_0c0be51c[3] - D_0c2a3990 - 48, 1.0f, 1.5f, D_0c129618[1]);
        FUN_0c0390d8(90.0f, 145.0f, D_0c0be51c[3] - D_0c2a3990 - 40, 1.0f, 1.5f, D_0c129618[0]);
        break;
    case 4:
        FUN_0c0393ea(200 - D_0c2a3990, 8, 1.5f);
        f = 260.0f;
        pfSize(1.0f, 1.0f);
        FUN_0c038f76(f, 160.0f, D_0c0be51c[4] - D_0c2a3990 - 56, 4, 1.7f, 2.7f, D_0c129618[9]);
        pfSize(1.0f, 1.0f);
        f -= FUN_0c02806c(D_0c129618[4]) - 28.0f;
        FUN_0c0390d8(f, 171.0f, D_0c0be51c[4] - D_0c2a3990 - 48, 1.0f, 1.5f, D_0c129618[4]);
        f -= FUN_0c02806c(D_0c129618[3]) - 12.0f;
        FUN_0c0390d8(f, 171.0f, D_0c0be51c[4] - D_0c2a3990 - 40, 1.0f, 1.5f, D_0c129618[3]);
        break;
    }
    FUN_0c02803a(-1, -1, -1, -1);
    D_0c2a3994++;
    if (D_0c2a3990-- < 0) US_0c039b82();
}

static void US_0c039b82(void)
{
    D_0c2a27ac[0].flag |= 8;
}

void FUN_0c039c90(void)
{
    if (FUN_0c034320(1, 0)) {
        if (D_0c2a3094 & 1) FUN_0c0397ec(1, 0);
        else if (D_0c2a3094 & 2) FUN_0c0397ec(1, 1);
        else if (D_0c2a3094 & 4) FUN_0c0397ec(1, 2);
        else if (D_0c2a3094 & 8) FUN_0c0397ec(1, 3);
        else if (D_0c2a3094 & 0x20) FUN_0c0397ec(1, 4);
    } else {
        if (D_0c2a3094 & 1) FUN_0c0397ec(0, 0);
        else if (D_0c2a3094 & 2) FUN_0c0397ec(0, 1);
        else if (D_0c2a3094 & 4) FUN_0c0397ec(0, 2);
        else if (D_0c2a3094 & 8) FUN_0c0397ec(0, 3);
        else if (D_0c2a3094 & 0x20) FUN_0c0397ec(0, 4);
    }
    FUN_0c0339c0(0);
    if (FUN_0c0343b8(1, 0) == 3) D_0c2a3094 &= ~0x2f;
}

#define SIGN(x) ((x) > 0 ? 1 : (x) < 0 ? -1 : 0)

int FUN_0c039d7e(int drive, int order)
{
    char name[16];
    FILEINFO info;
    int date[100];
    CARD *card;
    PERIPHERAL *per;
    int i, j, d, t, no, key, ret;

    if (order == -1) date[0] = 0;
    else date[0] = -1;
    card = &D_0c2a27f0[drive];
    per = pdGetPeripheral(D_0c1291e4[drive]);
    if (memcmp(per->name, D_0c0be670, 4) == 0) card->bank = 1;
    else card->bank = 0;
    if (buIsExistFile(drive, D_0c0be494) == 0) card->sys = 1;
    else card->sys = 0;
    card->free = buGetDiskFree(drive, 0);
    if (buIsExistFile(drive, D_0c0be474) == 0 || buIsExistFile(drive, D_0c0be484) == 0) card->course = 1;
    else card->course = 0;
    card->num = 0;
    card->no[0] = 0;
    card->size = 0;
    for (i = 0; i < 200; i++) {
        if (i == 0) ret = buFindFirstFile(drive, name);
        else ret = buFindNextFile(drive, name);
        if (ret != 0) return ret;
        if (memcmp(D_0c1283ca, name, 9) == 0 && (name[9] == 'R' || name[9] == 'D')) {
            for (;;) {
                ret = buGetFileInfo(drive, name, &info);
                if (ret != -1) break;
            }
            if (ret == 0) {
                no = FUN_0c0333c0(&name[10]);
                if (name[9] == 'D') no += 100;
                key = FUN_0c07ffac(info.time.year - 1958) << 24 | info.time.month << 20 | info.time.day << 15
                    | info.time.hour << 10 | info.time.minute << 4 | info.time.second >> 2;
                for (j = 0; j < card->num; j++) {
                    d = date[j];
                    d -= key;
                    if (SIGN(d) == order || (SIGN(d) == 0 && order == -1)) {
                        t = card->no[j];
                        card->no[j] = no;
                        no = t;
                        t = date[j];
                        date[j] = key;
                        key = t;
                    }
                }
                card->no[card->num] = no;
                date[card->num] = key;
                card->size += buGetFileSize(drive, name);
                card->num++;
            }
        }
    }
    return 0;
}

void FUN_0c03a004(void)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
    S10 S10 S10 S10 S10 S10 S1
}
