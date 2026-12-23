/* @unit 0C02BBD4-0C02BD84 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02BBD4-0C02BD84: load what the next course needs
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern char D_0c177768[];           /* heap */
extern char *D_0c177764;
extern int D_0c1ebf2c, D_0c1ebf54;  /* course, in a game */
extern int D_0c0e4108;              /* loaded course */
extern char D_0c08a4f8[], D_0c08a504[], D_0c08a514[], D_0c08a524[], D_0c08a534[];
#define REPLAY_DATA ((char *)0x0C30C000)
void nlInitHeapMemory(char *heap, int size);
void nlInitEvent(void);
void gdc_StopStreamSongAll(void);
void Voice_Clear(void);
void gdc_SpriteSetMBox(void);
void gdc_SpriteSetGame(void);
void Init_Adv_Sprite(void);
void pfSetFont(int n);
void pfColor(int a, int b, int c, int d);
void pfSize(float x, float y);
float pfLength(char *s);
void pfLocate(float x, float y);
void pfPuts(char *s);
void frameFlip(void);
void loadCity(int no, int n);
void CourseTableSet(int no);
void gdc_CarSoundLoad(void);
void gdc_FileLoad(char *to, char *name, int size);

void req_load(void)
{
    D_0c177764 = D_0c177768;
    nlInitHeapMemory(D_0c177764, 0x30000);
    nlInitEvent();
    gdc_StopStreamSongAll();
    Voice_Clear();
    if (D_0c1ebf54 != 0) {
        switch (D_0c1ebf2c) {
        case 2:
            gdc_SpriteSetMBox();
            break;
        default:
            gdc_SpriteSetGame();
        }
    }
    Init_Adv_Sprite();
    if (D_0c0e4108 != D_0c1ebf2c) {
        D_0c0e4108 = D_0c1ebf2c;
        if (D_0c1ebf54 != 0) {
            pfSetFont(0);
            pfColor(-1, -1, -1, -1);
            pfSize(1.0f, 1.0f);
            pfLocate(-(pfLength(D_0c08a4f8) * 0.5f) + 320.0f, 240.0f);
            pfPuts(D_0c08a4f8);
            frameFlip();
            frameFlip();
        }
        loadCity(D_0c1ebf2c, 0);
        CourseTableSet(D_0c1ebf2c);
    } else if (D_0c1ebf2c == 2) {
        gdc_CarSoundLoad();
    }
    if (D_0c1ebf54 == 0) {
        if (D_0c1ebf2c == 0) {
            gdc_FileLoad(REPLAY_DATA, D_0c08a504, 0x1C000);
        } else {
            gdc_FileLoad(REPLAY_DATA, D_0c08a514, 0x1C000);
        }
    } else {
        if (D_0c1ebf2c == 0) {
            gdc_FileLoad(REPLAY_DATA, D_0c08a524, 0x1C000);
        } else {
            gdc_FileLoad(REPLAY_DATA, D_0c08a534, 0x1C000);
        }
    }
}
