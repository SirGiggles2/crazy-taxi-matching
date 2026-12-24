/* @unit 0C08927C-0C08934C +r32 +jsrflags -division=cpu -round=nearest -optimize=1 -size -string=const -macsave=1 -pic=1 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_mult.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
extern void _add(unsigned char *to, const unsigned char *from, int n);
extern void _mvsto2b(unsigned char *bytes, const unsigned short *half);
typedef unsigned long size_t;
extern void *memmove(void *s1, const void *s2, size_t n);
extern void *memset(void *s, int c, size_t n);
void _mult(const unsigned char *a, const unsigned char *b,
           unsigned char *product);

void _mult(const unsigned char *a, const unsigned char *b,
           unsigned char *product)
{
    short i;
    short j;
    unsigned short partial;
    unsigned char row[16];
    unsigned short term;
    memset(product, 0, 16);
    for (i = 7; i >= 0; --i) {
        if (b[i] != 0) {
            memset(row, 0, 16);
            for (j = 7; j >= 0; --j) {
                term = a[j] * b[i];
                partial = *(row + i + j + 1);
                partial += term;
                _mvsto2b(row + i + j, &partial);
            }
            if (i == 7) {
                memmove(product + i, row + i, 9);
            } else {
                _add(product + i, row + i, 9);
            }
        }
    }
}
