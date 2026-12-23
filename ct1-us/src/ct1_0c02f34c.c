/* Partial, not a build unit yet: 0C02F34C-0C02FE80, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C02F34C-0C02FE80: loading a city: sounds, tables, textures; sprite sets; the logo sprite.
 * The end of ct1_0c02d438.c: Sega's code calls gdc_CourseTexFree with bsr and never keeps the address of gdc_FileLoad. Score it only behind that
 * file's code (join the two), alone it looks worse. Every function there is at 0 in codediff, but loadCity is 3 halfwords off in port.py. */

typedef struct { int w; } ADXF;
typedef struct {
    unsigned char state;        /* 00: 0 free, 1 wanted, 2 to open, 3 reading, 4 ready */
    int no;                     /* 04: file number of the piece, -1 none */
    int len;                    /* 08: blocks that follow and belong to the piece */
    int age;                    /* 0C */
    int used;                   /* 10 */
    int buf;                    /* 14 */
} BLOCK;
typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float f2c;                  /* 2C */
    int i30, flag;              /* 30 */
} SPR;

extern BLOCK D_0c26a2fc[289];
extern ADXF *D_0c26a2f8;
extern int D_0c26be14;
extern int D_0c26be18;
extern int D_0c1ebf30;
extern int D_0c177208;
extern int D_0c29eec8;
extern int D_0c26be98;                          /* landmark: reading */
extern ADXF *D_0c26be94;
extern int D_0c26bea0;                          /* loading runs */
extern int D_0c26bea4;                          /* sprite set in memory: 1 title, 2 menu, 3 game, 4 mode 4, 5 box */
extern int D_0c0e4108;
extern SPR D_0c26bea8;
extern int D_0c0e91d8[], D_0c0e9268[], D_0c0e9380[];
extern char D_0c08ca74[], D_0c08ca80[], D_0c08ca8c[], D_0c08ca98[], D_0c08caa4[], D_0c08cab0[], D_0c08cabc[], D_0c08cac8[];
extern char D_0c08cad4[], D_0c08cae0[], D_0c08caec[], D_0c08caf8[], D_0c08cb04[], D_0c08cb10[];
extern char D_0c08cb1c[], D_0c08cb28[], D_0c08cb34[], D_0c08cb40[], D_0c08cb4c[], D_0c08cb58[];
extern char D_0c08cb64[], D_0c08cb70[], D_0c08cb7c[], D_0c08cb88[], D_0c08cb94[], D_0c08cba0[];
extern char D_0c08cbac[], D_0c08cbb8[], D_0c08cbc4[], D_0c08cbd0[], D_0c08cbdc[];
extern short D_0c08a688[], D_0c08a828[], D_0c08aa28[], D_0c08a808[];
extern char D_0c08abc8[], D_0c08add0[], D_0c08af60[], D_0c08b140[], D_0c08b578[];
extern char D_0c1420e0[], D_0c1428a0[], D_0c1429e0[], D_0c142b20[], D_0c1438c0[], D_0c143940[];
extern char D_0c143990[], D_0c143d00[], D_0c144310[], D_0c144a30[], D_0c144bd0[];

void ADXF_Stop(ADXF *f);
void ADXF_Close(ADXF *f);
void nlSetCommonTextureOffset(int no);
int nlsndPackLoad(void *data, int bank);
int nlsndPackFree(int bank);
void nlSetPaletteData(int first, void *data, int num);
void nlObjPutSetReplaceTextureDirName(void *tbl, void *dir);
void nlSpriteFreeTexture(void *tbl, void *dir);
void nlSetBackColor(int a, int b, int c);
void D_0c07d018(SPR *spr);
void gdc_FileLoadStop(void);
void gdc_FileLoadSetup(int city);

#define LOAD_BUF ((void *)0xcb40000)
int gdc_FileLoad(void *to, char *name, unsigned int size);
void gdc_CourseBlockInit(void);
void gdc_CourseBlockReset(void);
void gdc_CourseLoadExec(void);
void gdc_LandmarkInit(void);
void gdc_FileLoadInitAll(int city);
void gdc_LandmarkLoadExec(void);
void gdc_CourseObjTexLoad(int *obj);
void gdc_CourseObjGroupSet(int city);
void gdc_CourseTexLoad(void);
void gdc_CourseTexFree(void);
void gdc_CourseSet(int city);

