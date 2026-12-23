/* @unit 0C089238-0C08927C +r32 +jsrnearestflags -division=cpu -optimize=1 -string=const -pic=1 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_add.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
void _add(unsigned char *to, const unsigned char *from, int n)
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
