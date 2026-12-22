/* @unit 0C000000-0C000000 -extra=a=400 */
/* Straight-line functions with calls and guards (batch gen_aht): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { float x, y, z; } HVEC;
typedef struct { HVEC a; HVEC b; HVEC c; float d; float e; } HOMING;

void InitHomingVector(HOMING *a4, HVEC *a5);

void InitHomingVector(HOMING *a4, HVEC *a5)
{
    a4->a = a4->c = *a5;
    a4->b = *(HVEC *)0x0C095B68;
    a4->d = 1.0f;
    a4->e = 0.0f;
}
