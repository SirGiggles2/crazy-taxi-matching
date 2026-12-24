/* @unit 0C06010C-0C060490 @data 0C0D2540-0C0D2A2C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C06010C-0C060490: what the driver and the passenger say when the passenger gets out
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/gen_yr.c (European release). */

typedef struct { int no, wait, end; } VOICE;
typedef struct {
    int i0[68];
    int motion;                     /* 110: address in the file of motions */
    int i114[13];
    unsigned int kind : 3;          /* 148 */
    unsigned int b3 : 6;
    unsigned int mood : 2;
    unsigned int b11 : 21;
} KYAKU;
extern int TaxiDriver;              /* 1 to 4 */
extern int D_0c13d898, D_0c13d89c;  /* counters, used as dice */
extern VOICE D_0c13d8d4[4];
void Voice_ShutUp(int ch);
void Voice_Request(VOICE *v, int ch, int vol, int pan);

#define END 0x7fffffff

void Chat_Getoff(KYAKU *k)
{
    VOICE first[8] = {
        { 17, 110, END }, { 39, 110, END },
        { 79, 110, END }, { 78, 110, END },
        { 161, 110, END }, { 136, 110, END },
        { 93, 110, END }, { 122, 110, END }
    };
    VOICE firstBye[10] = {
        { 343, 2, END }, { 344, 2, END },
        { 425, 2, END }, { 426, 2, END },
        { 501, 2, END }, { 454, 2, END },
        { 580, 2, END }, { 581, 2, END },
        { 260, 2, END }, { 213, 2, END }
    };
    VOICE greet[12] = {
        { 38, 2, END }, { 35, 120, END }, { 6, 120, END },
        { 53, 2, END }, { 75, 120, END }, { 51, 120, END },
        { 160, 2, END }, { 157, 120, END }, { 133, 120, END },
        { 92, 2, END }, { 102, 120, END }, { 119, 120, END }
    };
    VOICE greetBye[5] = {
        { 345, 110, END },
        { 427, 110, END },
        { 502, 110, END },
        { 582, 110, END },
        { 261, 110, END }
    };
    VOICE mid[20] = {
        { 8, 2, END }, { 18, 2, END }, { 19, 2, END }, { 36, 120, END }, { 7, 120, END },
        { 60, 2, END }, { 80, 2, END }, { 54, 2, END }, { 76, 120, END }, { 52, 120, END },
        { 137, 2, END }, { 162, 2, END }, { 138, 2, END }, { 158, 120, END }, { 134, 120, END },
        { 123, 2, END }, { 94, 2, END }, { 124, 2, END }, { 103, 120, END }, { 120, 120, END }
    };
    VOICE midBye[15] = {
        { 346, 90, END }, { 347, 90, END }, { 296, 90, END },
        { 428, 90, END }, { 429, 90, END }, { 387, 90, END },
        { 503, 90, END }, { 504, 90, END }, { 504, 90, END },
        { 583, 90, END }, { 584, 90, END }, { 538, 90, END },
        { 262, 90, END }, { 263, 90, END }, { 263, 90, END }
    };
    VOICE late[20] = {
        { 40, 2, END }, { 20, 2, END }, { 41, 2, END }, { 16, 100, END }, { 37, 100, END },
        { 81, 2, END }, { 55, 2, END }, { 82, 2, END }, { 77, 100, END }, { 59, 100, END },
        { 163, 2, END }, { 143, 2, END }, { 164, 2, END }, { 159, 100, END }, { 135, 100, END },
        { 95, 2, END }, { 125, 2, END }, { 96, 2, END }, { 121, 100, END }, { 104, 100, END }
    };
    VOICE lateBye[15] = {
        { 297, 90, END }, { 348, 90, END }, { 349, 90, END },
        { 388, 90, END }, { 389, 90, END }, { 430, 90, END },
        { 505, 90, END }, { 455, 90, END }, { 506, 90, END },
        { 539, 90, END }, { 540, 90, END }, { 585, 90, END },
        { 264, 90, END }, { 214, 90, END }, { 265, 90, END }
    };

    switch (k->motion) {
    case 0x0C956FCC:
    case 0x0C95A230:
    case 0x0C95D7C4:
    case 0x0C960308:
    case 0x0C962F0C:
    case 0x0C9659C0:
    case 0x0C9684A4:
    case 0x0C96B138:
        D_0c13d8d4[0] = first[(TaxiDriver - 1) * 2 + (D_0c13d898 & 1)];
        D_0c13d8d4[1].no = 0;
        D_0c13d8d4[1].wait = D_0c13d8d4[1].end = 0;
        D_0c13d8d4[3] = firstBye[k->kind * 2 + ((D_0c13d89c & 2) >> 1)];
        break;
    default:
        switch (k->mood) {
        case 0:
            D_0c13d8d4[0] = greet[(TaxiDriver - 1) * 3];
            D_0c13d8d4[1] = greet[(TaxiDriver - 1) * 3 + 1 + (D_0c13d89c & 1)];
            D_0c13d8d4[3] = greetBye[k->kind];
            break;
        case 1:
            D_0c13d8d4[0] = mid[(TaxiDriver - 1) * 5 + D_0c13d898 % 3];
            D_0c13d8d4[1] = mid[(TaxiDriver - 1) * 5 + 3 + D_0c13d89c % 2];
            D_0c13d8d4[3] = midBye[k->kind * 3];
            break;
        case 2:
            D_0c13d8d4[0] = late[(TaxiDriver - 1) * 5 + D_0c13d898 % 3];
            D_0c13d8d4[1] = late[(TaxiDriver - 1) * 5 + 3 + D_0c13d89c % 2];
            D_0c13d8d4[3] = lateBye[k->kind * 3];
            break;
        }
        break;
    }
    Voice_ShutUp(1);
    Voice_Request(&D_0c13d8d4[0], 1, 127, 0);
    Voice_ShutUp(2);
    Voice_Request(&D_0c13d8d4[3], 2, 127, 0);
}
