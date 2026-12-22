/* The CT1 twins of ct2-us/src/ct2_0c010080.c, with the rest of their shared-pool unit. */
typedef struct { int words[7]; } EepromWords;
typedef struct { int words[442]; } BookkeepWords;

extern EepromWords eeprom;
extern const EepromWords default_eeprom;
extern BookkeepWords bookkeep;
extern const BookkeepWords default_bookkeep;
extern unsigned short kyaku_count[], kousya_count[];

void Init_EEPROM(void)
{
    eeprom = default_eeprom;
}

void InitBookkeep(void)
{
    bookkeep = default_bookkeep;
}

void FUN_0c0200a6(void)
{
}

void SetKyakuCount(int index)
{
    kyaku_count[index]++;
}

void SetKousyaCount(int index)
{
    kousya_count[index]++;
}
