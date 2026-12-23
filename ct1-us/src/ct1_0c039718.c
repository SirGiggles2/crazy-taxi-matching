/* @unit 0C039718-0C039978 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C039718-0C039978: the staff roll
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c2841e8;              /* frame */
extern int D_0c2841ec;              /* 2: song, 1: last word said, 0: fading */
extern int D_0c1ec05c, D_0c1ec060;
extern char *D_0c0ed7f8[135];       /* lines */
extern int D_0c0eda18;
extern struct { int i0, push; } D_0c1ebf6c[];
extern int D_0c2a2b10, D_0c17720c, D_0c1ebf58;
void nlSetBackColor(int r, int g, int b);
void pfSetFont(int no);
void pfSize(float x, float y);
void pfLocate(float x, float y);
void pfColor(int a, int b, int c, int d);
void pfPuts(char *s);
void pfPutSEGALogo(void);
void gdc_PlayStreamSong(int no);
void gdc_VolStreamSong(int vol);
void gdc_FadeStopStreamSong(int vol, int time);
void gdc_FadeManStreamSong(void);
void Voice_ShutUp(int no);
void Voice_Request(int *voice, int a, int vol, int b);
int GetMenuMode(int no);

void InitEndRoll(void)
{
    nlSetBackColor(0, 0, 0);
    pfSetFont(0);
    pfSize(1.0f, 1.0f);
    gdc_PlayStreamSong(3);
    gdc_VolStreamSong(110);
    D_0c2841e8 = 0;
    D_0c2841ec = 2;
}

void ExecEndRoll(void)
{
    int i, y;

    D_0c2841e8 = D_0c1ec05c;
    for (i = 0; i < sizeof(D_0c0ed7f8) / sizeof(D_0c0ed7f8[0]); i++) {
        y = i * 24 - D_0c2841e8 + 650;
        if (y <= -24 || y >= 480) continue;
        pfLocate(330.0f, (float)y);
        if (*D_0c0ed7f8[i] == ' ') {
            pfColor(-1, -1, -1, -1);
        } else {
            pfColor(0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00);
        }
        if (i == 53) {
            pfSize(0.79f, 1.0f);
        } else if (i == 133) {
            pfSize(0.94f, 1.0f);
        } else {
            pfSize(1.0f, 1.0f);
        }
        pfPuts(D_0c0ed7f8[i]);
    }
    y = 3882 - D_0c2841e8;
    if (y > -64 || y < 480) {
        pfLocate(330.0f, (float)y);
        pfColor(-1, -1, -1, -1);
        pfPutSEGALogo();
    }
    if (D_0c2841e8 >= 3470 && D_0c2841ec == 2) {
        Voice_ShutUp(0);
        Voice_Request(&D_0c0eda18, 0, 127, 0);
        D_0c2841ec = 1;
    }
    if (D_0c2841e8 >= 3600 && D_0c2841ec != 0) {
        gdc_FadeStopStreamSong(0, 260);
        D_0c2841ec = 0;
    }
    if (D_0c1ebf6c[0].push & 8) {
        D_0c2841e8 = 10000;
    }
    if (D_0c2841e8 >= 4020) {
        D_0c2a2b10 = 0;
        if (GetMenuMode(1) == 0 && D_0c1ec060 <= 20 && D_0c17720c == 0) {
            D_0c1ebf58 = 14;
        } else {
            D_0c1ebf58 = 2;
        }
    }
    gdc_FadeManStreamSong();
}
