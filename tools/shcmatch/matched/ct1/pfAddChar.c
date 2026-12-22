void pfAddChar(char c)
{
    *(*(char **)0x0C26C018)++ = c;
    **(char **)0x0C26C018 = 0;
}
