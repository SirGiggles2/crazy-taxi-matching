/* @unit 0C060490-0C060CE8 @data 0C0D2A2C-0C0D3004 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=Chat_TellDestination */
/* Crazy Taxi 1 US 0C060490-0C060CE8: the passenger names the place, points the way, and shouts at a crash
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/gen_yo.c, gen_du.c, gen_yq.c and gen_gu.c (European release).
 * Chat_TellDestination keeps its original instructions: its C differs in six (one more register for the pointer at the end). */

typedef struct { int no, wait, end; } VOICE;
typedef struct {
    int i0[68];
    int motion;                     /* 110: address in the file of motions */
    int i114[11];
    int place;                      /* 140: where the passenger wants to go */
    int i144;
    unsigned int kind : 3;          /* 148 */
    unsigned int b3 : 29;
} KYAKU;
extern int TaxiDriver;              /* 1 to 4 */
extern int D_0c13d898, D_0c13d89c;  /* counters, used as dice */
extern int D_0c13d8a0;
extern int D_0c1ebf30, MiniGame_No;
extern int D_0c0d1ee8[];            /* voices for each place, 5 kinds of passenger */
extern int D_0c0d217c[25];
extern VOICE D_0c13d910[4], D_0c13d940[4], D_0c13d970[3], D_0c13d994[1];
extern int *D_0c13da14[5];
void Voice_ShutUp(int ch);
void Voice_Request(VOICE *v, int ch, int vol, int pan);

#define END 0x7fffffff

void Chat_TellDestination(KYAKU *k)
{
    VOICE *v = D_0c13d910;
    VOICE *w;
    VOICE driver[12] = {
        { 27, 75, END }, { 2, 75, END }, { 28, 75, END },
        { 68, 75, END }, { 46, 75, END }, { 69, 75, END },
        { 128, 75, END }, { 151, 75, END }, { 129, 75, END },
        { 112, 75, END }, { 87, 75, END }, { 113, 75, END }
    };

    if (D_0c1ebf30 == 0) {
        v->no = D_0c0d1ee8[k->place * 5 + k->kind];
    } else if (D_0c1ebf30 == 2) {
        v->no = D_0c0d217c[D_0c13d8a0 * 5 + k->kind];
        D_0c13d8a0 = (D_0c13d8a0 + 1) % 5;
    } else if (D_0c1ebf30 == 1) {
        switch (k->place) {
        case 1:
            v->no = D_0c0d1ee8[8 * 5 + k->kind];
            break;
        case 2:
            v->no = D_0c0d1ee8[11 * 5 + k->kind];
            break;
        case 3:
            v->no = D_0c0d1ee8[12 * 5 + k->kind];
            break;
        case 4:
            v->no = D_0c0d1ee8[13 * 5 + k->kind];
            break;
        case 5:
            v->no = D_0c0d1ee8[14 * 5 + k->kind];
            break;
        case 13:
            v->no = D_0c0d1ee8[19 * 5 + k->kind];
            break;
        case 15:
            v->no = D_0c0d1ee8[22 * 5 + k->kind];
            break;
        case 16:
            v->no = D_0c0d1ee8[7 * 5 + k->kind];
            break;
        case 17:
            v->no = D_0c0d1ee8[9 * 5 + k->kind];
            break;
        case 18:
            v->no = D_0c0d1ee8[30 * 5 + k->kind];
            break;
        case 22:
            v->no = D_0c0d1ee8[26 * 5 + k->kind];
            break;
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
            v->no = D_0c0d1ee8[17 * 5 + k->kind];
            break;
        default:
            v->no = D_0c0d217c[D_0c13d8a0 * 5 + k->kind];
            break;
        }
    }
    w = D_0c13d910;
    w->wait = 2;
    w->end = END;
    w[2] = driver[(TaxiDriver - 1) * 3 + D_0c13d898 % 3];
    Voice_ShutUp(1);
    Voice_Request(&w[2], 1, 127, 0);
    Voice_ShutUp(2);
    Voice_Request(v, 2, 127, 0);
}

