/* @unit 0C09664C-0C0966BC +r32 +jsrflags -division=cpu -round=nearest -macsave=0 -optimize=1 -size -string=const -pic=1 +res00 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_mult64.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
extern void _mult(unsigned char *left, const unsigned char *right, unsigned char *product);
extern int _lsft(unsigned char *mantissa, int length);
extern void FUN_0c096228(unsigned char *mantissa, int length, int position);
extern void *memcpy(void *destination, const void *source, unsigned int length);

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
    FUN_0c096228(result, 16, 66);
    result[8] &= 224;
    return (int)memcpy(left, result, 9);
}
