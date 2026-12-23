/* @unit 0C073E40-0C073F74 +r32 -align16 -macsave=1 -round=zero */
/* The nl library, the system configuration. */

typedef struct {
    int size, flag;
    int **surface;
    int num, width, f20, f24, texture;
    int *buffer;
    int f36, f40;
    float f44, f48, f52, f56, f60;
    int pad[7];
    int f92;
} CONFIG;

extern CONFIG D_0c2ac170;
extern int *D_0c2ac1d0[2];
extern int D_0c2ac1d8, D_0c2ac1dc, D_0c2ac1e0;
extern int D_0c2ac1e4[], D_0c2ac20c[], D_0c2ac800[];
void kmChangeLatencyModel(int a, int b);

void nl_system_config_init(int texture)
{
    D_0c2ac170.size = 96;
    D_0c2ac170.flag = 0;
    D_0c2ac1d0[0] = D_0c2ac1e4;
    D_0c2ac1d0[1] = D_0c2ac20c;
    D_0c2ac170.surface = D_0c2ac1d0;
    D_0c2ac170.num = 2;
    D_0c2ac170.width = 640;
    D_0c2ac170.f20 = 0;
    D_0c2ac170.f24 = 0;
    D_0c2ac170.texture = texture;
    D_0c2ac170.buffer = D_0c2ac800;
    D_0c2ac170.f36 = 0xacc00000;
    D_0c2ac170.f40 = 0x100000;
    D_0c2ac170.f44 = 70.0f;
    D_0c2ac170.f48 = 5.0f;
    D_0c2ac170.f52 = 25.0f;
    D_0c2ac170.f56 = 0.0f;
    D_0c2ac170.f60 = 0.0f;
    D_0c2ac170.f92 = 0;
    D_0c2ac1d8 = 3;
    D_0c2ac1dc = 0;
}

void nlSysSetTextureSize(int size)
{
    D_0c2ac170.texture = size;
}

void nlSysUseLatency2V(void)
{
    if (D_0c2ac1e0 == 1) {
        D_0c2ac170.f92 = 32;
        D_0c2ac170.flag |= 16;
        D_0c2ac1d8 = 2;
    } else {
        kmChangeLatencyModel(1, 32);
    }
}

void FUN_0c073f00(void)
{
    if (D_0c2ac1e0 == 1) {
        D_0c2ac170.f92 = 0;
        D_0c2ac170.flag &= ~16;
        D_0c2ac1d8 = 3;
    } else {
        kmChangeLatencyModel(0, 0);
    }
}
