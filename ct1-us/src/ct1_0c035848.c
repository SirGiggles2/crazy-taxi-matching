/* @unit 0C035848-0C035884 +abs=__quick_odd_mvn=0C080AE8 */
/* CT1 US InitHomingAngle, 0C035848. Body saved in wave 8 (tools/shcmatch/matched/ct1/InitHomingAngle.c). */

typedef struct { float x, y, z; } HVEC;
typedef struct { HVEC a; HVEC b; HVEC c; float d; float e; } HOMING;

void InitHomingAngle(HOMING *a4, HVEC *a5);

void InitHomingAngle(HOMING *a4, HVEC *a5)
{
    a4->a = a4->c = *a5;
    a4->b = *(HVEC *)0x0C095B74;
    a4->d = 1.0f;
    a4->e = 0.0f;
}
