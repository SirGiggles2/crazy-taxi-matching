/* @unit 0C0957F0-0C095924 +r32 +jsrflags -division=cpu -round=nearest -macsave=0 -optimize=1 -size -string=const -pic=1 +res00 +abs=_k_its_round_steps=0C117774,_umemcmp_2=0C096284 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_its.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
extern int _rsfts(unsigned char *bytes, int n, short bits);
extern int umemcmp_2(const unsigned char *s1, const unsigned char *s2, int n);
extern int _sub(int mode, unsigned char *to, const unsigned char *from, int n);
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
extern const unsigned char k_its_round_steps[17][8];
void _its(const unsigned char *value, char *digits, int n);

void _its(const unsigned char *value, char *digits, int n)
{
    int bit;
    int place;
    int digit;
    int remains;
    int weight;
    int skip;
    char *out;
    unsigned char rest[8];
    unsigned char step[8];
    remains = 1;
    out = digits + n;
    *out = '\0';
    memcpy(rest, value, 8);
    for (place = n - 1; place >= 0; place--) {
        skip = 8 - ((((place + 1) / 5) + 1) * 2);
        memcpy(step + skip, k_its_round_steps[place] + skip, 8 - skip);
        digit = 0;
        weight = 8;
        for (bit = 0; bit < 4; bit++) {
            if (umemcmp_2(rest + skip, step + skip, 8 - skip) >= 0) {
                remains = _sub(0, rest + skip, step + skip, 8 - skip);
                digit += weight;
            }
            weight /= 2;
            if (weight == 0) {
                break;
            }
            _rsfts(step + skip, 8 - skip, 1);
        }
        if (remains == 0) {
            *--out = (char)(digit + '0');
            while (--out >= digits) {
                *out = '0';
            }
            return;
        }
        *--out = (char)(digit + '0');
    }
}
