/* @unit 0C02B2D0-0C02B48C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02B2D0-0C02B48C: start of the title loop and the logo screens
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c1ebf2c;              /* course */
extern int D_0c1ebf58, D_0c1ebf5c, D_0c1ebf60;     /* state, pass, time */
extern int D_0c1ec054, D_0c1ec05c, D_0c1ec488, D_0c1ec48c, D_0c1ec490;
typedef struct { int on; int push; } PAD;
extern PAD D_0c1ebf6c[];
extern int D_0c2a691c;
extern char D_0c08a4a8[], D_0c880000[];
void Init_Adv_Sprite(void);
void Init_SEGA_LOGO(void);
void gdc_SpriteSetAdv(void);
void Put_SEGA_LOGO2(void);
void req_load(void);
void gdc_PlayStreamSong(int no);
void InitAdvLogoSprite(void);
void PutAdvLogoSprite(void);
void gdc_FileLoad(char *to, char *name, int n);
void PatchMotion(void);


void AdvNextCourseMode(void)
{
    D_0c1ebf5c = 0;
    switch (D_0c1ec488) {
    case 0:
        D_0c1ebf2c = D_0c1ec488;
        D_0c1ec488 = 1;
        break;
    case 1:
        D_0c1ebf2c = D_0c1ec488;
        D_0c1ec488 = 0;
        break;
    }
}

void AdvStateStart(void)
{
    D_0c1ec490 = 0;
    D_0c1ebf58++;
    D_0c1ebf60 = 0;
    AdvNextCourseMode();
    D_0c1ec054 = 17;
    Init_Adv_Sprite();
    Init_SEGA_LOGO();
    gdc_SpriteSetAdv();
}

void AdvStateLogo(void)
{
    D_0c1ebf60++;
    switch (D_0c1ec490) {
    case 0:
        if (D_0c1ebf60 < 120 && (D_0c1ebf6c[0].push & 8)) {
            D_0c2a691c = 120;
            D_0c1ebf60 = 120;
        }
        Put_SEGA_LOGO2();
        if (D_0c1ebf60 == 123) {
            D_0c1ec05c = 0;
            req_load();
            D_0c1ebf60 += D_0c1ec05c;
        }
        if (D_0c1ebf5c == 1 && D_0c1ebf60 == 120) {
            gdc_PlayStreamSong(4);
        }
        if (D_0c1ebf5c == 0 && D_0c1ebf60 >= 300) {
            D_0c1ec490 = 1;
            D_0c1ebf60 = 0;
        } else if (D_0c1ebf5c == 1 && D_0c1ebf60 >= 410) {
            D_0c1ebf58 = 6;
        }
        break;
    case 1:
        D_0c1ec490++;
        InitAdvLogoSprite();
    case 2:
        PutAdvLogoSprite();
        if (D_0c1ebf60 == 5) {
            if (D_0c1ec48c == -1) {     /* nested: && takes r2 for the call, Sega has r1 */
                D_0c1ec05c = 0;
                gdc_FileLoad(D_0c880000, D_0c08a4a8, 0);
                PatchMotion();
                D_0c1ebf60 += D_0c1ec05c;
                D_0c1ec48c = 1;
            }
        }
        if (D_0c1ebf60 >= 180) {
            D_0c1ebf58 = 6;
        }
        break;
    }
}
