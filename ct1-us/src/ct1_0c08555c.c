/* @unit 0C08555C-0C085584 +abs=__fmtout=0C086BD8 -pic=1 */
extern int _fmtout(int kind, void *sink, char *buffer, const char *format, void *args);

int vsprintf(char *buffer, const char *format, void *args)
{
    return _fmtout(1, 0, buffer, format, args);
}
