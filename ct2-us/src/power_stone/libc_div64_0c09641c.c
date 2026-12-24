/* @unit 0C09641C-0C0965C0 +r32 +jsrflags -division=cpu -round=nearest -macsave=0 -optimize=1 -size -string=const -pic=1 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_div64.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* C runtime (SHC floating-point support): mantissa division by restoring long division on byte strings.
   x / y over 8-byte mantissas: 66 quotient bits (shift, trial subtract, FUN_0c0962ac back), a sticky bit (0x20 in byte 12) when a
   remainder is left, then normalised until the top bit is set while the exponent at *exp counts down; e2 - *exp is the
   result exponent. The 9 result bytes go back to x. Helpers: _lsft/_rsft (shift a byte string by one bit), _sub/FUN_0c0962ac. */
extern void *memset(void *, int, int);
extern void *memcpy(void *, const void *, int);
extern void _lsft(unsigned char *, int);
extern void _rsft(unsigned char *, int);
extern int _sub(int, unsigned char *, unsigned char *, int);
extern void FUN_0c0962ac(unsigned char *, unsigned char *, int);

void _div64(short *exp, unsigned char *x, short e2, unsigned char *y)
{
    unsigned char a[12];
    unsigned char b[12];
    unsigned char q[16];
    int i;
    unsigned char *p;

    memset(a, 0, 4);
    memcpy(&a[4], y, 8);
    memset(b, 0, 4);
    memcpy(&b[4], x, 8);
    memset(q, 0, 16);
    for (i = 0; i < 66; i++) {
        _lsft(q, 12);
        if (_sub(0, a, b, 12) >= 0)
            q[11]++;
        else
            FUN_0c0962ac(a, b, 12);
        _lsft(a, 12);
    }
    for (i = 0; i < 2; i++)
        _rsft(q, 16);
    if (a[0] || a[1] || a[2] || a[3] || a[4] || a[5] || a[6] || a[7] || a[8] || a[9] || a[10] || a[11])
        q[12] |= 0x20;
    *exp = e2 - *exp;
    if (q[4] || q[5] || q[6] || q[7] || q[8] || q[9] || q[10] || q[11] || q[12]) {
        for (p = &q[4]; !(*p & 0x80); ) {
            _lsft(p, 9);
            (*exp)--;
        }
    }
    memcpy(x, &q[4], 9);
}
