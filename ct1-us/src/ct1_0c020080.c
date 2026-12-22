/* @unit 0C020080-0C0200E4 +abs=__quick_odd_mvn=0C080AE8,__quick_mvn=0C080A2C,_eeprom=0C176744,_default_eeprom=0C089DC8,_bookkeep=0C176760,_default_bookkeep=0C0896E0,_kyaku_count=0C176BF0,_kousya_count=0C176DF8 -extra=a=400 */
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
