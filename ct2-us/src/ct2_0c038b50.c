/* @unit 0C038B50-0C0396E8 -macsave=1 +res00 +tail=FUN_0c0397ec */
/* Crazy Taxi 2 US 0C038B50-0C0396E8: the parts of the "You've got ..." window for a new reward: its frame, texts and pictures. */

typedef struct { float x, y; int tex; } PIECE;          /* a picture in pieces, tex -1 ends the list */

typedef struct { float x, y, z; } VEC;

typedef struct {
    int tex;
    float x, y, z;
    float w, h;
    float u0, v0, u1, v1;
    int ang;                        /* 28 */
    float alpha;                    /* 2C */
    int mode;
    int flags;                      /* 34 */
    int i38[6];
} SPRITE;                           /* 80 bytes */

typedef struct {
    char name[32];
    float x, y, z;
} DRIVER;                           /* 44 bytes */

typedef struct { char s[32]; } TEXT;

extern int D_0c2a3994;              /* its state */
extern int D_0c2a3998[4];           /* frames each picture has been shown */
extern int D_0c2a2758;              /* language, 1 takes the second set of texts */
extern DRIVER D_0c0b481c[8];        /* SLASH, ICEMAN, CINNAMON ... */
extern TEXT D_0c0b6e74[18][5];      /* lines of a driver profile, nine sets per language */

