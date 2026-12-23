/* @unit 0C0230BC-0C0231B4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0230BC-0C0231B4: car: lean the body by how high each wheel is
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { float f0[3], load; char c10[100]; float y, h; char c7c[4]; short ang, pad; } WHEEL;
typedef struct { int i0[23], mode, i60[4]; VEC *box; char c74[130]; short ay, az, c_fa; char cfc[24]; short steer; char c116[138]; WHEEL wheel[4]; } CAR;
void TOANG2(float x, float y, short *ang);

void carBodyTilt(CAR *car)
{
    short ang;
    WHEEL *w = car->wheel;

    TOANG2((w[1].y + w[0].y) * 0.5f - (w[3].y + w[2].y) * 0.5f, car->box[1].z - car->box[3].z, &ang);
    car->az = car->az + ang;
    TOANG2((w[1].h + w[0].h) * 0.5f - (w[3].h + w[2].h) * 0.5f, car->box[1].z - car->box[3].z, &ang);
    car->ay = car->ay - ang;
    TOANG2((w[1].h + w[3].h) * 0.5f - (w[0].h + w[2].h) * 0.5f, car->box[0].x - car->box[1].x, &ang);
    car->c_fa = car->c_fa - ang;
}
