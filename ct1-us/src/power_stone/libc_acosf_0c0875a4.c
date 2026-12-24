/* @unit 0C0875A4-0C0875F4 +r32 +jsrnearestflags -division=cpu -optimize=1 -string=const -pic=1 +abs=_g_libc_errno=0C2B5040 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_acosf.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* Cosine through _in_coss, setting errno to EDOM-style codes for NaN (1101) or infinity (1100) results. */
extern float _in_coss(float);
/* errno */
extern volatile int g_libc_errno;

float cos(float value)
{
    float result = _in_coss(value);
    if ((*(unsigned int *)&result & 0x7f800000) == 0x7f800000) {
        if (*(unsigned int *)&result & 0x7fffff)
            g_libc_errno = 1101;
        else
            g_libc_errno = 1100;
    }
    return result;
}
