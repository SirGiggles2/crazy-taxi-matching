/* @unit 0C0210D4-0C021244 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0210D4-0C021244: car: turn the wheels with the steering, and share the weight over the wheels
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { float f0[3], load; char c10[100]; float y, h; char c7c[4]; short ang, pad; } WHEEL;
typedef struct { int i0[23], mode, i60[4]; VEC *box; char c74[130]; short ay, az, c_fa; char cfc[24]; short steer; char c116[138]; WHEEL wheel[4]; } CAR;
extern CAR D_0c176e4c;

void carSteerWheels(CAR *car)
{
    WHEEL *w = car->wheel;

    if (car->mode != 3) {
        w->ang = car->steer;
        w++;
        w->ang = car->steer;
        w++;
        if (car->steer < 0x600 && car->steer > -0x600) {
            w->ang = car->steer * 0.37f;
            w++;
            w->ang = car->steer * 0.37f;
        } else if (car->steer > 0) {
            w->ang = -((car->steer - 0x600) * 0.16f) + 568.32f;
            w++;
            w->ang = -((car->steer - 0x600) * 0.16f) + 568.32f;
        } else {
            w->ang = -((car->steer + 0x600) * 0.16f) - 568.32f;
            w++;
            w->ang = -((car->steer + 0x600) * 0.16f) - 568.32f;
        }
    } else {
        car->wheel[1].ang = car->steer * 0.1f;
        car->wheel[0].ang = car->steer * 0.1f;
        car->wheel[3].ang = -car->steer;
        car->wheel[2].ang = -car->steer;
    }
}

void carSpreadWheelLoad(float side, float front, float load)
{
    CAR *car = &D_0c176e4c;
    WHEEL *w = car->wheel;

    w->load = (1.0f - side) * (1.0f - front) * load;
    w++;
    w->load = side * (1.0f - front) * load;
    w++;
    w->load = (1.0f - side) * front * load;
    w++;
    w->load = side * front * load;
}
