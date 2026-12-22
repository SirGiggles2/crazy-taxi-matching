/* dk-setup smoke test: four CT1 US functions that match with SHC 5.1r03, one that does not.
   From docs/findings/ghidra-pilot.md. Addresses are the US pool values. */
typedef struct { int x, y, z; } VEC3;
typedef struct { int b[0x25B0 / 4]; } BACKUP;  /* int: char would call _slow_mvn, Sega calls _quick_mvn */

void GetLightVector(VEC3 *v)
{
    *v = *(VEC3 *)0x0C26BEE0;
}

void pfAddChar(char c)
{
    *(*(char **)0x0C26C018)++ = c;
    **(char **)0x0C26C018 = 0;
}

void CopyBackupBuffer(void)
{
    *(BACKUP *)0x0C28D5A8 = *(BACKUP *)0x0C2881F0;
}

int CourseTableGet(int n)
{
    return n * 12 + *(int *)0x0C2A4350;
}

void End_Time_Count(int m)
{
    if (m == 0) {
        *(unsigned int *)0x0C2A5210 = *(unsigned int *)0x0C2A5210 & 0xFFFFFFFE;
    }
}
