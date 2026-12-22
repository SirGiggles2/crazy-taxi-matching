/* @unit 0C000000-0C000000 -extra=a=400 */
/* Small functions in the gaps between proven ones: empty bodies and constants. */


void Psg_SetPosPtr(int a, float *v);
int GetCollision2D(int a, float b);
void FUN_0c070aa6(void);

void Psg_SetPosVal(int a, float x, float y, float z)
{
    float v[3];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    Psg_SetPosPtr(a, v);
}


int CheckClippingProject3D(float *v, float k)
{
    float a;

    a = v[0] < 0.0f ? -v[0] : v[0];
    return (k * *(float *)0xC13EEC0 - v[2]) > a * *(float *)0xC13EEC4;
}

void exec_GameSystem(void)
{
    void (*f)(void);

    f = ((void (**)(void))0xC08AF88)[*(int *)0xC1EE7EC % 3];
    if (f != 0) {
        f();
    }
}


int pedCarNotInSubway(void)
{
    int *hit;

    hit = (int *)GetCollision2D(0xC1790CC + 120, 20.0f);
    return hit[7] != 21;
}

typedef struct {
    int a;
    int b;
    int c;
} Vec12;

typedef struct {
    short a;
    short b;
    short c;
} Angles6;

int CheckSetDrive(int, int);

int BupProgressCallback(int a, int b, int c, int d)
{
    int *e;

    e = (int *)(0xC291E50 + (short)((short)a * 76));
    e[2] = c;
    e[3] = d;
    e[4] = b;
    if (b == 1) {
        CheckSetDrive(a, b);                                 /* the drive and the operation, as the library gave them */
    }
    return 0;
}

extern int VR_mode;
extern Vec12 Cam_Pos;
extern Vec12 Cam_Tgt;
extern Angles6 Cam_Ang;
extern int save_VR_mode[];
extern Vec12 save_Cam_Pos;
extern Vec12 save_Cam_Tgt;
extern Angles6 save_Cam_Ang;

void camSave(void)
{
    save_VR_mode[0] = VR_mode;
    save_Cam_Pos = Cam_Pos;
    save_Cam_Tgt = Cam_Tgt;
    save_Cam_Ang = Cam_Ang;
}

typedef struct {
    int v[2];
} Words2;

typedef struct {
    int v[7];
} Words7;

void camGetOnScript();
void camGetOffScript();

void KyaCamera(int a)
{
    void (*t[2])() = {camGetOnScript, camGetOffScript};
    void (*f)();

    f = t[a];
    f();
}

void psgCallEnter(int a, int b, int c)
{
    Words7 t;

    t = *(Words7 *)0xC0D5A98;
    ((void (*)(int, int, int *))t.v[b])(a, c, t.v);
}

