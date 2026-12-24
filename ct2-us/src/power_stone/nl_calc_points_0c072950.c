/* @unit 0C072950-0C07298C +r32 -align16 +res00 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/naomi/nl_calc_points.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
typedef struct { float x, y, z; } Vec3;
extern void FUN_0c072230(const Vec3 *, Vec3 *);

/* Transform count points through the current matrix, one FUN_0c072230 call each. */
void FUN_0c072250(const Vec3 *src, Vec3 *dst, int count)
{
    struct {
        const Vec3 *src;
        Vec3 *dst;
        int count;
    } args;
    (void)&args;
    args.src = src;
    args.dst = dst;
    args.count = count;
    goto test;
again:
    FUN_0c072230(args.src++, args.dst++);
test:
    if (--args.count >= 0)
        goto again;
}
