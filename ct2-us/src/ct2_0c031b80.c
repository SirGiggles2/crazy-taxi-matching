/* @unit 0C031B80-0C033338 -macsave=1 +res00 +asmfunc=FUN_0c031d0c,FUN_0c031e86,FUN_0c031ede,FUN_0c031f1c,FUN_0c032a60 */
/* Not solved: FUN_0c031d0c (22 instructions off) and FUN_0c032a60 (12 off); the build keeps Sega's instructions for them. FUN_0c031e86,
 * FUN_0c031ede and FUN_0c031f1c are solved, but the constants of FUN_0c031d0c stand behind them, so they are kept as well for now. */
/* Crazy Taxi 2 US 0C031B80-0C033338: save data, second part: compare and check the save, pack and unpack replay data, print money,
 * distances and times into strings, and read and write the files on the memory card: the rankings, a replay, the two customer files, a
 * temporary file and the one that unlocks everything, most with a page of readable text in front. */

typedef struct { unsigned short year; unsigned char month, day, hour, minute, second, dayofweek; } BUS_TIME;
typedef struct { BUS_TIME t; int pad; } SYS_RTC_DATE;               /* 12 bytes */
typedef struct {
    char vms_comment[18];
    char btr_comment[34];
    char game_name[16];
    void *icon_palette;
    void *icon_data;
    unsigned short icon_num, icon_speed;
    void *visual_data;
    unsigned short visual_type, reserved;
    void *save_data;
    int save_size;
} BUS_BACKUPFILEHEADER;                                             /* 96 bytes */
typedef struct { char start[10]; BUS_TIME time; short rest; } BUS_FILEINFO;

/* One line of a ranking: the money, the result, a slash, the driver. */
typedef struct { char money[17]; char result[11]; char slash; char driver[8]; } ROW;    /* 37 bytes */
typedef ROW PAGE[24];
/* The page of text at the start of a file. */
typedef struct {
    char top[20];
    char serial[190];               /* "DC--" "-US-" and twelve digits */
    char date[14];
    char money1[40];
    char money2[20];
    char mode1[60], place1[60], driver1[60];
    char mode2[60], place2[60], driver2[62];
    ROW row;                        /* 286 */
    int size;                       /* 2AC */
} PAPER;                                                            /* 2B0 bytes */

typedef struct { int score, i4; char driver; char c9[51]; } RECORD; /* 60 bytes */
typedef struct {
    int i0[2];
    RECORD best[4][2], second[4][2];
    RECORD mini[16];
} RECORDS;
typedef struct {
    char head[646];
    ROW row[4][24];                 /* 286: page 0 is everybody, the others are one place each */
    char pad[6];
    int data[974];                  /* 106C */
    int sum;                        /* 1FA4 */
} SYSFILE;                                                          /* 1FA8 bytes */
typedef struct {
    PAPER paper;
    int i2b0[8];
    RECORD rec;                     /* 2D0 */
    char data[1060];
} CUSTFILE;                                                         /* 730 bytes */
typedef struct { CUSTFILE f; char image[6000]; } CUSTSAVE;
typedef struct {
    PAPER paper;
    int i2b0[8];
    int mode, driver;               /* 2D0 */
    int i2d8[3];
    int score, time;                /* 2E4 */
    int i2ec[4];
    int sum;                        /* 2FC */
} PLAYHEAD;                                                         /* 300 bytes */
typedef struct { char mark[32]; int i20, i24; } CLEARDATA;          /* 40 bytes */

