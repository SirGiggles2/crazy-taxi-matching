/* @unit 0C05FFD4-0C06010C @data 0C0D21E0-0C0D2540 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05FFD4-0C06010C: rolls the dice for the chat, and what is said when a passenger gets in
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int no, wait, end; } VOICE;
typedef struct {
    int i0[82];
    unsigned int kind : 3;          /* 148 */
    unsigned int b3 : 29;
} KYAKU;
typedef struct {
    int no;                         /* 1 to 4 */
    int i4[118];
    unsigned int b0 : 3;            /* 1dc */
    unsigned int mood : 2;
    unsigned int b5 : 27;
} DRIVER;

extern DRIVER TaxiDriver;
extern int D_0c13d898, D_0c13d89c;  /* counters, used as dice */
extern VOICE D_0c13d8a4[2], D_0c13d8bc[2];
int extRand(void);
void Voice_ShutUp(int ch);
void Voice_Request(VOICE *v, int ch, int vol, int pan);

void Chat_Execute(void)
{
    D_0c13d898 = extRand();
    D_0c13d89c = extRand();
}

#define END 0x7fffffff

void Chat_Geton(KYAKU *k)
{
    VOICE hello[32] = {             /* 4 drivers, 4 moods, 2 each */
        { 10, 2, END }, { 23, 2, END }, { 24, 2, END }, { 0, 2, END },
        { 11, 2, END }, { 25, 2, END }, { 26, 2, END }, { 12, 2, END },
        { 63, 2, END }, { 42, 2, END }, { 64, 2, END }, { 56, 2, END },
        { 65, 2, END }, { 43, 2, END }, { 66, 2, END }, { 44, 2, END },
        { 147, 2, END }, { 126, 2, END }, { 140, 2, END }, { 148, 2, END },
        { 149, 2, END }, { 141, 2, END }, { 127, 2, END }, { 150, 2, END },
        { 107, 2, END }, { 84, 2, END }, { 98, 2, END }, { 108, 2, END },
        { 109, 2, END }, { 99, 2, END }, { 85, 2, END }, { 110, 2, END }
    };
    VOICE reply[40] = {             /* 5 kinds of people, 4 moods, 2 each */
        { 275, 50, END }, { 276, 50, END }, { 277, 70, END }, { 303, 70, END },
        { 278, 100, END }, { 279, 100, END }, { 302, 100, END }, { 302, 100, END },
        { 392, 50, END }, { 393, 50, END }, { 394, 70, END }, { 394, 70, END },
        { 356, 100, END }, { 357, 100, END }, { 391, 100, END }, { 391, 100, END },
        { 438, 50, END }, { 458, 50, END }, { 459, 70, END }, { 460, 70, END },
        { 439, 100, END }, { 440, 100, END }, { 457, 100, END }, { 457, 100, END },
        { 517, 50, END }, { 541, 50, END }, { 542, 70, END }, { 543, 70, END },
        { 518, 100, END }, { 544, 100, END }, { 588, 100, END }, { 588, 100, END },
        { 197, 50, END }, { 216, 50, END }, { 217, 70, END }, { 218, 70, END },
        { 198, 100, END }, { 199, 100, END }, { 215, 100, END }, { 215, 100, END }
    };

    D_0c13d8a4[0] = hello[(TaxiDriver.no - 1) * 8 + TaxiDriver.mood * 2 + (D_0c13d898 & 1)];
    D_0c13d8bc[0] = reply[k->kind * 8 + TaxiDriver.mood * 2 + ((D_0c13d89c & 2) >> 1)];
    Voice_ShutUp(1);
    Voice_Request(&D_0c13d8a4[0], 1, 127, 0);
    Voice_ShutUp(2);
    Voice_Request(&D_0c13d8bc[0], 2, 127, 0);
}
