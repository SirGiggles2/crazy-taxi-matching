/* @unit 0C149CA8-0C149CEC +res00 */
extern char g_8c20ac30[];
extern char *g_8c47317c;
extern unsigned int g_8c45f940[];
extern int g_8c20ccd0;
struct hw_pair { unsigned int *addr; unsigned int val; };
extern struct hw_pair g_8c20975c[];
struct chain_node { void (*fn)(int); struct chain_node *next; int arg; };
extern struct chain_node *g_8c461818[];
struct vmsfs_c { int w0; int flag; int pad[3]; int p[6]; int rest[21]; };
extern struct vmsfs_c g_8c462180[];
extern char g_8c461c1c[];
extern void (*g_8c461b9c[])(void);
struct fbq { int f0; struct fbq *f4; struct fbq *f8; };
struct dmaent { int f0; int f4; int f8; int f12; int f16; int f20; int f24; short s28; short s30; };
struct adxb { int f0; int f4; void *f8; };
extern int kdSetGunTrigger(int a);
extern void kdSetGunCallback(void *fn, void *arg);
extern int mpdrv_set_hreset(void);
extern void kdRecvFrame(void);
extern int mpdrv_setcmd(int port, int cmd, int *buf, int len, int a5, int a6);
extern int mwRnaGetSfreq(int *rna);
extern void _divlu(void);
extern void _modlu(void);
extern void mwlRnaAddRdPos(void *rna);
extern void mwRnaErrCallFunc(char *fmt, ...);
extern void ADXPD_Stop(void *pd);
extern int kmiWriteRegister(int reg, int val);
void pdGunSetTrigger(int x);

void pdGunSetTrigger(int x)
{
    switch (x) {
    case 0: kdSetGunTrigger(0); break;
    case 6: kdSetGunTrigger(1); break;
    case 12: kdSetGunTrigger(2); break;
    case 18: kdSetGunTrigger(3); break;
    }
}

void FUN_0c149cdc(void *fn, void *arg)
{
    kdSetGunCallback(fn, arg);
}
