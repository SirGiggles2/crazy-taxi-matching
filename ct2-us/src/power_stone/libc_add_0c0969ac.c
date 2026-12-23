/* @unit 0C0969AC-0C0969F4 +r13 +jsrflags -division=cpu -round=nearest -macsave=0 -optimize=1 -size -string=const -pic=1 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_add.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
void FUN_0c0962ac(unsigned char *to, const unsigned char *from, int n)
{
    int i;
    int sum;
    int carry = 0;

    for (i = n - 1; i >= 0; i--) {
        sum = to[i] + from[i] + carry;
        to[i] = (unsigned char)sum;
        carry = sum / 256;
    }
}