void FUN_0c03341c(float z);
void FUN_0c02803a(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
void FUN_0c07ada0(SPRITE *s);
void FUN_0c073360(void);            /* nlPushUnitMatrix */
void FUN_0c073a30(float x, float y, float z);
void nlRotateAZ(int ang);
void nlScale(float x, float y, float z);
void FUN_0c072230(VEC *in, VEC *out);
void nlPopMatrix(int n);
void FUN_0c038b04(int flags, float x, float y, float size, char *text);  /* same source file, just before this unit */
void pfSize(float x, float y);
float FUN_0c02806c(char *text);
float FUN_0c070db0(float x, float y);
void FUN_0c07c8be(int sound);

void FUN_0c038c54(float size)
{
    SPRITE s;

    s.tex = 686;
    s.x = 0.0f;
    s.y = 128.0f;
    s.z = 0.6f;
    s.w = 2.5f;
    s.h = 1.375f;
    s.u0 = 0.0f;
    s.v0 = 0.99f;
    s.u1 = s.v1 = 1.0f;
    s.ang = 0;
    s.alpha = 1.0f;
    s.flags = 0x2705;
    s.mode = 2;
    s.y = 0.0f;
    s.z = 0.59f;
    s.w = 2.5f;
    s.h = (240.0f - size * 123.5f) * 0.5f / 116.5f;
    s.v1 = 0.955078125f;
    s.v0 = 0.5f;
    s.u0 = 0.99609375f;
    FUN_0c07ada0(&s);
}

void FUN_0c038cf6(float size, float z)
{
    SPRITE s;
    float cx, cy, f;

    cx = 320.0f;
    cy = 240.0f;
    s.tex = 686;
    s.ang = 0;
    s.alpha = 1.0f;
    s.flags = 0x2705;
    s.mode = 2;
    switch (D_0c2a3994) {
    case 0:
    case 3:
        f = z;
        break;
    case 1:
    case 4:
        f = size + (z - size) * 0.5f;
        break;
    default:
        f = size;
        break;
    }
    FUN_0c038c54(f);
    s.x = cx - f * 320.0f;
    s.y = cy - f * 240.0f;
    s.z = 0.5f;
    s.w = f * 1.0f;
    s.h = f * 0.455078125f;
    s.u0 = s.v0 = 0.0f;
    s.u1 = s.v1 = 1.0f;
    s.v1 = 0.455078125f;
    FUN_0c07ada0(&s);
    s.x = cx - f * 64.0f;
    s.v0 = 0.5f;
    s.v1 = 0.955078125f;
    FUN_0c07ada0(&s);
    s.x = cx + f * 192.0f;
    s.u0 = 0.99609375f;
    s.w = 0.5f;
    FUN_0c07ada0(&s);
}

void FUN_0c038e3a(float x, float y, float z, float w, float h, int ang, int flag, PIECE *p)
{
    SPRITE s;
    VEC v;
    int i;

    s.z = z;
    s.w = w;
    s.h = h;
    s.u0 = s.v0 = 0.003f;
    s.u1 = s.v1 = 0.997f;
    s.alpha = 1.0f;
    s.ang = ang;
    if (flag) s.flags = 0x300a;
    else s.flags = 0x200a;
    s.mode = -1;
    for (i = 0; p[i].tex != -1; i++) {
        s.tex = p[i].tex;
        FUN_0c073360();
        v.x = p[i].x;
        v.y = p[i].y;
        v.z = 0.0f;
        FUN_0c073a30(x, y, 0.0f);
        nlRotateAZ(-ang);
        nlScale(w, h, 0.0f);
        FUN_0c072230(&v, &v);
        s.x = v.x;
        s.y = v.y;
        nlPopMatrix(1);
        FUN_0c07ada0(&s);
    }
}

void FUN_0c038f76(float x, float y, int time, int wait, float size, float big, char *text)
{
    char buf[32];
    int i, n;
    float w;

    if (time < 0) return;
    i = 0;
    n = time / wait;
    for (; i < n; i++) {
        if (*text == 0) break;
        buf[i] = *text++;
    }
    buf[i] = 0;
    w = FUN_0c02806c(buf) * size * 0.5f;
    switch (D_0c2a3994) {
    case 0:
    case 3:
        FUN_0c038b04(0x103, x + w, y, size * 0.9f, buf);
        break;
    case 1:
    case 4:
        FUN_0c038b04(0x103, x + w, y, size * 0.95f, buf);
        break;
    default:
        FUN_0c038b04(0x103, x + w, y, size, buf);
        break;
    }
    pfSize(1.0f, 1.0f);
    if (i != 0) x += FUN_0c02806c(buf) * size;
    if (*text != 0) {
        buf[0] = *text;
        buf[1] = 0;
        switch (time % wait) {
        case 0:
            D_0c2a3994 = 0;
            FUN_0c07c8be(0x000605a9);
        case 3:
            FUN_0c038b04(0x103, x, y, big, buf);
            break;
        case 1:
        case 4:
            FUN_0c038b04(0x103, x, y, (big - size) / 2.0f + size, buf);
            break;
        default:
            FUN_0c038b04(0x103, x, y, size, buf);
            break;
        }
    }
}

void FUN_0c0390d8(float x, float y, int time, float size, float big, char *text)
{
    if (time < 0) return;
    switch (time) {
    case 0:
        D_0c2a3994 = 0;
        FUN_0c07c8be(0x000605a9);
    case 3:
        FUN_0c038b04(0x103, x, y, big, text);
        break;
    case 1:
    case 4:
        FUN_0c038b04(0x103, x, y, (big - size) / 2.0f + size, text);
        break;
    default:
        switch (D_0c2a3994) {
        case 0:
        case 3:
            FUN_0c038b04(0x103, x, y, size * 1.0f, text);
            break;
        case 1:
        case 4:
            FUN_0c038b04(0x103, x, y, size * 0.9f, text);
            break;
        case 2:
        case 5:
            FUN_0c038b04(0x103, x, y, size * 0.8f, text);
            break;
        default:
            FUN_0c038b04(0x103, x, y, size, text);
            break;
        }
        break;
    }
}

void FUN_0c0391d2(float x, float y, float z, int time, float size, float big, int ang, PIECE *p)
{
    if (time < 0) return;
    switch (time) {
    case 0:
        D_0c2a3994 = 0;
        FUN_0c07c8be(0x000405a9);
    case 3:
    case 6:
    case 9:
        FUN_0c038e3a(x, y, z, big, big, ang, 0, p);
        break;
    case 1:
    case 4:
    case 7:
    case 10:
        FUN_0c038e3a(x, y, z, (big - size) / 2.0f + size, (big - size) / 2.0f + size, ang, 0, p);
        break;
    default:
        FUN_0c038e3a(x, y, z, size, size, ang, 1, p);
        break;
    }
}

void FUN_0c039282(float x, float y, float z, int time, int len, float size, float big, int ang, int spin, PIECE *p)
{
    if (time == -20) FUN_0c07c8be(0x000d05a9);
    if (time < 0) return;
    else if (time < len) {
        size = (big - size) * (float)(len - time) * 2.0f / (float)len + size;
        FUN_0c038e3a(x, y, z, size, size, ang + (len - time * spin), 0, p);
    } else {
        FUN_0c0391d2(x, y, z, time - len, size, big, ang, p);
    }
}

void FUN_0c039342(float x, float y, float size, int no)
{
    SPRITE s;

    switch ((no - 1) % 4) {
    case 0:
        s.tex = 730;
        break;
    case 1:
        s.tex = 732;
        break;
    case 2:
        s.tex = 736;
        break;
    case 3:
        s.tex = 738;
        break;
    }
    s.x = x;
    s.y = y;
    s.z = 0.4f;
    s.w = s.h = size * 1.0f;
    s.u0 = s.v0 = 0.0f;
    s.u1 = s.v1 = 1.0f;
    s.ang = 0;
    s.alpha = 1.0f;
    s.flags = 0x270a;
    s.mode = 2;
    FUN_0c07ada0(&s);
}

void FUN_0c0393ea(int time, int wait, float size)
{
    float x, y, z, ang, s, w, w2, small, base;
    int t;                          /* only this copy of time gives the original registers */
    int lang, n, num, i, k;

    if (time < 0) return;
    if (D_0c2a2758 == 1) lang = 1;
    else lang = 0;
    FUN_0c02803a(-1, -1, -1, -1);
    t = time;
    x = 150.0f;
    n = t / wait;
    num = n + 1;
    if (time == 0) {
        for (k = 0; k < 4; k++) D_0c2a3998[k] = 0;
    }
    z = 0.31f;
    if (num > 4) num = 4;
    for (i = 5; i < 9; i++) {
        switch (i) {
        case 5:
            x = 20.0f;
            y = 220.0f;
            break;
        case 6:
            x = 336.0f;
            y = 220.0f;
            break;
        case 7:
            x = 20.0f;
            y = 340.0f;
            break;
        case 8:
            x = 336.0f;
            y = 340.0f;
            break;
        }
        ang = 0.0f;
        if (i - 5 < 4 && D_0c2a3998[i - 5] < 27) {
            if (D_0c2a3998[i - 5] < 20) {
                base = 1.34f;
                ang = FUN_0c070db0(base, (float)(20 - D_0c2a3998[i - 5]));
                if ((i - 5) % 2 == 0) ang = -ang;
                s = 1.0f + (size - 1.0f) * 0.5f;
            } else {
                switch (D_0c2a3998[i - 5] - 20) {
                case 0:
                    D_0c2a3994 = 0;
                    FUN_0c07c8be(0x000405a9);
                case 3:
                case 6:
                    s = size;
                    break;
                case 1:
                case 4:
                case 7:
                    s = 1.0f + (size - 1.0f) * 0.0f;
                    break;
                default:
                    s = 1.0f;
                    break;
                }
            }
        } else {
            switch (D_0c2a3994) {
            case 0:
            case 3:
                s = 1.0f;
                break;
            case 1:
            case 4:
                s = 0.95f;
                break;
            case 2:
            case 5:
                s = 0.9f;
                break;
            default:
                s = 1.0f;
                break;
            }
        }
        FUN_0c03341c(z);
        z -= 0.001f;
        FUN_0c039342(x - ang + 32.0f, y + 32.0f, s, i);
        pfSize(1.0f, 1.0f);
        FUN_0c038b04(267, x - ang + 32.0f, y + 72.0f, s, D_0c0b481c[(i - 1) % 8].name);
        for (k = 0; k < 5; k++) {
            pfSize(1.0f, 1.0f);
            w = FUN_0c02806c(D_0c0b6e74[lang * 9][k].s) * 0.8f;
            small = s * 0.8f;
            FUN_0c038b04(267, x + w * 0.5f - ang + 88.0f, y + (float)(k * 18), small, D_0c0b6e74[lang * 9][k].s);
            pfSize(1.0f, 1.0f);
            w2 = FUN_0c02806c(D_0c0b6e74[i % 9 + lang * 9][k].s) * 0.8f;
            FUN_0c038b04(267, x + w2 * 0.5f - ang + 204.0f, y + (float)(k * 18), s * 0.8f, D_0c0b6e74[i % 9 + lang * 9][k].s);
        }
        D_0c2a3998[i - 5]++;
    }
    FUN_0c03341c(0.3f);
    FUN_0c02803a(0xffcf0000, 0xffcf0000, 0xffcf0000, 0xffcf0000);
}

/* Not in this unit: stand-ins. The first one is the next function (ct2_0c0396e8.c) and has a size, so that the constants of the
   function above come before it. The empty one is there so that the calls above are bsr. */
extern void _builtin_sleep(void);
#define S1 _builtin_sleep();
#define S10 S1 S1 S1 S1 S1 S1 S1 S1 S1 S1

void FUN_0c0397ec(int on, int kind)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
}

void FUN_0c038b04(int flags, float x, float y, float size, char *text)
{
}