extern SYSFILE D_0c28be0c, D_0c291444;
extern RECORDS D_0c28cea8;
extern int D_0c28ce78[], D_0c28ddb0;
extern BUS_TIME D_0c28ec3c;         /* when the file was saved */
extern CUSTFILE D_0c28ddb4, D_0c28e4e4;
extern CUSTFILE D_0c318000[];
extern char D_0c318730[], D_0c11a930[];
extern int D_0c3182b0[], D_0c31872c;
extern PLAYHEAD D_0c2aa3fc;
extern char D_0c28ec44[];           /* load buffer */
extern PLAYHEAD *D_0c2aa6fc;
extern int D_0c2aa700;
extern CLEARDATA D_0c28ec14;
extern char D_0c0b36f8[];
extern char D_0c12837c[];
extern unsigned char D_0c128384[];     /* serial number of the console */
extern char *D_0c129148[];          /* names of the modes */
extern char *D_0c1291ac[];          /* names of the places, long and short */
extern char *D_0c1291d8[];
extern char *D_0c1291b8[];          /* names of the drivers */
extern char D_0c0b3a90[], D_0c0b3aa0[], D_0c0b3ab0[], D_0c0b3ac8[], D_0c0b3ad8[], D_0c0b3ae8[], D_0c0b3af8[];
extern char D_0c128390[], D_0c1283a0[], D_0c1283ba[], D_0c1283d7[], D_0c1283e2[], D_0c1283fc[];
extern char D_0c12840c[], D_0c12841b[], D_0c12842a[], D_0c128449[], D_0c128468[], D_0c128478[];
extern char D_0c128488[], D_0c128499[], D_0c1284b5[];
extern char D_0c1284c5[], D_0c1284e5[], D_0c128ae5[], D_0c128b05[], D_0c128d05[], D_0c128d25[], D_0c128f25[], D_0c128f45[];

void *memset(void *, int, int);
void *memcpy(void *, void *, int);
int memcmp(void *, void *, int);
char *FUN_0c0800c8(char *, char *);     /* strcpy */
int FUN_0c07ffac(int);                  /* abs */
int syRtcGetDate(SYS_RTC_DATE *);
int buIsReady(int);
int buStat(int);
int buGetLastError(int);
int buDeleteFile(int, char *);
int buMakeBackupFileImage(void *, BUS_BACKUPFILEHEADER *);
int buCalcBackupFileSize(int, int, int);
void *nlMalloc(int);
void nlFree(void *);
int BupSave(int drive, char *name, void *buf, int nblock);
int buGetFileInfo(int, char *, BUS_FILEINFO *);
int buGetFileSize(int, char *);
int buLoadFile(int, char *, void *, int);
int buSaveFile(int, char *, void *, int, BUS_TIME *, int);
int buAnalyzeBackupFileImage(BUS_BACKUPFILEHEADER *, void *);
void FUN_0c03332c(char *s, int width, int mode, unsigned int value);

int CompBackupBuffer(void)
{
    if (memcmp(&D_0c28be0c, &D_0c291444, sizeof(SYSFILE)))
        return 1;
    return 0;
}

/* Checksum: mode 0 writes it, any other mode compares it. The loop adds the first word every time, as the original does. */
int FUN_0c031b94(int mode, void *data, int n, int *sum)
{
    int s = 0x1601D;

    while (n--)
        s += *(int *)data;
    if (mode == 0) {
        *sum = s;
        return 1;
    } else {
        if (*sum == s)
            return 1;
        return 0;
    }
}

/* Run lengths of words, in place: mode >= 0 packs, mode < 0 unpacks. */
int FUN_0c031bbc(int mode, int buf, int cap, int size)
{
    int *p = (int *)buf;
    int *src = (int *)buf;
    int *tmp = 0;
    int *head;
    int n, m, i, sh, v, end;
    unsigned int c;

    cap >>= 2;
    if (size & 3)
        n = (size >> 2) + 1;
    else
        n = size >> 2;
    p += n;
    if (mode >= 0)
        m = (int)(n * 1.25f) & -16;
    else
        m = n;
    if (cap < m) {
        tmp = nlMalloc(m * 4);
        if (tmp == 0)
            return -1;
        src = tmp;
        src += m;
    } else
        src += cap;
    i = n;
    while (i--)
        *--src = *--p;
    if (mode >= 0) {
        while (n > 0) {
            head = p++;
            *head = 0;
            for (sh = 0; sh < 32; sh = sh + 8) {
                v = *src++;
                c = 0;
                if (--n > 0) {
                    while (v == *src) {
                        src++;
                        if (++c >= 255)
                            break;
                        if (--n <= 0)
                            break;
                    }
                }
                *head |= (unsigned char)c << sh;
                *p++ = v;
            }
        }
    } else {
        end = (int)((int *)buf + cap);
        while (n > 0) {
            head = src++;
            for (sh = 0; sh < 32; sh = sh + 8) {
                c = (unsigned char)(*(unsigned int *)head >> sh);
                do {
                    *p++ = *src;
                } while (c--);
                src++;
            }
            n -= 5;
            if ((int)p > end)
                break;
        }
    }
    if (tmp)
        nlFree(tmp);
    return (int)p - buf;
}

