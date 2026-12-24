/* Partial, not a build unit yet: 0C013A30-0C013B2C, options -macsave=1 +res00. */
/* Crazy Taxi 2 US 0C013A30-0C013B2C: car: lean the body by how high each wheel is.
 * Same code as CT1 carBodyTilt (ct1_0c0230bc.c); the car struct is 4 bytes bigger. codediff.py: 0.
 * It cannot link alone: the function in front, FUN_0c012e78, keeps its constant 340 in this pool (0C013B12)
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { float f0[3], load; char c10[100]; float y, h; char c7c[4]; short ang, pad; } WHEEL;
typedef struct { int i0[23], mode, i60[5]; VEC *box; char c74[130]; short ay, az, c_fa; char cfc[24]; short steer; char c116[138]; WHEEL wheel[4]; } CAR;
void FUN_0c01b920(float x, float y, short *ang);

void FUN_0c013a30(CAR *car)
{
    short ang;
    WHEEL *w = car->wheel;

    FUN_0c01b920((w[1].y + w[0].y) * 0.5f - (w[3].y + w[2].y) * 0.5f, car->box[1].z - car->box[3].z, &ang);
    car->az = car->az + ang;
    FUN_0c01b920((w[1].h + w[0].h) * 0.5f - (w[3].h + w[2].h) * 0.5f, car->box[1].z - car->box[3].z, &ang);
    car->ay = car->ay - ang;
    FUN_0c01b920((w[1].h + w[3].h) * 0.5f - (w[0].h + w[2].h) * 0.5f, car->box[0].x - car->box[1].x, &ang);
    car->c_fa = car->c_fa - ang;
}
