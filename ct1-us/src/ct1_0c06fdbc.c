/* @unit 0C06FDBC-0C06FED8 @data 0C0D4E34-0C0D4EC4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C06FDBC-0C06FED8: passenger: walking speed, and which motions and look a kind of passenger has
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int kind; char c4[280]; float speed, rate; } PSG;

void Psg_SetMoveSpeed(PSG *psg, float speed)
{
    psg->speed = speed;
    psg->rate = speed / 0.5f;
}

int Psg_IsMotionSetA(PSG *psg)
{
    switch (psg->kind) {
    case 1:
    case 2:
    case 3:
    case 24:
    case 26:
    case 31:
    case 32:
    case 33:
    case 35:
    case 36:
    case 38:
    case 41:
    case 42:
    case 44:
    case 46:
    case 48:
    case 49:
    case 51:
    case 52:
    case 55:
    case 57:
        return 1;
    }
    return 0;
}

int Psg_CheckCharaBit4(PSG *psg)
{
    switch (psg->kind) {
    case 1:
    case 3:
    case 4:
    case 23:
    case 24:
    case 30:
    case 32:
    case 33:
    case 35:
    case 37:
    case 39:
    case 40:
    case 42:
    case 43:
    case 44:
    case 45:
    case 48:
    case 49:
    case 50:
    case 52:
    case 53:
    case 56:
    case 57:
        return 1;
    }
    return 0;
}

int Psg_GetCharaKind(int no)
{
    int kind[36] = {
        3, 1, 2, 0, 2, 2, 2, 4, 0, 1, 1, 2,
        1, 1, 3, 0, 2, 3, 1, 1, 3, 1, 3, 0,
        3, 1, 1, 3, 0, 1, 3, 2, 0, 3, 1, 1,
    };

    return kind[no - 23];
}
