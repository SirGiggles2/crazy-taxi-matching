/* @unit 0C031614-0C031670 -macsave=1 +res00 */
/* CT1 save and delete wrappers. The CT2 US save flags come from 0C031664. */
typedef struct { unsigned short year; unsigned char month, day, hour, minute, second, dayofweek; } BUS_TIME;
typedef struct { BUS_TIME t; int pad; } SYS_RTC_DATE;               /* 12 bytes */
int syRtcGetDate(SYS_RTC_DATE *);
int buSaveFile(int, char *, void *, int, BUS_TIME *, int);
int buDeleteFile(int, char *);

int BupSave(int drive, char *name, void *buf, int nblock)
{
    BUS_TIME time;
    SYS_RTC_DATE date;

    syRtcGetDate(&date);
    time = *(BUS_TIME *)&date;
    return buSaveFile(drive, name, buf, nblock, &time, 0x80000010);
}

int BupDelete(int drive, char *name)
{
    return buDeleteFile(drive, name);
}
