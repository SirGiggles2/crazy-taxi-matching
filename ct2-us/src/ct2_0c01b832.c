/* @unit 0C01B832-0C01B86E -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C01B832-0C01B86E: turn an angle part of the way to another one. Twin of ct1_0c02b20c.c.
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