/* Two-bit codes for the bytes 00, 80 and FF, in place: mode >= 0 packs, mode < 0 unpacks. */
int FUN_0c031d0c(int mode, int buf, int cap, int size)
{
    unsigned char *tmp = 0;
    unsigned char *src = (unsigned char *)buf;
    unsigned char *p = (unsigned char *)buf + size;
    unsigned char *head;
    int m, i, sh, k, end;
    unsigned char c;
    unsigned char next;

    if (mode >= 0)
        m = (int)(size * 1.25f) & -16;
    else
        m = size;
    if (cap < m) {
        tmp = nlMalloc(m);
        if (tmp == 0)
            return -1;
        src = tmp;
        src += m;
    } else
        src += cap;
    i = size;
    while (i--)
        *--src = *--p;
    if (mode >= 0) {
        c = *src++;
        while (head = p++, size > 0) {
            *head = 0;
            for (sh = 0; sh < 8; sh += 2) {
                next = *src++;
                if (c == 0)
                    k = 1;
                else {
                    k = c;
                    if (k == 128)
                        k = 2;
                    else if (k == 255)
                        k = 3;
                    else
                        k = 0;
                }
                if (k)
                    *head |= k << sh;
                else
                    *p++ = c;
                c = next;
                if (--size <= 0)
                    break;
            }
        }
    } else {
        end = (int)((int *)buf + cap);
        while (size > 0) {
            c = *src++;
            size--;
            if (size <= 0)
                break;
            for (sh = 0; sh < 8; sh += 2) {
                k = ((3 << sh) & c) >> sh;
                if (k == 0) {
                    *p++ = *src++;
                    if (--size <= 0)
                        break;
                } else {
                    if (k == 1)
                        *p++ = 0;
                    else if (k == 2)
                        *p++ = 128;
                    else if (k == 3)
                        *p++ = 255;
                }
                if ((int)p > end)
                    break;
            }
        }
    }
    if (tmp)
        nlFree(tmp);
    return (int)p - buf;
}

int FUN_0c031e86(int mode, char *buf, int cap, int size)
{
    int n;

    if (mode >= 0) {
        n = FUN_0c031bbc(mode, (int)buf, cap, size);
        if (n > 0)
            n = FUN_0c031d0c(mode, (int)buf, cap, n);
    } else {
        n = FUN_0c031d0c(mode, (int)buf, cap, size);
        if (n > 0)
            n = FUN_0c031bbc(mode, (int)buf, cap, n);
    }
    return n;
}

/* six bytes as twelve hexadecimal digits */
void FUN_0c031ede(char *dst, unsigned char *src)
{
    int i;
    unsigned int h;
    unsigned char c;

    for (i = 0; i < 6; i++) {
        c = *src++;
        h = (c >> 4) & 15;
        if (h < 10)
            *dst++ = h + '0';
        else
            *dst++ = h + ('A' - 10);
        h = c & 15;
        if (h < 10)
            *dst++ = h + '0';
        else
            *dst++ = h + ('A' - 10);
    }
}

void FUN_0c031f1c(char *dst, unsigned int value, int sign)
{
    if (sign >= 0)
        *dst = '+';
    else
        *dst = '-';
    FUN_0c03332c(dst + 1, 16, 3, value);
}

/* "$123456.78" */
void FUN_0c031f50(char *dst, unsigned int value)
{
    dst[0] = '$';
    FUN_0c03332c(dst + 1, 6, 1, value / 100);
    dst[7] = '.';
    FUN_0c03332c(dst + 8, 2, 3, value % 100);
}

/* "123456.78m" */
void FUN_0c031f94(char *dst, unsigned int value)
{
    FUN_0c03332c(dst, 6, 1, value / 100);
    dst[6] = '.';
    FUN_0c03332c(dst + 7, 2, 3, value % 100);
    dst[9] = 'm';
}

/* "123456.78yd" */
void FUN_0c031fd8(char *dst, unsigned int value)
{
    FUN_0c03332c(dst, 6, 1, value / 100);
    dst[6] = '.';
    FUN_0c03332c(dst + 7, 2, 3, value % 100);
    dst[9] = 'y';
    dst[10] = 'd';
}

/* a time as 123'45"67 */
void FUN_0c032026(char *dst, unsigned int time)
{
    FUN_0c03332c(dst, 3, 1, time / 10000);
    dst[3] = '\'';
    FUN_0c03332c(dst + 4, 2, 3, time / 100 % 100);
    dst[6] = '"';
    FUN_0c03332c(dst + 7, 2, 3, time % 100);
}

