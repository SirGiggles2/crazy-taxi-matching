/* @unit 0C0946DC-0C09472C +r32 +jsrflags -division=cpu -round=nearest -macsave=0 -optimize=1 -size -string=const -pic=1 +res00 +abs=_g_libc_errno=0C2CD2F8 */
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
