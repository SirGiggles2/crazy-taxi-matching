/* @unit 0C020A10-0C0210D4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C020A10-0C0210D4: the sound of the taxi's engine and tires, the engine's torque, and the gearbox
 * First drafts from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int ground; char c04[0x80]; } WHEEL;
typedef struct {
    char c00[0x54]; int mode;                       /* 054 */
    char c58[0x118 - 0x58]; float gas;              /* 118 */
    float f11c; int gear, clutch;                   /* 120, 124 */
    char c128[0x154 - 0x128]; float power, rpm;     /* 154, 158 */
    float brake; char c160[0x16c - 0x160]; float turn;  /* 15c, 16c */
    char c170[0x180 - 0x170]; float slip;           /* 180 */
    char c184[0x18c - 0x184]; float slide;          /* 18c */
    char c190[0x1a0 - 0x190];
    WHEEL wheel[4];  /* 1a0 */
    int kind;                                       /* 3b0 */
} CAR;
extern struct { int mode; } D_0c177208;             /* kind of transmission sound: below 4 the usual taxi */
extern int D_0c17722c, D_0c1ec050, D_0c29eeb8;
extern float D_0c177224;
extern char D_0c177228;
extern float D_0c08a034[];
typedef struct { char c00[27]; char drive, back; } PAD;
extern PAD D_0c1ebf6c[];
float nlFastSin(int a);
void nlsndIcsControl(int port, int no, int value);
float carEngineTorque(float rpm);

void exec_CarSound(CAR *car)
{
    int i, vol, tire, on;
    WHEEL *w;
    float f, a, b;

    if (D_0c177208.mode < 4) {
        f = _builtin_fabsf(car->rpm);
        if (f < 4500.0f) vol = f * 0.004f;
        else vol = (int)((f - 4500.0f) * 0.0225f) + 18;
        if (vol <= 0) vol = 2;
        if (vol > 98) vol = 98;
        vol += (int)nlFastSin((unsigned short)(D_0c1ec050 << 12));
        if (D_0c29eeb8 == 1) nlsndIcsControl(0, 166, 0);
        else if (D_0c17722c & 1) nlsndIcsControl(0, 166, vol);
    } else {
        if (car->mode == 0 || car->mode == 3) {
            nlsndIcsControl(0, 166, 0);
            nlsndIcsControl(3, 166, 0);
        } else {
            vol = _builtin_fabsf(car->rpm * 0.015f) - nlFastSin((unsigned short)(D_0c1ec050 << 13)) * 0.8f + 1.8f;
            if (vol <= 0) vol = 1;
            if (vol > 127) vol = 127;
            if (D_0c29eeb8 == 1) {
                nlsndIcsControl(0, 166, 0);
                nlsndIcsControl(3, 166, 0);
            } else if (D_0c17722c & 1) nlsndIcsControl(0, 166, vol);
            else nlsndIcsControl(3, 166, vol);
        }
    }
    tire = 0;
    w = car->wheel;
    for (i = 0; i < 4; w++, i++) {
        on = w->ground;
        if (on == 3 || on == 9 || on == 8) {
            tire = 1;
            break;
        }
    }
    if (tire == 1) {
        if (car->slip > 0.3f || car->slide > 0.2f) {
            switch (D_0c177228) {
            case 0:
                D_0c177224 = 0.0f;
                D_0c177228++;
            case 1:
                if (D_0c177224 < 35.0f) D_0c177224 += 0.25f;
                else D_0c177228++;
                break;
            case 2:
                D_0c177224 -= 1.0f;
                if (D_0c177224 <= 5.0f) {
                    D_0c177228++;
                    D_0c177224 = 5.0f;
                }
                break;
            case 3:
                break;
            }
        } else {
            D_0c177224 -= 1.0f;
            if (D_0c177224 <= 0.0f) {
                D_0c177224 = 0.0f;
                D_0c177228 = 0;
            }
        }
        vol = 0;
    } else {
        D_0c177224 = 0.0f;
        D_0c177228 = 0;
        if (car->slip > 0.5f || car->slide > 0.35f) {
            a = (car->slip - 0.5f) / 0.5f;
            b = (car->slide - 0.35f) / 0.65f;
            f = 90.0f;
            vol = f * (a > b ? a : b);
            if (vol > 127) vol = 127;
        } else vol = 0;
    }
    if (D_0c29eeb8 == 1) {
        nlsndIcsControl(1, 166, 0);
        nlsndIcsControl(2, 166, 0);
    } else if (D_0c17722c & 1) nlsndIcsControl(1, 166, vol);
    else nlsndIcsControl(2, 166, D_0c177224);
    D_0c17722c++;
}