/* Load a file, at most nblock blocks if that is not 0; read its header and its time where wanted. */
int FUN_0c03209c(int drive, char *name, BUS_BACKUPFILEHEADER *head, void *buf, int nblock, BUS_TIME *time)
{
    BUS_FILEINFO file;
    unsigned int err;
    int cut;

    err = 0;
    cut = 0;
    if (nblock) {
        err = buGetFileSize(drive, name);
        if (nblock < (int)err) {
            err = nblock;
            cut = 1;
        }
    }
    err = buLoadFile(drive, name, buf, err);
    if (err)
        return err;
    do {
        if (buIsReady(drive) == 0)
            break;
    } while (buStat(drive) == -1);
    err = buGetLastError(drive);
    if (err)
        return err;
    if (head && !cut) {
        err = buAnalyzeBackupFileImage(head, buf);
        if (err)
            return err;
    }
    if (time) {
        err = buGetFileInfo(drive, name, &file);
        if (err == 0)
            memcpy(time, &file.time, 8);
    }
    return err;
}

/* load the save data */
int FUN_0c032150(int drive)
{
    BUS_BACKUPFILEHEADER head;
    int err, n;

    n = buGetFileSize(drive, D_0c0b3a90);
    err = n;
    if (n != 20)
        return 0xFFFF0000;
    err = FUN_0c03209c(drive, D_0c0b3a90, &head, D_0c28ec44, 20, &D_0c28ec3c);
    if (err == 0) {
        if (memcmp((char *)head.save_data + 0x106C, D_0c0b36f8, 10)
            || FUN_0c031b94(1, (char *)head.save_data + 0x106C, 0xF38, (int *)((char *)head.save_data + 0x1FA4)) != 1)
            err = 0xFFFF0000;
        else {
            memcpy(&D_0c291444, head.save_data, sizeof(SYSFILE));
            ((char *)D_0c291444.data)[0x2F] = 1;
            D_0c28be0c = D_0c291444;
        }
    }
    return err;
}

/* Load the contents of a file to dst, and unpack them from offset on if packed is 1. */
int FUN_0c032210(int drive, char *name, char *dst, int cap, int nblock, int packed, int offset)
{
    BUS_BACKUPFILEHEADER head;
    char *buf, *data;
    int size, err;

    size = buGetFileSize(drive, name);
    if (nblock) {
        if (nblock > size)
            nblock = 0;
        else
            size = nblock;
    }
    size *= 512;
    if (cap >= size) {
        buf = dst;
        size = cap;
    } else {
        buf = nlMalloc(size);
        if (buf == 0)
            return -1;
    }
    err = FUN_0c03209c(drive, name, &head, buf, nblock, 0);
    if (err == 0) {
        if (nblock == 0) {
            data = head.save_data;
            nblock = head.save_size;
        } else {
            data = buf + 640;
            if (cap >= size)
                nblock = size - 640;
            else
                nblock = cap;
        }
        memcpy(buf, data, nblock);
        if (packed == 1)
            FUN_0c031e86(-1, (char *)((int)buf + offset), size - offset, nblock - offset);
        if (buf != dst)
            memcpy(dst, buf, nblock);
    }
    if (buf != dst)
        nlFree(buf);
    return err;
}

/* load a replay, or only its head if nblock is not 0 */
int FUN_0c03232a(int drive, char *name, PLAYHEAD *dst, int nblock)
{
    PLAYHEAD *p;
    int cap, packed, err;

    if (nblock) {
        p = dst;
        cap = sizeof(PLAYHEAD);
        packed = 0;
    } else {
        p = D_0c2aa6fc;
        cap = D_0c2aa700;
        packed = 1;
    }
    err = FUN_0c032210(drive, name, (char *)p, cap, nblock, packed, sizeof(PLAYHEAD));
    if (err == 0) {
        if (memcmp((char *)p + 688, D_0c0b36f8, 10) || FUN_0c031b94(1, (char *)p + 688, 76, &p->sum) != 1)
            err = 0xFFFF0000;
        else
            memcpy(dst, p, sizeof(PLAYHEAD));
    }
    return err;
}

