/* @unit 0C096AC4-0C096B5C +r13 +jsrflags -pic=1 +inc=sdk_jsr/sdk/sofdec +inc=sdk_jsr/sdk/shinobi +inc=sdk_jsr/sdk +inc=sdk_jsr/sdk/include +res00 +abs=__pow5=0C096190 */
/* From reshaped/jet-set-radio fed6789, sdk/runtime/_pow10.c, cut to the functions that are the same here. Credit: reshaped. See ORIGIN.md. */
#include <multiprec.h>
#include <string.h>

extern void _pow5(int n, unsigned char *bytes);

/* store 10^n, for n from 0 to 27, as an 8-byte fraction and its exponent.
 * the fraction is 5^n shifted left until its top bit is set. the exponent is
 * n + 63 less the shift */
void _pow10(int n, short *exponent, unsigned char *fraction)
{
    unsigned char five[8];
    unsigned char *top;
    unsigned char mask;
    int bytes;
    int bits;

    *exponent = n + 63;
    _pow5(n, five);
    memset(fraction, 0, 8);
    bytes = 0;
    bits = 0;
    top = five;
    while (*top == 0) {
        *exponent -= 8;
        top++;
        bytes++;
    }
    mask = 0x80;
    while ((*top & mask) == 0) {
        mask >>= 1;
        bits++;
    }
    _lsfts(top, 8 - bytes, bits);
    *exponent -= bits;
    memcpy(fraction, top, 8 - bytes);
}
