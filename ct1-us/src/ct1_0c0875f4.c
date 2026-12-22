/* @unit 0C0875F4-0C087608 +abs=__slow_strcmp1=0C087E9C -pic=1 */
/* CT1 US twin of ct2-us/src/ct2_0c09472c.c (33680ed). */
extern int _slow_strcmp1(const char *left, const char *right);

int strcmp(const char *left, const char *right)
{
    int result = _slow_strcmp1(left, right);
    return result;
}
