/* @unit 0C080C34-0C080C48 +r32 +jsrnearestflags -division=cpu -optimize=1 -string=const -pic=1 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/libc/libc_strcpy.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* linker symbol _slow_strcpy = libc_slow_strcpy */
char *strcpy(char *s1, const char *s2)
{
    return _builtin_strcpy(s1, s2);
}
