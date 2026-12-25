/* @unit 0C068E28-0C069394 @data 0C10F5C0-0C10F5E8 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C068E28-0C069394: the time a customer gives, on its way from the customer to its place on the screen; and
 * the sounds of a motion, each started some frames later by an event.
 * The time display is from ct1_0c06f8b0.c (Crazy Taxi 1). */

typedef struct tagNLpoint3 { float x, y, z; } NLpoint3;
typedef struct { float x, y; } POINT2;

typedef struct {
    int pad00[10];
    NLpoint3 pos;                   /* 0x28 */
    NLpoint3 from;                  /* 0x34 */
} CUSTOMER;

typedef struct {
    int pad00[17];
    int time;                       /* 0x44 */
    int f48;
    int limit;                      /* 0x4c */
} GAMETIME;

typedef struct {                    /* the time left, moving to its place on the screen */
    int step;
    int f04;
    float x, y;                     /* 0x08 */
    float vx, vy;                   /* 0x10 */
    float sx, sy;                   /* 0x18 */
    float turn;                     /* 0x20 */
} TIMEDISP;

typedef struct {                    /* event: one sound after some frames */
    int pad00[5];
    int no;                         /* 0x14 */
    int time;                       /* 0x18 */
    int arg;                        /* 0x1c */
} SOUNDEV;

typedef struct { int motion, no; int frame; } STEPSOUND;    /* list ends with motion 0 */
typedef struct { int *motion; int pad04[4]; int *next; int pad18[2]; float speed; } MOTION;

extern GAMETIME D_0c1eada4;
extern TIMEDISP D_0c2b8764;
extern int D_0c1ea820, D_0c2aa3f0;

float _builtin_sqrtf(float x);
void FUN_0c073360(void);
void nlMakeModelViewProjectMatrix(float w, float h);
void nlProjectScreen(NLpoint3 *in, POINT2 *out);
void nlPopMatrix(int n);
void FUN_0c0503e6(float x, float y);
void FUN_0c0503f0(float x, float y);
void FUN_0c0503fa(float r, float g, float b);
void FUN_0c0503b4(int *time);
void FUN_0c058ca6(int no, int arg);
void nlCloseEvent(void *e);
void *set_event(int size, void *f);

void psgTimeDispInit(void)
{
    D_0c2b8764.step = D_0c2b8764.f04 = 0;
    D_0c2b8764.x = 420.0f;
    D_0c2b8764.y = 250.0f;
    D_0c2b8764.vx = -1.0f;
    D_0c2b8764.vy = -30.0f;
    D_0c2b8764.sx = D_0c2b8764.sy = 0.5f;
    D_0c2b8764.turn = 15.0f;
    FUN_0c0503e6(D_0c2b8764.x, D_0c2b8764.y);
    FUN_0c0503f0(0.5f, 0.5f);
    FUN_0c0503fa(0.9f, 0.9f, 0.6f);
}

