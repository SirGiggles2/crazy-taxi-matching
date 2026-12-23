/* @unit 0C060F7C-0C061088 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C060F7C-0C061088: two things a passenger shouts.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/gen_i.c and gen_afw.c (European release). */

typedef struct { int a, b, c; } VOICE;
typedef struct {
    char pad[0x148];
    unsigned int kind : 3;          /* 148 */
    unsigned int b3 : 8;
    unsigned int right : 1;         /* 14A, bit 4: sits on the right */
    unsigned int b12 : 20;
} KYAKU;
typedef struct { unsigned char b0 : 6, b6 : 1, b7 : 1; } BITS;

extern VOICE D_0c0d31d0[20];
extern VOICE D_0c0d32c0[10];
extern char D_0c13d898;
extern BITS D_0c2aa677;
void Voice_ShutUp(int ch);
int Voice_Request(VOICE *v, int ch, int vol, int pan);

void Chat_DamnIt(KYAKU *p)
{
    VOICE *v = D_0c0d31d0 + p->kind * 4 + (D_0c13d898 & 1);

    Voice_ShutUp(3);
    Voice_Request(v, 3, 100, p->right ? -15 : 15);
}

void Chat_DontPass(KYAKU *p)
{
    if (!D_0c2aa677.b6) {
        Voice_ShutUp(3);
        if (p->kind < 2) {
            Voice_Request(&D_0c0d32c0[p->kind << 1], 3, 100, p->right ? -15 : 15);
        } else {
            Voice_Request(&D_0c0d32c0[p->kind << 1], 3, 80, p->right ? -15 : 15);
        }
    }
}