void loadCity(int city, int old)
{
    void *obj = (void *)0xce90000;
    void *buf = LOAD_BUF;
    unsigned int size = 0x8000;

    switch (old) {
    case -1:
        break;
    default:
        gdc_FileLoadStop();
        break;
    }
    nlSetCommonTextureOffset(2000);
    switch (city) {
    case 0:
        nlsndPackFree(5);
        nlsndPackFree(4);
        gdc_FileLoad(buf, D_0c08ca74, 0);
        nlsndPackLoad(buf, 4);
        if (D_0c1ebf30 == 2 && D_0c177208 < 4) {
            gdc_FileLoad(buf, D_0c08ca80, 0);
            nlsndPackLoad(buf, 5);
        } else {
            gdc_FileLoad(buf, D_0c08ca8c, 0);
            nlsndPackLoad(buf, 5);
        }
        gdc_FileLoad(buf, D_0c08ca98, 0);
        gdc_FileLoad((void *)0xc5e0000, D_0c08caa4, 0);
        if (old != -1) gdc_CourseTexFree();
        gdc_CourseSet(city);
        gdc_CourseTexLoad();
        gdc_CourseObjTexLoad(D_0c0e91d8);
        gdc_FileLoad(buf, D_0c08cab0, 0);
        gdc_FileLoad(obj, D_0c08cabc, size);
        gdc_FileLoad((void *)0xc328000, D_0c08cac8, 0);
        break;
    case 1:
        nlsndPackFree(5);
        nlsndPackFree(4);
        gdc_FileLoad(buf, D_0c08cad4, 0);
        nlsndPackLoad(buf, 4);
        if (D_0c1ebf30 == 2 && D_0c177208 < 4) {
            gdc_FileLoad(buf, D_0c08ca80, 0);
            nlsndPackLoad(buf, 5);
        } else {
            gdc_FileLoad(buf, D_0c08ca8c, 0);
            nlsndPackLoad(buf, 5);
        }
        gdc_FileLoad(buf, D_0c08cae0, 0);
        gdc_FileLoad((void *)0xc5e0000, D_0c08caec, 0);
        if (old != -1) gdc_CourseTexFree();
        gdc_CourseSet(city);
        gdc_CourseTexLoad();
        gdc_CourseObjTexLoad(D_0c0e9268);
        gdc_FileLoad(buf, D_0c08caf8, 0);
        gdc_FileLoad(obj, D_0c08cb04, size);
        gdc_FileLoad((void *)0xc328000, D_0c08cb10, 0);
        break;
    case 2:
        nlsndPackFree(5);
        nlsndPackFree(4);
        gdc_FileLoad(buf, D_0c08cb1c, 0);
        nlsndPackLoad(buf, 4);
        if (D_0c177208 < 4) {
            gdc_FileLoad(buf, D_0c08ca80, 0);
            nlsndPackLoad(buf, 5);
        } else {
            gdc_FileLoad(buf, D_0c08ca8c, 0);
            nlsndPackLoad(buf, 5);
        }
        gdc_FileLoad(buf, D_0c08cb28, 0);
        gdc_FileLoad((void *)0xc5e0000, D_0c08cb34, 0);
        if (old != -1) gdc_CourseTexFree();
        gdc_CourseSet(city);
        gdc_CourseTexLoad();
        gdc_CourseObjTexLoad(D_0c0e9380);
        gdc_FileLoad(buf, D_0c08cb40, 0);
        gdc_FileLoad(obj, D_0c08cb4c, size);
        gdc_FileLoad((void *)0xc328000, D_0c08cb58, 0);
        break;
    }
    nlSetCommonTextureOffset(1500);
    gdc_CourseObjGroupSet(city);
    gdc_FileLoadSetup(city);
}

void gdc_CarSoundLoad(void)
{
    if (D_0c177208 < 4) {
        nlsndPackFree(5);
        gdc_FileLoad(LOAD_BUF, D_0c08ca80, 0);
        nlsndPackLoad(LOAD_BUF, 5);
    } else {
        nlsndPackFree(5);
        gdc_FileLoad(LOAD_BUF, D_0c08ca8c, 0);
        nlsndPackLoad(LOAD_BUF, 5);
    }
    gdc_FileLoad(LOAD_BUF, D_0c08cb40, 0);
    gdc_FileLoad((void *)0xce90000, D_0c08cb4c, 0x8000);
}

void gdc_FileLoadExec(void)
{
    if (D_0c26bea0 == 1) {
        gdc_CourseLoadExec();
        gdc_LandmarkLoadExec();
    }
}

void FUN_0c02f65c(void)
{
    D_0c26bea0 = 1;
}

void gdc_FileLoadStop(void)
{
    D_0c26bea0 = 0;
    if (D_0c26be18 == 1) {
        if (D_0c26a2fc[D_0c26be14].state == 3) {
            ADXF_Stop(D_0c26a2f8);
            ADXF_Close(D_0c26a2f8);
        }
        D_0c26be18 = 0;
        D_0c26a2fc[D_0c26be14].state = 1;
    }
    if (D_0c26be98 == 1) ADXF_Close(D_0c26be94);
}

