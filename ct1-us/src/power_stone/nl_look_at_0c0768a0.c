/* @unit 0C0768A0-0C076B5C +r32 -align16 +abs=_nl_matrix_stacks=0C2B067C */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_look_at.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
typedef struct { float x, y, z; } Vec3;

typedef Vec3 MatrixVec3;
typedef struct {
    float xx, yx, zx, wx;
    float xy, yy, zy, wy;
    float xz, yz, zz, wz;
    float xw, yw, zw, ww;
} Matrix44;

extern void nlRotateAZ(int);
extern float nlInvertSqrt(float);
extern void nlRotateXSC(float, float);
extern void nlRotateYSC(float, float);
extern void nlTranslateNV(const MatrixVec3 *);
extern void nlSubVector3op(MatrixVec3 *, const MatrixVec3 *, const MatrixVec3 *);
extern void nlOuterProduct(const MatrixVec3 *, const MatrixVec3 *, MatrixVec3 *);
extern float nlUnitVector(MatrixVec3 *);
extern void nlMultiMatrix(const Matrix44 *);
typedef struct {
    short depth, capacity;
    const float *base;
    const float *next;
} MatrixStack;
extern MatrixStack nl_matrix_stacks;

void nlLookAt(const MatrixVec3 *from, const MatrixVec3 *to, int angle)
{
    MatrixVec3 delta;
    float length_xz_sq, inv_xz, inv_xyz;
    float dy;
    unsigned int roll = (unsigned short)angle;
    if (roll)
        nlRotateAZ(roll);
    delta.x = to->x - from->x;
    delta.y = to->y - from->y;
    delta.z = to->z - from->z;
    length_xz_sq = delta.x * delta.x + delta.z * delta.z;
    inv_xz = nlInvertSqrt(length_xz_sq);
    if (0U) length_xz_sq = inv_xz;
    dy = delta.y;
    inv_xyz = nlInvertSqrt(length_xz_sq + dy * dy);
    nlRotateXSC(-(delta.y * inv_xyz), inv_xyz / inv_xz);
    nlRotateYSC(delta.x * inv_xz, -(delta.z * inv_xz));
    nlTranslateNV(from);
}

#define SET_BASIS(matrix, right, up, forward) \
    (matrix).xx = (right).x; \
    (matrix).xy = (right).y; \
    (matrix).xz = (right).z; \
    (matrix).xw = 0.0f; \
    (matrix).yx = (up).x; \
    (matrix).yy = (up).y; \
    (matrix).yz = (up).z; \
    (matrix).yw = 0.0f; \
    (matrix).zx = (forward).x; \
    (matrix).zy = (forward).y; \
    (matrix).zz = (forward).z; \
    (matrix).zw = 0.0f; \
    (matrix).wx = 0.0f; \
    (matrix).wy = 0.0f; \
    (matrix).wz = 0.0f; \
    (matrix).ww = 1.0f

void nlLookAtUp_L(const MatrixVec3 *from, const MatrixVec3 *to, const MatrixVec3 *up)
{
    Matrix44 matrix;
    MatrixVec3 right, adjusted_up, forward;
    nlSubVector3op(&forward, to, from);
    nlOuterProduct(up, &forward, &right);
    nlOuterProduct(&forward, &right, &adjusted_up);
    nlUnitVector(&right);
    nlUnitVector(&adjusted_up);
    nlUnitVector(&forward);
    SET_BASIS(matrix, right, adjusted_up, forward);
    nlMultiMatrix(&matrix);
    nlTranslateNV(from);
}

void nlLookAtUp(const MatrixVec3 *from, const MatrixVec3 *to, const MatrixVec3 *up)
{
    Matrix44 matrix;
    MatrixVec3 right, adjusted_up, forward;
    forward.x = from->x - to->x;
    forward.y = from->y - to->y;
    forward.z = from->z - to->z;
    nlOuterProduct(up, &forward, &right);
    nlOuterProduct(&forward, &right, &adjusted_up);
    nlUnitVector(&right);
    nlUnitVector(&adjusted_up);
    nlUnitVector(&forward);
    SET_BASIS(matrix, right, adjusted_up, forward);
    nlMultiMatrix(&matrix);
    nlTranslateNV(from);
}

/* Finish the leaf transfer with bank restoration in the return delay slot. */
#pragma inline_asm(load_bank_half)
static void load_bank_half(const float *source)
{
    FRCHG
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FMOV.S @R4+,FR3
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FMOV.S @R4+,FR7
    FMOV.S @R4+,FR8
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR10
    FMOV.S @R4+,FR11
    FMOV.S @R4+,FR12
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR14
    FMOV.S @R4+,FR15
    RTS
    FRCHG
}

void nlLoadMatrix(register const void *source)
{
    if (!source) {
        const MatrixStack *stack;
        source = (stack = &nl_matrix_stacks)->next;
    }
    load_bank_half(source);
}