int FUN_0c0323d0(int drive, char *name, void *dst, int nblock)
{
    int err;

    err = FUN_0c032210(drive, name, (char *)D_0c318000, 0x10000, nblock, 0, 0);
    if (err == 0) {
        if (memcmp(D_0c3182b0, D_0c0b36f8, 10) || FUN_0c031b94(1, D_0c3182b0, 1148, &D_0c31872c) != 1)
            err = 0xFFFF0000;
        else {
            memcpy(dst, D_0c318000, 1840);
            memcpy(D_0c11a930, D_0c318730, 6000);
        }
    }
    return err;
}

/* Save a file; it must have nblock blocks if that is not 0. */
int FUN_0c032436(int drive, char *name, BUS_BACKUPFILEHEADER *head, int nblock, BUS_TIME *savetime)
{
    BUS_TIME time;
    SYS_RTC_DATE date;
    int n, err;
    void *buf;

    n = buCalcBackupFileSize(head->icon_num, head->visual_type, head->save_size);
    if (nblock && n != nblock)
        return 0xFFFF0000;
    buf = nlMalloc(n * 512);
    if (buf == 0)
        return 0xFFFF0000;
    err = buMakeBackupFileImage(buf, head);
    if (err <= 0) {
        nlFree(buf);
        return 0xFFFF0000;
    }
    syRtcGetDate(&date);
    time = *(BUS_TIME *)&date;
    err = buSaveFile(drive, name, buf, err, &time, 0x80000010);
    if (err) {
        nlFree(buf);
        return err;
    }
    do {
        if (buIsReady(drive) == 0)
            break;
    } while (buStat(drive) == -1);
    nlFree(buf);
    err = buGetLastError(drive);
    if (err == 0) {
        if (savetime)
            memcpy(savetime, &time, 8);
    }
    return err;
}

/* Write the file with the rankings and the settings. */
int FUN_0c03256c(int drive)
{
    BUS_BACKUPFILEHEADER head;
    SYS_RTC_DATE date;
    RECORDS *rec;
    RECORD *q, *r;              /* the best of each pair */
    ROW *row;
    PAGE *page;
    char *s;
    int i;

    s = D_0c28be0c.head + 20;
    memcpy(s, D_0c12837c, 8);
    FUN_0c031ede(s + 8, D_0c128384);
    s = D_0c28be0c.head + 210;
    syRtcGetDate(&date);
    FUN_0c03332c(s, 4, 3, date.t.year);
    FUN_0c03332c(s + 4, 2, 3, date.t.month);
    FUN_0c03332c(s + 6, 2, 3, date.t.day);
    FUN_0c03332c(s + 8, 2, 3, date.t.hour);
    FUN_0c03332c(s + 10, 2, 3, date.t.minute);
    FUN_0c03332c(s + 12, 2, 3, date.t.second);
    rec = &D_0c28cea8;
    row = &D_0c28be0c.row[0][0];
    for (q = rec->best[0]; q < rec->best[0] + 8; row++, q = &q[2]) {
        r = q;
        if (r->score != -1) {
            FUN_0c031f1c(row->money, r->score, -1);
            FUN_0c031f50(row->result, r->score);
            row->result[10] = ' ';
            row->slash = '/';
            memcpy(row->driver, D_0c1291b8[r->driver % 8], 8);
            page = (PAGE *)row + (r->driver / 8 + 1);
            memcpy(page, row, sizeof(ROW));
        }
    }
    row = &D_0c28be0c.row[0][4];
    for (q = rec->second[0]; q < rec->second[0] + 8; row++, q = &q[2]) {
        r = q;
        if (r->score != -1) {
            FUN_0c031f1c(row->money, r->score, -1);
            FUN_0c031f50(row->result, r->score);
            row->result[10] = ' ';
            row->slash = '/';
            memcpy(row->driver, D_0c1291b8[r->driver % 8], 8);
            page = (PAGE *)row + (r->driver / 8 + 1);
            memcpy(page, row, sizeof(ROW));
        }
    }
    row = &D_0c28be0c.row[0][8];
    for (i = 0; i < 16; row++, i++) {
        r = &rec->mini[i];
        if (r->score != -1) {
            if (i == 0 || i == 3) {
                FUN_0c031f1c(row->money, r->score, -1);
                FUN_0c031f94(row->result, r->score);
                row->result[10] = ' ';
            } else if (i == 1) {
                FUN_0c031f1c(row->money, r->score, -1);
                FUN_0c031fd8(row->result, r->score);
            } else {
                FUN_0c031f1c(row->money, r->score, 1);
                FUN_0c032026(row->result, r->score);
                row->result[9] = ' ';
                row->result[10] = ' ';
            }
            row->slash = '/';
            memcpy(row->driver, D_0c1291b8[r->driver % 8], 8);
            page = (PAGE *)row + (r->driver / 8 + 1);
            memcpy(page, row, sizeof(ROW));
        }
    }
    FUN_0c031b94(0, D_0c28ce78, 3896, &D_0c28ddb0);
    D_0c291444 = D_0c28be0c;
    memset(&head, 0, sizeof(head));
    FUN_0c0800c8(head.vms_comment, D_0c128390);
    FUN_0c0800c8(head.btr_comment, D_0c1283a0);
    memcpy(head.game_name, D_0c1283ba, 16);
    head.icon_palette = D_0c1284c5;
    head.icon_data = D_0c1284e5;
    head.icon_num = 3;
    head.icon_speed = 4;
    head.visual_data = 0;
    head.visual_type = 0;
    head.save_data = &D_0c291444;
    head.save_size = sizeof(SYSFILE);
    return FUN_0c032436(drive, D_0c0b3a90, &head, 20, &D_0c28ec3c);
}