float carEngineTorque(float rpm)
{
    float t;

    if (D_0c177208.mode < 4) {
        if (rpm <= 2000.0f) t = rpm * 0.006f;
        else if (rpm <= 6000.0f) t = (rpm - 2000.0f) * 0.00075f + 12.0f;
        else t = 15.0f - (rpm - 6000.0f) * 0.006f;
    } else {
        if (rpm <= 2000.0f) t = rpm * 0.0055f;
        else if (rpm <= 5500.0f) t = (rpm - 2000.0f) * (3.0f / 3500.0f) + 11.0f;
        else t = 14.0f - (rpm - 5500.0f) * 0.0056f;
    }
    return t;
}

void carGearbox(CAR *car)
{
    float ratio, now, up, down, turn, r;

    ratio = D_0c08a034[car->gear];
    if (2900.0f > car->rpm) car->power = car->gas * (carEngineTorque(2900.0f) + 3.0f);
    else car->power = car->gas * (carEngineTorque(car->rpm) + 3.0f);
    if (car->power < 0.0f) car->power = 0.0f;
    car->power -= car->rpm * 0.001375f;
    if (car->gear != 0) {
        if (D_0c1ebf6c->back) car->gear = 0;
    }
    if (car->gear == 0) {
        if (D_0c1ebf6c->drive) car->gear = 1;
    } else if (car->clutch == 0) {
        car->gear = 1;
    } else if (car->turn < 0.0f) {
        car->gear = 1;
    } else {
        turn = _builtin_fabsf(car->turn);
        r = ratio * turn;
        now = carEngineTorque(r);
        now = now - 0.001375f * r;
        if (car->gear > 1) {
            down = carEngineTorque(turn * D_0c08a034[car->gear - 1]);
            down -= turn * D_0c08a034[car->gear - 1] * 0.001375f;
            if (down * 1.6f > now) car->gear--;
        }
        if (D_0c177208.mode < 4) {
            if (car->kind == 2) {
                if (car->gear < 4) {
                    up = carEngineTorque(turn * (D_0c08a034 + car->gear)[1]);
                    up -= turn * (D_0c08a034 + car->gear)[1] * 0.001375f;
                    if (up * 0.4f > now) car->gear++;
                } else car->gear = 4;
            } else if (car->gear < 5) {
                up = carEngineTorque(turn * (D_0c08a034 + car->gear)[1]);
                up -= turn * (D_0c08a034 + car->gear)[1] * 0.001375f;
                if (up * 0.4f > now) car->gear++;
            }
        } else {
            if (car->kind == 2) {
                if (car->gear < 3) {
                    up = carEngineTorque(turn * (D_0c08a034 + car->gear)[1]);
                    up -= turn * (D_0c08a034 + car->gear)[1] * 0.001375f;
                    if (up * 0.4f > now) car->gear++;
                } else car->gear = 3;
            } else if (car->gear < 4) {
                up = carEngineTorque(turn * (D_0c08a034 + car->gear)[1]);
                up -= turn * (D_0c08a034 + car->gear)[1] * 0.001375f;
                if (up * 0.4f > now) car->gear++;
            }
        }
    }
    if (car->clutch == 0) {
        car->rpm += car->power * (0.98f * 60.0f / (2.0f * 3.14159f));
        car->power = 0.0f;
    } else if (_builtin_fabsf(car->brake) < 14.0f) car->rpm += (car->turn * ratio - car->rpm) * (0.035f * 0.98f);
    else car->rpm += (car->turn * ratio - car->rpm) * (0.035f * 0.9f);
}
