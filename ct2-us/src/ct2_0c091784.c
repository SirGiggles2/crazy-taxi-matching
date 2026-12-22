/* @unit 0C091784-0C0917AC -pic=1 +abs=__fmtout=0C093D08 +res00 */
extern int _fmtout(int kind, void *sink, char *buffer, const char *format, void *args);

int vsprintf(char *buffer, const char *format, void *args)
{
    return _fmtout(1, 0, buffer, format, args);
}
