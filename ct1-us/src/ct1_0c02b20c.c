/* @unit 0C02B20C-0C02B25C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02B20C-0C02B25C: turn an angle part of the way to another one; float remainder.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

void HomingAngle1(int to, short *ang, float rate)
{
    int a, b, c;

    b = to - *ang;
    a = *ang - to;
    if ((unsigned short)b >= (unsigned short)a) {
        *ang -= (int)((unsigned short)a * rate);
    } else {
        *ang += (int)((unsigned short)b * rate);
    }
}

float Fmod(float a, float b)
{
    a -= (int)(a / b) * b;
    return a;
}
