/* @unit 0C09472C-0C094740 -pic=1 +abs=__slow_strcmp1=0C094D7C +res00 */
extern int _slow_strcmp1(const char *left, const char *right);

int FUN_0c09402c(const char *left, const char *right)
{
    int result = _slow_strcmp1(left, right);
    return result;
}
