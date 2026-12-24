/* @unit 0C06A394-0C06A3D4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C06A394-0C06A3D4: sets the root z of two motions to 0
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned int num, joints; VEC *data; } MOTION;

extern MOTION D_0ca75d74, D_0ca7bbdc;
void motionClearRootZ(MOTION *m);

void PatchMotion(void)
{
    motionClearRootZ(&D_0ca75d74);
    motionClearRootZ(&D_0ca7bbdc);
}

void motionClearRootZ(MOTION *m)
{
    unsigned int i;
    VEC *p = m->data;

    for (i = 0; i < m->num; i++) {
        p->z = 0.0f;
        p += (m->joints + 1) * 2 + 1;
    }
}
