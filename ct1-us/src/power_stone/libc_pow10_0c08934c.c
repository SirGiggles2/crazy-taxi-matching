/* @unit 0C08934C-0C0893E4 +r32 +jsrnearestflags -division=cpu -optimize=1 -string=const -pic=1 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_pow10.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
int _pow5(int, signed char *);
int _lsfts(signed char *, int, int);
int memset(void *, int, int);
int memmove(void *, const void *, int);
int _pow10(int exponent, short *result_exponent, void *result)
{
    signed char bytes[8];
    register signed char *p;
    int skipped;
    int shift;
    int remaining;
    unsigned char mask;
    *result_exponent = exponent + 63;
    _pow5(exponent, bytes);
    memset(result, 0, 8);
    skipped = 0;
    shift = 0;
    p = bytes;
    while (*p == 0) {
        p++;
        skipped++;
        *result_exponent -= 8;
    }
    mask = 0x80;
    while (((unsigned char)*p & mask) == 0) {
        mask >>= 1;
        shift++;
    }
    _lsfts(p, remaining = 8 - skipped, shift);
    *result_exponent -= shift;
    return memmove(result, p, remaining);
}