void gdc_FileLoadInit(void)
{
    D_0c26be14 = -1;
    D_0c26be18 = 0;
    gdc_CourseBlockInit();
    gdc_LandmarkInit();
    D_0c26bea0 = 1;
}

void gdc_FileLoadSetup(int city)
{
    gdc_CourseBlockReset();
    gdc_FileLoadInitAll(city);
    D_0c26bea0 = 1;
}

void FUN_0c02f766(void)
{
}

void gdc_SpriteSetInit(void)
{
    nlSetPaletteData(0, D_0c08a688, 256);
    nlSetPaletteData(256, D_0c08a828, 256);
    nlSetPaletteData(512, D_0c08aa28, 256);
    nlSetPaletteData(768, D_0c08a808, 16);
    nlSetCommonTextureOffset(0);
    gdc_FileLoad(LOAD_BUF, D_0c08cb64, 0);
    nlObjPutSetReplaceTextureDirName(D_0c1420e0, D_0c08abc8);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(140);
        gdc_FileLoad(LOAD_BUF, D_0c08cb70, 0);
        nlObjPutSetReplaceTextureDirName(D_0c1428a0, D_0c08add0);
    } else {
        nlSetCommonTextureOffset(175);
        gdc_FileLoad(LOAD_BUF, D_0c08cb7c, 0);
        nlObjPutSetReplaceTextureDirName(D_0c1429e0, D_0c08add0);
    }
    nlSetCommonTextureOffset(630);
    gdc_FileLoad(LOAD_BUF, D_0c08cb88, 0);
    nlObjPutSetReplaceTextureDirName(D_0c143990, D_0c08add0);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(720);
        gdc_FileLoad(LOAD_BUF, D_0c08cb94, 0);
        nlObjPutSetReplaceTextureDirName(D_0c143d00, D_0c08add0);
    } else {
        nlSetCommonTextureOffset(860);
        gdc_FileLoad(LOAD_BUF, D_0c08cba0, 0);
        nlObjPutSetReplaceTextureDirName(D_0c144310, D_0c08af60);
    }
    nlSetCommonTextureOffset(0);
    D_0c26bea4 = 2;
}

void gdc_SpriteSetMenu(void)
{
    if (D_0c26bea4 == 2 || D_0c26bea4 == 5) return;
    gdc_CourseTexFree();
    if (D_0c26bea4 == 3) {
        nlSetCommonTextureOffset(240);
        nlSpriteFreeTexture(D_0c142b20, D_0c08b578);
        if (D_0c29eec8 == 0) {
            nlSetCommonTextureOffset(510);
            nlSpriteFreeTexture(D_0c1438c0, D_0c08b140);
        } else {
            nlSetCommonTextureOffset(520);
            nlSpriteFreeTexture(D_0c143940, D_0c08b140);
        }
    }
    if (D_0c26bea4 == 1) {
        nlSetCommonTextureOffset(210);
        nlSpriteFreeTexture(D_0c144bd0, 0);
    }
    nlSetCommonTextureOffset(630);
    gdc_FileLoad(LOAD_BUF, D_0c08cb88, 0);
    nlObjPutSetReplaceTextureDirName(D_0c143990, D_0c08add0);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(720);
        gdc_FileLoad(LOAD_BUF, D_0c08cb94, 0);
        nlObjPutSetReplaceTextureDirName(D_0c143d00, D_0c08add0);
    } else {
        nlSetCommonTextureOffset(860);
        gdc_FileLoad(LOAD_BUF, D_0c08cba0, 0);
        nlObjPutSetReplaceTextureDirName(D_0c144310, D_0c08af60);
    }
    nlSetCommonTextureOffset(0);
    D_0c26bea4 = 2;
    D_0c0e4108 = 3;
}

void gdc_SpriteSetGame(void)
{
    if (D_0c26bea4 == 3) return;
    if (D_0c26bea4 == 5) {
        gdc_CourseTexFree();
        nlSetCommonTextureOffset(530);
        nlSpriteFreeTexture(D_0c144a30, 0);
    }
    nlSetCommonTextureOffset(630);
    nlSpriteFreeTexture(D_0c143990, D_0c08add0);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(720);
        nlSpriteFreeTexture(D_0c143d00, D_0c08add0);
    } else {
        nlSetCommonTextureOffset(860);
        nlSpriteFreeTexture(D_0c144310, D_0c08af60);
    }
    nlSetCommonTextureOffset(240);
    gdc_FileLoad(LOAD_BUF, D_0c08cbac, 0);
    nlObjPutSetReplaceTextureDirName(D_0c142b20, D_0c08b578);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(510);
        gdc_FileLoad(LOAD_BUF, D_0c08cbb8, 0);
        nlObjPutSetReplaceTextureDirName(D_0c1438c0, D_0c08b140);
    } else {
        nlSetCommonTextureOffset(520);
        gdc_FileLoad(LOAD_BUF, D_0c08cbc4, 0);
        nlObjPutSetReplaceTextureDirName(D_0c143940, D_0c08b140);
    }
    nlSetCommonTextureOffset(0);
    D_0c26bea4 = 3;
    D_0c0e4108 = 3;
}