void Chat_Direction(KYAKU *k)
{
    VOICE driver[36] = {
        { 3, 55, END }, { 1, 55, END }, { 3, 55, END },
        { 29, 55, END }, { 31, 55, END }, { 13, 55, END },
        { 4, 55, END }, { 30, 55, END }, { 33, 55, END },
        { 67, 55, END }, { 45, 55, END }, { 47, 55, END },
        { 70, 55, END }, { 58, 55, END }, { 48, 55, END },
        { 57, 55, END }, { 71, 55, END }, { 72, 55, END },
        { 128, 55, END }, { 129, 55, END }, { 152, 55, END },
        { 130, 55, END }, { 130, 55, END }, { 154, 55, END },
        { 153, 55, END }, { 142, 55, END }, { 155, 55, END },
        { 111, 55, END }, { 88, 55, END }, { 89, 55, END },
        { 86, 55, END }, { 114, 55, END }, { 90, 55, END },
        { 100, 55, END }, { 115, 55, END }, { 116, 55, END }
    };
    VOICE guest[45] = {
        { 330, 2, END }, { 289, 2, END }, { 341, 2, END },
        { 342, 2, END }, { 290, 2, END }, { 291, 2, END },
        { 281, 2, END }, { 292, 2, END }, { 293, 2, END },
        { 367, 2, END }, { 423, 2, END }, { 384, 2, END },
        { 424, 2, END }, { 380, 2, END }, { 381, 2, END },
        { 368, 2, END }, { 382, 2, END }, { 383, 2, END },
        { 441, 2, END }, { 447, 2, END }, { 499, 2, END },
        { 500, 2, END }, { 448, 2, END }, { 449, 2, END },
        { 488, 2, END }, { 450, 2, END }, { 451, 2, END },
        { 596, 2, END }, { 531, 2, END }, { 578, 2, END },
        { 579, 2, END }, { 532, 2, END }, { 533, 2, END },
        { 522, 2, END }, { 534, 2, END }, { 535, 2, END },
        { 200, 2, END }, { 206, 2, END }, { 258, 2, END },
        { 259, 2, END }, { 207, 2, END }, { 208, 2, END },
        { 246, 2, END }, { 209, 2, END }, { 210, 2, END }
    };
    VOICE *v = &D_0c13d940[2];
    int dice = D_0c13d898;

    switch (k->motion) {
    case 0x0C903E20:
    case 0x0C9057E8:
    case 0x0C907360:
    case 0x0C912130:
    case 0x0C913CC8:
    case 0x0C916E40:
        if (D_0c1ebf30 == 2 && (MiniGame_No == 4 || MiniGame_No == 12 || MiniGame_No == 15)) {
            *v = guest[k->kind * 9 + 3];
        } else {
            *v = guest[k->kind * 9 + dice % 4];
        }
        break;
    case 0x0C900390:
    case 0x0C908CF8:
    case 0x0C90E230:
    case 0x0C918988:
        *v = guest[k->kind * 9 + 5];
        break;
    case 0x0C902298:
    case 0x0C90A900:
    case 0x0C9100A8:
    case 0x0C91A5C0:
        *v = guest[k->kind * 9 + 4];
        break;
    case 0x0C8FE818:
    case 0x0C90C478:
        *v = guest[k->kind * 9 + dice % 3 + 6];
        break;
    }
    v = D_0c13d940;
    switch (k->motion) {
    case 0x0C900390:
    case 0x0C902298:
    case 0x0C903E20:
    case 0x0C9057E8:
    case 0x0C907360:
    case 0x0C908CF8:
    case 0x0C90A900:
        *v = driver[(TaxiDriver - 1) * 9 + (D_0c13d89c >> 2) % 3];
        break;
    case 0x0C90E230:
    case 0x0C9100A8:
    case 0x0C912130:
    case 0x0C913CC8:
    case 0x0C916E40:
    case 0x0C918988:
    case 0x0C91A5C0:
        *v = driver[(TaxiDriver - 1) * 9 + 3 + (D_0c13d89c >> 2) % 3];
        break;
    case 0x0C8FE818:
    case 0x0C90C478:
        *v = driver[(TaxiDriver - 1) * 9 + 6 + (D_0c13d89c >> 2) % 3];
        break;
    }
    Voice_ShutUp(1);
    Voice_Request(&D_0c13d940[0], 1, 115, 0);
    Voice_ShutUp(2);
    Voice_Request(&D_0c13d940[2], 2, 115, 0);
}

void Chat_Crush(KYAKU *k, int level)
{
    int light[25] = {
        282, 331, 284, 332, 333, 369, 414, 372, 375, 377, 442, 489, 444, 456, 456,
        523, 524, 526, 569, 570, 201, 247, 203, 249, 249
    };
    int hit[5] = { 331, 415, 489, 524, 247 };
    int hitNext[15] = { 283, 285, 286, 370, 373, 374, 443, 490, 445, 525, 527, 528, 202, 248, 204 };
    int hard[10] = { 332, 333, 376, 377, 456, 456, 569, 570, 249, 249 };
    int hardNext[10] = { 287, 288, 378, 379, 491, 446, 529, 530, 250, 205 };
    VOICE *v = D_0c13d970;
    int dice = D_0c13d898;

    switch (level) {
    case 0:
        v->no = light[k->kind * 5 + dice % 5];
        D_0c13d970[1].no = 0;
        break;
    case 1:
        v->no = hit[k->kind];
        D_0c13d970[1].no = hitNext[k->kind * 3 + D_0c13d898 % 3];
        Voice_ShutUp(2);
        break;
    case 2:
        v->no = hard[k->kind * 2 + (((dice & 2) >> 1) & 1)];
        D_0c13d970[1].no = hardNext[k->kind * 2 + (D_0c13d898 & 1)];
        Voice_ShutUp(2);
        break;
    }
    Voice_Request(&D_0c13d970[0], 2, 115, 0);
}

void Chat_Choin(KYAKU *k, int level)
{
    unsigned int num[5] = { 6, 4, 5, 6, 5 };
    int glad[25] = {
        334, 335, 336, 337, 338, 416, 417, 418, 419, 420, 492, 493, 494, 495, 496,
        571, 572, 573, 574, 575, 251, 252, 253, 254, 255
    };
    VOICE *v = D_0c13d994;
    int dice = D_0c13d898;
    int no;

    if (level == 3) {
        v->no = glad[k->kind * 5 + dice % 5];
    } else {
        level = D_0c13da14[k->kind][dice % num[k->kind]];
        if (v->no == level) ;
        else v->no = level;
    }
    Voice_ShutUp(2);
    Voice_Request(D_0c13d994, 2, 115, 0);
}
