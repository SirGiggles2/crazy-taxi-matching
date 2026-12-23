/* @unit 0C02B84C-0C02BAD8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02B84C-0C02BAD8: the title screen, loading the course for the next demo meanwhile
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int a, b; } VOICE;
extern int CourseMode, D_0c1ebf58, D_0c1ebf5c, D_0c1ebf60;      /* step, which title, frames in it */
extern int D_0c0e4100;
extern VOICE D_0c0e40e8;
void Voice_Request(VOICE *v, int a, int b, int c);
void getReplayChangePos(int course, int no, VEC *pos);
void gdc_CoursePointLoadReq(VEC pos, float range);
void End_Adv_Title_LOGO(void);
void Chk_DispCredit(int a);

void AdvStateTitle(void)
{
    VEC v;
    int end;

    D_0c1ebf60++;
    if (D_0c0e4100 > 0) {
        D_0c0e4100--;
        if (D_0c1ebf60 > 5) D_0c1ebf60 = 5;
    }
    if (D_0c1ebf5c == 0) {
        if (D_0c1ebf60 == 40) Voice_Request(&D_0c0e40e8, 0, 127, 0);
        end = 309;
        if (CourseMode == 0) {
            getReplayChangePos(1, 0, &v);
            gdc_CoursePointLoadReq(v, 1500.0f);
            getReplayChangePos(1, 1, &v);
            gdc_CoursePointLoadReq(v, 1500.0f);
            getReplayChangePos(1, 2, &v);
            gdc_CoursePointLoadReq(v, 1500.0f);
            getReplayChangePos(1, 3, &v);
            gdc_CoursePointLoadReq(v, 1500.0f);
            getReplayChangePos(1, 4, &v);
            gdc_CoursePointLoadReq(v, 1500.0f);
            getReplayChangePos(1, 5, &v);
            gdc_CoursePointLoadReq(v, 1500.0f);
        } else {
            getReplayChangePos(2, 0, &v);
            gdc_CoursePointLoadReq(v, 1000.0f);
            getReplayChangePos(2, 1, &v);
            gdc_CoursePointLoadReq(v, 800.0f);
            getReplayChangePos(2, 2, &v);
            gdc_CoursePointLoadReq(v, 600.0f);
            getReplayChangePos(2, 3, &v);
            gdc_CoursePointLoadReq(v, 400.0f);
            getReplayChangePos(2, 4, &v);
            gdc_CoursePointLoadReq(v, 400.0f);
            getReplayChangePos(2, 5, &v);
            gdc_CoursePointLoadReq(v, 400.0f);
        }
    } else if (D_0c1ebf5c == 1) {
        if (D_0c1ebf60 == 30) Voice_Request(&D_0c0e40e8, 0, 127, 0);
        end = 279;
        getReplayChangePos(2, 0, &v);
        gdc_CoursePointLoadReq(v, 800.0f);
    }
    if (D_0c1ebf60 >= end) {
        if (D_0c1ebf5c == 0) D_0c1ebf58 = 2;
        else if (D_0c1ebf5c == 1) D_0c1ebf58 = 4;
        End_Adv_Title_LOGO();
    } else {
        Chk_DispCredit(0);
    }
}