void gdc_SpriteSetMode4(void)
{
    if (D_0c26bea4 == 4) return;
    nlSetCommonTextureOffset(630);
    nlSpriteFreeTexture(D_0c143990, D_0c08add0);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(720);
        nlSpriteFreeTexture(D_0c143d00, D_0c08add0);
    } else {
        nlSetCommonTextureOffset(860);
        nlSpriteFreeTexture(D_0c144310, D_0c08af60);
    }
    nlSetCommonTextureOffset(530);
    gdc_FileLoad(LOAD_BUF, D_0c08cbd0, 0);
    nlObjPutSetReplaceTextureDirName(D_0c144a30, 0);
    nlSetCommonTextureOffset(0);
    D_0c26bea4 = 4;
    D_0c0e4108 = 3;
}

void gdc_SpriteSetMBox(void)
{
    if (D_0c26bea4 != 5) {
        nlSetCommonTextureOffset(530);
        gdc_FileLoad(LOAD_BUF, D_0c08cbd0, 0);
        nlObjPutSetReplaceTextureDirName(D_0c144a30, 0);
        nlSetCommonTextureOffset(0);
        D_0c26bea4 = 5;
        D_0c0e4108 = 3;
    }
}

void gdc_SpriteSetAdv(void)
{
    if (D_0c26bea4 == 1) return;
    if (D_0c26bea4 == 2) {
        nlSetCommonTextureOffset(630);
        nlSpriteFreeTexture(D_0c143990, D_0c08add0);
        if (D_0c29eec8 == 0) {
            nlSetCommonTextureOffset(720);
            nlSpriteFreeTexture(D_0c143d00, D_0c08add0);
        } else {
            nlSetCommonTextureOffset(860);
            nlSpriteFreeTexture(D_0c144310, D_0c08af60);
        }
    }
    if (D_0c26bea4 == 3) {
        gdc_CourseTexFree();
        nlSetCommonTextureOffset(240);
        nlSpriteFreeTexture(D_0c142b20, D_0c08b578);
        if (D_0c29eec8 == 0) {
            nlSetCommonTextureOffset(510);
            nlSpriteFreeTexture(D_0c1438c0, D_0c08b140);
        } else {
            nlSetCommonTextureOffset(520);
            nlSpriteFreeTexture(D_0c143940, D_0c08b140);
        }
    }
    if (D_0c26bea4 == 5) {
        gdc_CourseTexFree();
        nlSetCommonTextureOffset(530);
        nlSpriteFreeTexture(D_0c144a30, 0);
        nlSetCommonTextureOffset(630);
        nlSpriteFreeTexture(D_0c143990, D_0c08add0);
        if (D_0c29eec8 == 0) {
            nlSetCommonTextureOffset(720);
            nlSpriteFreeTexture(D_0c143d00, D_0c08add0);
        } else {
            nlSetCommonTextureOffset(860);
            nlSpriteFreeTexture(D_0c144310, D_0c08af60);
        }
    }
    nlSetCommonTextureOffset(210);
    gdc_FileLoad(LOAD_BUF, D_0c08cbdc, 0);
    nlObjPutSetReplaceTextureDirName(D_0c144bd0, 0);
    nlSetCommonTextureOffset(0);
    D_0c26bea4 = 1;
    D_0c0e4108 = 3;
}

void InitAdvLogoSprite(void)
{
    SPR *s = &D_0c26bea8;

    s->z = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->ang = 0;
    s->flag = 0x80a;
    s->f2c = 1.0f;
    s->i30 = 2;
    s->sx = s->sy = 1.0f;
    nlSetBackColor(0xffbfbfbf, 0xffbfbfbf, 0xffbfbfbf);
}

void PutAdvLogoSprite(void)
{
    D_0c26bea8.no = 219;
    D_0c26bea8.x = 320.0f;
    D_0c26bea8.y = 384.0f;
    D_0c07d018(&D_0c26bea8);
    D_0c26bea8.no = 220;
    D_0c26bea8.x = 320.0f;
    D_0c26bea8.y = 224.0f;
    D_0c07d018(&D_0c26bea8);
}
