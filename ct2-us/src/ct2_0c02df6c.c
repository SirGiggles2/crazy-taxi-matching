/* @unit 0C02DF6C-0C02DFA8 +res00 +abs=__quick_odd_mvn=0C080600 */
/* InitHomingAngle, named from its CT1 twin 0C035848; ported from ct1_0c035848.c. */

typedef struct { float x, y, z; } HVEC;
typedef struct { HVEC a; HVEC b; HVEC c; float d; float e; } HOMING;

void InitHomingAngle(HOMING *a4, HVEC *a5);

void InitHomingAngle(HOMING *a4, HVEC *a5)
{
    a4->a = a4->c = *a5;
    a4->b = *(HVEC *)0x0C0A33D8;
    a4->d = 1.0f;
    a4->e = 0.0f;
}
