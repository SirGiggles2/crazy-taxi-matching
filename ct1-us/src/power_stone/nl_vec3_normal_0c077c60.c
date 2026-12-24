/* @unit 0C077C60-0C077E3C +r32 -align16 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_vec3_normal.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
typedef struct { float x, y, z; } Vec3;
extern void nlOuterProduct(Vec3 *,Vec3 *,Vec3 *);
extern float nlInnerProduct(Vec3 *,Vec3 *);
extern float nlInvertSqrt(float);
/* pass both edge vectors on the stack and return an integer normalization flag. */
int nlUnitNormalVectorCCW(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal)
{
    Vec3 first, second;
    float length, scale;
    first.x = b->x - a->x;
    first.y = b->y - a->y;
    first.z = b->z - a->z;
    second.x = c->x - b->x;
    second.y = c->y - b->y;
    second.z = c->z - b->z;
    nlOuterProduct(&first, &second, normal);
    length = nlInnerProduct(normal, normal);
    if (length == 0.0f)
        return 0;
    scale = nlInvertSqrt(length);
    normal->x *= scale;
    normal->y *= scale;
    normal->z *= scale;
    return 1;
}

/* reversed cross-product argument order reverses the normal, with the same r0 flag. */
int nlUnitNormalVectorCW(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal)
{
    Vec3 first, second;
    float length, scale;
    first.x = b->x - a->x;
    first.y = b->y - a->y;
    first.z = b->z - a->z;
    second.x = c->x - b->x;
    second.y = c->y - b->y;
    second.z = c->z - b->z;
    nlOuterProduct(&second, &first, normal);
    length = nlInnerProduct(normal, normal);
    if (length == 0.0f)
        return 0;
    scale = nlInvertSqrt(length);
    normal->x *= scale;
    normal->y *= scale;
    normal->z *= scale;
    return 1;
}

#pragma inline_asm(normalize_to)
static float normalize_to(float *point, float *out)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI0 FR7
    ADD #12,R5
    FIPR FV4,FV4
    FMOV FR7,FR0
    FSQRT FR0
    .DATA.W H'F77D
    FMUL FR7,FR6
    FMUL FR7,FR5
    FMUL FR7,FR4
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
}

float nlUnitVector(float *point)
{
    return normalize_to(point, point);
}

float nlUnitVectorsd(float *point, float *out)
{
    return normalize_to(point, out);
}

#pragma inline_asm(normalize_only)
static void normalize_only(float *point)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI0 FR7
    FIPR FV4,FV4
    .DATA.W H'F77D
    FMUL FR7,FR6
    FMUL FR7,FR5
    FMUL FR7,FR4
    FMOV.S FR6,@-R4
    FMOV.S FR5,@-R4
    FMOV.S FR4,@-R4
}

void nlVoidUnitVector(float *point)
{
    normalize_only(point);
}
