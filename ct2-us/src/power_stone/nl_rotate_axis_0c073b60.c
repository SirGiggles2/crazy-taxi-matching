/* @unit 0C073B60-0C073BA0 +r32 +res00 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/naomi/nl_rotate_axis.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* Rotate the current matrix about an axis: normalise a copy of the axis, then nlRotateAxe. */
typedef struct { float x, y, z; } Vec3;
extern void FUN_0c073e10(Vec3 *v);
extern void nlRotateAxe(Vec3 *axis, int angle);

void nlRotate(const Vec3 *axis, int angle)
{
    struct {
        int angle;
        Vec3 copy;
    } local;

    local.angle = angle;
    local.copy.x = axis->x;
    local.copy.y = axis->y;
    local.copy.z = axis->z;
    FUN_0c073e10(&local.copy);
    /* the copy re-addressed from the frame base keeps the frame in r15 (no r14 frame pointer) */
    nlRotateAxe((Vec3 *)((char *)&local + 4), local.angle);
}