/* How many blocks a file takes; packed: with everything behind the first skip bytes packed. */
int FUN_0c0328d8(int icons, int visual, int data, int max, int size, int packed, int skip)
{
    int ret = 0;
    int n;

    if (packed == 0) {
        ret = buCalcBackupFileSize(icons, visual, size);
    } else {
        n = FUN_0c031e86(1, (char *)(data + skip), max - skip, size - skip);
        if (n > 0) {
            ret = buCalcBackupFileSize(icons, visual, skip + n);
            FUN_0c031e86(-1, (char *)(data + skip), max - skip, n);
        }
    }
    return ret;
}

/* Write a file; packed: pack everything behind the first skip bytes while it is written. */
int FUN_0c032942(int drive, char *name, BUS_BACKUPFILEHEADER *head, int packed, int skip)
{
    int size = head->save_size;
    int n, ret;

    if (packed == 1) {
        n = FUN_0c031e86(1, (char *)head->save_data + skip, 0, head->save_size - skip);
        if (n <= 0) return -1;
        head->save_size = n + skip;
    }
    ret = FUN_0c032436(drive, name, head, 0, 0);
    if (packed == 1) FUN_0c031e86(-1, (char *)head->save_data + skip, size - skip, head->save_size - skip);
    return ret;
}

/* Write any data as the temporary file. */
int FUN_0c0329ba(int drive, char *name, void *data, int size, int packed, int skip)
{
    BUS_BACKUPFILEHEADER head;

    memset(&head, 0, sizeof(head));
    FUN_0c0800c8(head.vms_comment, D_0c0b3aa0);
    FUN_0c0800c8(head.btr_comment, D_0c0b3ab0);
    memcpy(head.game_name, D_0c1283ba, 16);
    head.icon_palette = D_0c128f25;
    head.icon_data = D_0c128f45;
    head.icon_num = 1;
    head.icon_speed = 1;
    head.visual_data = 0;
    head.visual_type = 0;
    head.save_data = data;
    head.save_size = size;
    return FUN_0c032942(drive, name, &head, packed, skip);
}

