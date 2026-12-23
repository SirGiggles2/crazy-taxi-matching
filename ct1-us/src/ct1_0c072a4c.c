/* @unit 0C072A4C-0C072A7E -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C072A4C-0C072A7E: turn an angle part of the way to a goal
 *
 * Part of the big fish file 0C0721B8-0C072B04 (ct1_0c0721b8.c, which holds this function too). It has no constant pool, so it links
 * alone. Delete this file when the whole file is a unit. */

void BigOneHomeAngle(float rate, int goal, int *ang)
{
    int d = (short)goal - (short)*ang;

    if (d >= -d) {
        *ang -= (int)((float)-d * rate);
    } else {
        *ang += (int)((float)d * rate);
    }
}
