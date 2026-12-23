/* @unit 0C060CE8-0C060F7C @data 0C0D3004-0C0D30F8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C060CE8-0C060F7C: the driver and the passenger lose patience, and people call the taxi
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/gen_jo.c, game_p.c and gen_bi.c (European release). */

typedef struct { int a, b, c, d, e, f; } VOICE;
typedef struct {
    char pad[0x148];
    unsigned int kind : 3;          /* 148 */
    unsigned int b3 : 29;
} KYAKU;

extern VOICE D_0c0d30f8[4];
extern VOICE D_0c13da28[], D_0c13da40[];
extern int D_0c13da58[];
extern int D_0c13d898;              /* frame counter, used as dice */
extern int TaxiDriver;
typedef struct { unsigned char b0 : 6, b6 : 1, b7 : 1; } BITS;
extern BITS D_0c2aa677;
void Voice_ShutUp(int ch);
int Voice_Request(VOICE *v, int ch, int vol, int pan);
int Sound_Request(int no, int a);

#define COUNT(t) (sizeof(t) / sizeof(t[0]))

void Chat_Iraira(KYAKU *p, int who, int level)
{
    int axel[8] = { 4, 30, 5, 32, 33, 14, 34, 15 };
    int bd[6] = { 57, 48, 73, 49, 74, 50 };
    int gena[6] = { 145, 153, 131, 155, 156, 132 };
    int gus[7] = { 86, 115, 116, 117, 91, 101, 118 };
    int last[4] = { 21, 61, 144, 105 };
    int guest[25] = {
        304, 341, 294, 295, 348, 395, 384, 385, 386, 389, 461, 499, 452, 453, 455,
        545, 578, 536, 537, 540, 219, 258, 211, 212, 214,
    };
    int bye[5] = { 297, 430, 505, 539, 264 };

    if (level == 2) {
        D_0c13da28->a = bye[p->kind];
        D_0c13da40->a = last[TaxiDriver - 1];
        Voice_ShutUp(1);
        Voice_Request(D_0c13da40, 1, 115, 0);
        Voice_ShutUp(2);
        Voice_Request(D_0c13da28, 2, 115, 0);
    } else if (who == 0) {
        switch (TaxiDriver) {
        case 1:
            D_0c13da28->a = axel[D_0c13d898 % COUNT(axel)];
            break;
        case 2:
            D_0c13da28->a = bd[D_0c13d898 % COUNT(bd)];
            break;
        case 3:
            D_0c13da28->a = gena[D_0c13d898 % COUNT(gena)];
            break;
        case 4:
            D_0c13da28->a = gus[D_0c13d898 % COUNT(gus)];
            break;
        default:
            D_0c13da28->a = 0;
            break;
        }
        Voice_ShutUp(1);
        Voice_Request(D_0c13da28, 1, 115, 0);
    } else if (who == 1) {
        switch (level) {
        case 0:
            D_0c13da28->a = guest[p->kind * 5];
            break;
        case 1:
            D_0c13da28->a = guest[p->kind * 5 + D_0c13d898 % 4 + 1];
            break;
        }
        Voice_ShutUp(2);
        Voice_Request(D_0c13da28, 2, 115, 0);
    }
}

void Chat_PickSomeoneUp(void)
{
    if (!D_0c2aa677.b6) {
        Voice_ShutUp(1);
        Voice_Request(&D_0c0d30f8[TaxiDriver - 1], 1, 110, 0);
    }
}

void Chat_HeyTaxi(KYAKU *p)
{
    if (!D_0c2aa677.b6) Sound_Request(D_0c13da58[p->kind], 1);
}