/* Write a replay: fill in its page of text, pack the recording behind it, and unpack it again afterwards. */
int FUN_0c032a60(int drive, char *name, int size)
{
    BUS_BACKUPFILEHEADER head;
    SYS_RTC_DATE date;
    PLAYHEAD *p = &D_0c2aa3fc;
    PAPER *t = &p->paper;
    char *s;
    int kind;
    char *src;
    int n, ret;

    s = t->serial;
    memcpy(s, D_0c12837c, 8);
    FUN_0c031ede(s + 8, D_0c128384);
    s = t->date;
    syRtcGetDate(&date);
    FUN_0c03332c(s, 4, 3, date.t.year);
    FUN_0c03332c(s + 4, 2, 3, date.t.month);
    FUN_0c03332c(s + 6, 2, 3, date.t.day);
    FUN_0c03332c(s + 8, 2, 3, date.t.hour);
    FUN_0c03332c(s + 10, 2, 3, date.t.minute);
    FUN_0c03332c(s + 12, 2, 3, date.t.second);
    s = t->place1;
    memcpy(s, D_0c1291d8[p->driver / 8], 11);
    memcpy(s + 11, D_0c1291b8[p->driver % 8], 8);
    s = t->driver1;
    memset(s, '@', 30);
    if (p->mode < 2) {
        FUN_0c03332c(s, 6, 1, FUN_0c07ffac(p->score));
        if (p->score < 0) {
            while (*s++ == ' ')
                ;
            s -= 2;
            *s = '-';
        }
    } else {
        kind = p->mode - 2;
        if (kind == 0 || kind == 3) FUN_0c031f94(s, p->time);
        else if (kind == 1) FUN_0c031fd8(s, p->time);
        else FUN_0c032026(s, p->time);
    }
    s = t->mode2;
    memcpy(s, D_0c129148[p->mode], 20);
    s = t->place2;
    memcpy(s, D_0c1291ac[p->driver / 8], 8);
    s = t->driver2;
    memcpy(s, D_0c1291b8[p->driver % 8], 8);
    s = t->row.money;
    s[0] = '-';
    FUN_0c03332c(s + 8, 1, 3, date.t.year % 10);
    FUN_0c03332c(s + 9, 2, 3, date.t.month);
    FUN_0c03332c(s + 11, 2, 3, date.t.day);
    FUN_0c03332c(s + 13, 2, 3, date.t.hour);
    FUN_0c03332c(s + 15, 2, 3, date.t.minute);
    src = (char *)D_0c2aa6fc + 768;
    n = FUN_0c031e86(1, src, D_0c2aa700 - 768, size - 768);
    if (n <= 0) return -1;
    t->size = n + 80;
    *D_0c2aa6fc = *p;
    FUN_0c031b94(0, (int *)((char *)D_0c2aa6fc + 688), 76, (int *)((char *)D_0c2aa6fc + 764));
    memset(&head, 0, sizeof(head));
    FUN_0c0800c8(head.vms_comment, D_0c1283d7);
    FUN_0c0800c8(head.btr_comment, D_0c1283e2);
    memcpy(head.game_name, D_0c1283fc, 16);
    head.icon_palette = D_0c128ae5;
    head.icon_data = D_0c128b05;
    head.icon_num = 1;
    head.icon_speed = 1;
    head.visual_data = 0;
    head.visual_type = 0;
    head.save_data = D_0c2aa6fc;
    head.save_size = n + 768;
    ret = FUN_0c032942(drive, name, &head, 0, 0);
    n = FUN_0c031e86(-1, (char *)D_0c2aa6fc + 768, D_0c2aa700 - 768, n);
    if (n <= 0) return -1;
    return ret;
}

/* Write one of the two files of the customer mode. */
int FUN_0c032dd4(int drive, char *name, int size)
{
    BUS_BACKUPFILEHEADER head;
    SYS_RTC_DATE date;
    int no;
    PAPER *p;
    CUSTFILE *e, *out;
    int ret;
    RECORD *r;
    char *s;

    if (memcmp(name, D_0c0b3ac8, 13) == 0) no = 0;
    else if (memcmp(name, D_0c0b3ad8, 13) == 0) no = 1;
    e = &D_0c28e4e4;
    if (no == 0) {
        p = &D_0c28ddb4.paper;
        r = &D_0c28ddb4.rec;
    } else {
        r = &e->rec;
        p = &e->paper;
    }
    s = p->serial;
    memcpy(s, D_0c12837c, 8);
    FUN_0c031ede(s + 8, D_0c128384);
    if (r->score != -1) {
        s = p->date;
        syRtcGetDate(&date);
        FUN_0c03332c(s, 4, 3, date.t.year);
        FUN_0c03332c(s + 4, 2, 3, date.t.month);
        FUN_0c03332c(s + 6, 2, 3, date.t.day);
        FUN_0c03332c(s + 8, 2, 3, date.t.hour);
        FUN_0c03332c(s + 10, 2, 3, date.t.minute);
        FUN_0c03332c(s + 12, 2, 3, date.t.second);
        s = p->money1;
        FUN_0c03332c(s + 1, 19, 3, r->score);
        s = p->money2;
        FUN_0c03332c(s + 1, 19, 3, r->score);
        s = p->mode1;
        memcpy(s, D_0c129148[no], 20);
        s = p->place1;
        memcpy(s, D_0c1291ac[r->driver / 8], 8);
        s = p->driver1;
        memcpy(s, D_0c1291b8[r->driver % 8], 8);
        s = p->mode2;
        memcpy(s, D_0c129148[no], 20);
        s = p->place2;
        memcpy(s, D_0c1291ac[r->driver / 8], 8);
        s = p->driver2;
        memcpy(s, D_0c1291b8[r->driver % 8], 8);
        s = p->row.money;
        if (r->score != -1) {
            FUN_0c031f1c(s, r->score, -1);
            FUN_0c031f50(s + 17, r->score);
        }
    }
    memset(&head, 0, sizeof(head));
    out = D_0c318000;
    if (no == 0) {
        *out = D_0c28ddb4;
        memcpy(D_0c318730, D_0c11a930, 6000);
        FUN_0c0800c8(head.vms_comment, D_0c12840c);
        FUN_0c0800c8(head.btr_comment, D_0c12842a);
        memcpy(head.game_name, D_0c128468, 16);
    } else {
        D_0c318000[0] = *e;
        memcpy(D_0c318730, D_0c11a930, 6000);
        FUN_0c0800c8(head.vms_comment, D_0c12841b);
        FUN_0c0800c8(head.btr_comment, D_0c128449);
        memcpy(head.game_name, D_0c128478, 16);
    }
    FUN_0c031b94(0, D_0c3182b0, 1148, &D_0c31872c);
    head.icon_palette = D_0c128d05;
    head.icon_data = D_0c128d25;
    head.icon_num = 1;
    head.icon_speed = 1;
    head.visual_data = 0;
    head.visual_type = 0;
    head.save_data = out;
    head.save_size = size;
    if (no == 0) ret = FUN_0c032942(drive, D_0c0b3ac8, &head, 0, 0);
    else ret = FUN_0c032942(drive, D_0c0b3ad8, &head, 0, 0);
    return ret;
}