void FUN_0c068794(CUSTOMER *c)
{
    POINT2 s;
    float dx, dy, len;
    int n;

    if (D_0c2aa3f0 == 1) {
        FUN_0c0503f0(0.0f, 0.0f);
        return;
    }
    switch (D_0c2b8764.step) {
    case 0:
        D_0c2b8764.step++;
        break;
    case 1:
        FUN_0c073360();
        nlMakeModelViewProjectMatrix(640.0f, 480.0f);
        nlProjectScreen(&c->from, &s);
        nlPopMatrix(1);
        D_0c2b8764.x = s.x;
        D_0c2b8764.y = s.y;
        FUN_0c0503e6(D_0c2b8764.x, D_0c2b8764.y);
        if (D_0c1ea820 != 2)
            FUN_0c0503b4(&D_0c1eada4.time);
        D_0c2b8764.step++;
        break;
    case 2:
        FUN_0c073360();
        nlMakeModelViewProjectMatrix(640.0f, 480.0f);
        nlProjectScreen(&c->pos, &s);
        nlPopMatrix(1);
        s.x += 28.0f;
        s.y += -28.0f;
        dx = s.x - D_0c2b8764.x;
        dy = s.y - D_0c2b8764.y;
        len = _builtin_sqrtf(dx * dx + dy * dy);
        if (len < 5.0f) {
            D_0c2b8764.vx = D_0c2b8764.vy = 1.0f;
            D_0c2b8764.step++;
        } else {
            dy /= len;
            dx /= len;
            D_0c2b8764.x += 0.9f * dx + D_0c2b8764.turn * dy;
            D_0c2b8764.y += dy * 0.9f - D_0c2b8764.turn * dx;
            D_0c2b8764.turn *= 0.94f;
        }
    case 3:
        FUN_0c073360();
        nlMakeModelViewProjectMatrix(640.0f, 480.0f);
        nlProjectScreen(&c->pos, &s);
        nlPopMatrix(1);
        s.x += 28.0f;
        s.y += -28.0f;
        D_0c2b8764.vx += 0.18f * (s.x - D_0c2b8764.x - D_0c2b8764.vx);
        D_0c2b8764.x += D_0c2b8764.vx;
        D_0c2b8764.y += 0.25f * (s.y - D_0c2b8764.y);
        FUN_0c0503e6(D_0c2b8764.x, D_0c2b8764.y);
        if (D_0c1eada4.time > D_0c1eada4.limit)
            break;
        FUN_0c0503fa(1.0f, 0.33f, 0.0f);
        D_0c2b8764.step++;
        break;
    case 4:
        FUN_0c073360();
        nlMakeModelViewProjectMatrix(640.0f, 480.0f);
        nlProjectScreen(&c->pos, &s);
        nlPopMatrix(1);
        s.x += 28.0f;
        s.y += -28.0f;
        D_0c2b8764.vx += 0.18f * (s.x - D_0c2b8764.x - D_0c2b8764.vx);
        D_0c2b8764.x += D_0c2b8764.vx;
        D_0c2b8764.y += 0.25f * (s.y - D_0c2b8764.y);
        FUN_0c0503e6(D_0c2b8764.x, D_0c2b8764.y);
        if (D_0c1eada4.time <= 0)
            D_0c2b8764.step++;
        if (D_0c1eada4.time < 180) {
            float size[5] = { 0.0f, 0.08f, 0.14f, 0.08f, 0.0f };

            n = D_0c1eada4.time % 30;
            D_0c2b8764.sx = size[n % 5] + 0.5f;
            D_0c2b8764.sy = size[n % 5] + 0.5f;
        } else {
            n = D_0c1eada4.time % 60;
            if (n < 30) {
                D_0c2b8764.sx += 0.01f;
                D_0c2b8764.sy += 0.01f;
            } else if (n < 45) {
                D_0c2b8764.sx -= (D_0c2b8764.sx + -0.5f) * 0.01f;
                D_0c2b8764.sy -= (D_0c2b8764.sy + -0.5f) * 0.01f;
            } else {
                float size[5] = { 0.0f, 0.06f, 0.12f, 0.06f, 0.0f };

                D_0c2b8764.sx = size[n % 5] + 0.5f;
                D_0c2b8764.sy = size[n % 5] + 0.5f;
            }
        }
        FUN_0c0503f0(D_0c2b8764.sx, D_0c2b8764.sy);
        break;
    case 5:
        break;
    }
}

void FUN_0c068bbe(SOUNDEV *e)
{
    int n;

    e->time = n = e->time - 1;
    if (e->time > 0) return;
    FUN_0c058ca6(e->no, e->arg);
    nlCloseEvent(e);
}

void FUN_0c068be8(int no, int time, int arg)
{
    SOUNDEV *e;

    e = set_event(sizeof(SOUNDEV), FUN_0c068bbe);
    if (e) {
        e->no = no;
        e->time = time;
        e->arg = arg;
    }
}

void FUN_0c068c14(STEPSOUND *s, MOTION *m, float speed)
{
    int *motion;
    int wait;

    if (s == 0) return;
    if (m->speed > 0.0f) {
        motion = m->next;
        wait = 1.0f / m->speed;
    } else {
        motion = m->motion;
        wait = 0;
    }
    for (; s->motion; s++) {
        if (s->motion == (int)motion) FUN_0c068be8(s->no, (int)(s->frame / speed) + wait, 2);
    }
}
