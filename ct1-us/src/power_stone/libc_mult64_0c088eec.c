/* @unit 0C088EEC-0C088F5C +r32 +jsrnearestflags -division=cpu -optimize=1 -string=const -pic=1 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_mult64.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
extern void _mult(unsigned char *left, const unsigned char *right, unsigned char *product);
extern int _lsft(unsigned char *mantissa, int length);
extern void _setsbit(unsigned char *mantissa, int length, int position);
extern void *memmove(void *destination, const void *source, unsigned int length);

/* manual: multiply mantissas, normalize and round the product, then copy it back. */
int _mult64(short *exponent, unsigned char *left, int right_exponent,
            const unsigned char *right)
{
    unsigned char storage[16];
    unsigned char *result;
    short *ep = exponent;

    right_exponent += *ep;
    *ep = right_exponent;
    result = storage;
    _mult(left, right, result);
    if (result[0] & 128)
        ++*ep;
    else
        _lsft(result, 16);
    _setsbit(result, 16, 66);
    result[8] &= 224;
    return (int)memmove(left, result, 9);
}