/* Write the file that unlocks everything. */
int FUN_0c033128(int drive, char *name)
{
    BUS_BACKUPFILEHEADER head;
    CLEARDATA *p = &D_0c28ec14;
    BUS_TIME time;

    memcpy(p, D_0c0b36f8, 32);
    p->i20 = 63;
    p->i24 = 0xffff;
    memset(&head, 0, sizeof(head));
    FUN_0c0800c8(head.vms_comment, D_0c128488);
    FUN_0c0800c8(head.btr_comment, D_0c128499);
    memcpy(head.game_name, D_0c1284b5, 16);
    head.icon_palette = D_0c1284c5;
    head.icon_data = D_0c1284e5;
    head.icon_num = 1;
    head.icon_speed = 1;
    head.visual_data = 0;
    head.visual_type = 0;
    head.save_data = &D_0c28ec14;
    head.save_size = sizeof(CLEARDATA);
    return FUN_0c032942(drive, name, &head, 0, 0);
}

/* Delete a file and wait until that is done. */
int FUN_0c0331b8(int drive, char *name)
{
    int err = buDeleteFile(drive, name);

    if (err == 0) {
        for (;;) {
            if (buIsReady(drive) == 0) break;
            if (buStat(drive) != -1) break;
        }
        err = buGetLastError(drive);
    }
    return err;
}

int FUN_0c0331f4(int drive, char *name, void *data, int size)
{
    BUS_BACKUPFILEHEADER head;
    int nblock, n, err;
    void *buf;

    memset(&head, 0, sizeof(head));
    FUN_0c0800c8(head.vms_comment, D_0c0b3ae8);
    FUN_0c0800c8(head.btr_comment, D_0c0b3af8);
    memcpy(head.game_name, D_0c1283ba, 16);
    head.icon_palette = D_0c1284c5;
    head.icon_data = D_0c1284e5;
    head.icon_num = 3;
    head.icon_speed = 2;
    head.visual_data = 0;
    head.visual_type = 0;
    head.save_data = data;
    head.save_size = size;
    nblock = buCalcBackupFileSize(head.icon_num, head.visual_type, head.save_size);
    buf = nlMalloc(nblock * 512);
    if (buf == 0)
        return -1;
    n = buMakeBackupFileImage(buf, &head);
    if (n <= 0) {
        nlFree(buf);
        return -1;
    }
    err = BupSave(drive, name, buf, n);
    if (err != 0) {
        nlFree(buf);
        return -1;
    }
    for (;;) {
        if (buStat(drive) != -1) {
            nlFree(buf);
            return 0;
        }
    }
}
