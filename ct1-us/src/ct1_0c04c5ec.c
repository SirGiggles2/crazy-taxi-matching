/* @unit 0C04C5EC-0C04C7A4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C04C5EC-0C04C7A4: word search with a skip table, a mirrored vector, key repeat in menus
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { char c0[27], up, down, left, right; } PAD;
extern PAD D_0c1ebf6c[];
extern int D_0c2a4360[256];         /* how far to skip for each letter */
int strlen(const char *s);
int strncmp(const char *a, const char *b, int n);
float nlInnerProduct(VEC *a, VEC *b);
void nlScaleUnitVector(VEC *out, VEC *in, float len);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);

void table(char *word)
{
    int i;
    int n = strlen(word);

    for (i = 0; i <= 255; i++) D_0c2a4360[i] = n;
    for (i = 0; i < n - 1; i++) D_0c2a4360[word[i]] = n - 1 - i;
}

int search(char *text, char *word)
{
    int n = strlen(text);
    int m = strlen(word);
    char *p = text + m - 1;

    while (p < text + n) {
        if (*p == word[m - 1]) {
            if (strncmp(p - m + 1, word, m) == 0) return 1;
        }
        p += D_0c2a4360[*p];
    }
    return 0;
}

VEC Reflection(VEC normal, VEC v)
{
    VEC back, out;
    float d;

    d = nlInnerProduct(&normal, &v) * 2.0f;
    nlScaleUnitVector(&back, &normal, -d);
    nlAddVector3op(&out, &back, &v);
    return out;
}

void General_Key_Control(int *count, int *held, int *item, int items, int wait)
{
    if (D_0c1ebf6c->down) {
        if (*held == 0) *item = (*item + 1) % items;
        if (++*count > wait) *held = 0;
        else *held = 1;
    } else if (D_0c1ebf6c->up) {
        if (*held == 0) {
            if (*item == 0) *item = items - 1;
            else *item = (*item - 1) % items;
        }
        if (++*count > wait) *held = 0;
        else *held = 1;
    } else if (!D_0c1ebf6c->up && !D_0c1ebf6c->down && !D_0c1ebf6c->left && !D_0c1ebf6c->right) {
        *count = 0;
        *held = 0;
    }
}
