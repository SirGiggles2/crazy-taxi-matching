/* @unit 0C095D54-0C095E58 +r32 +jsrflags -division=cpu -round=nearest -macsave=0 -optimize=1 -size -string=const -pic=1 +res00 +abs=_power=0C0966D8 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_calcnpw.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
extern int _divws(void);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void power(int power, short *exponent, unsigned char *mantissa);
extern void _div64(short *exponent, unsigned char *mantissa, short other_exponent, unsigned char *other);
extern void _mult64(short *exponent, unsigned char *mantissa, short other_exponent, const unsigned char *other);
extern void FUN_0c096228(unsigned char *value, int size, int bit);
extern int _rsfts(unsigned char *value, int size, short shift);
extern int FUN_0c096138(unsigned char *value, int bits);

/* Hitachi runtime: scale a mantissa by 10**power and align it to a 64-bit integer mantissa. */
void _calcnpw(short input_exponent, unsigned char *input, int npw, unsigned char *output)
{
    short exponent;
    short shift, bytes, i;
    short bits_per_byte;
    unsigned char mantissa[9];

    bits_per_byte = 8;
    if (npw > 0) {
        power(npw, &exponent, mantissa);
        _div64(&exponent, mantissa, input_exponent, input);
    } else {
        power(-npw, &exponent, mantissa);
        _mult64(&exponent, mantissa, input_exponent, input);
    }
    shift = 63 - exponent;
    bytes = shift / bits_per_byte;
    FUN_0c096228(mantissa, 9, 66 - shift);
    for (i = 8; i >= bytes; i--)
        mantissa[i] = mantissa[i - bytes];
    for (; i >= 0; i--)
        mantissa[i] = 0;
    _rsfts(mantissa, 9, shift - bytes * 8);
    exponent = 63;
    FUN_0c096138(mantissa, 64);
    memcpy(output, mantissa, 8);
}
