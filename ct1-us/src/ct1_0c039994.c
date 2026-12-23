/* @unit 0C039994-0C03A490 @data 0C09CD50-0C09D104 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C039994-0C03A490: save data and memory card. It follows the backup sample of Sega's Shinobi library. */

typedef struct { unsigned short year; unsigned char month, day, hour, minute, second, dayofweek; } BUS_TIME;
typedef struct { BUS_TIME t; int pad; } SYS_RTC_DATE;               /* 12 bytes */
typedef struct { int w[14]; } BUS_DISKINFO;
typedef struct {
    unsigned short Ready, IsFormat;
    int LastError;
    int ProgressCount, ProgressMax;
    int Operation;
    BUS_DISKINFO DiskInfo;
} BACKUPINFO;                                                       /* 76 bytes */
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
typedef struct {
    char comment[16];
    int mono_offset, color_offset;
    char reserved[8];
    char mono[128], palette[32], color[512];
} ICONFILE;                                                         /* ICONDATA_VMS */

typedef struct { char b[15]; } SAVEHEAD;
typedef struct { char mark[4]; int used; char data[0x780]; } SAVESLOT;
typedef struct { int w[240]; } RANKTABLE;
typedef struct {
    SAVEHEAD head;
    SAVESLOT slot[4];
    RANKTABLE rank[2];
} SAVEDATA;                                                         /* 25B0 bytes */

extern BACKUPINFO D_0c28fb58[8];
extern char D_0c28fdb8[];           /* work area of the backup library */
extern SAVEDATA D_0c2881f0;         /* the save data in use */
extern SAVEDATA D_0c28d5a8;         /* copy of what is on the card */
extern BUS_TIME D_0c28a7a0;         /* time of the last save */
extern char D_0c28a7a8[];           /* load buffer */
extern SAVEHEAD D_0c09c5c0;         /* defaults */
extern RANKTABLE D_0c09c5d0, D_0c09c990;
extern char D_0c09d104[];           /* "ICONDATA_VMS", the last string of this file. It stays outside the @data range: fill.py pads the end
                                       of the range with 00, the game has EE there. */
extern char D_0c0eda30[], D_0c0eda40[], D_0c0eda4b[], D_0c0eda5b[], D_0c0eda7b[];
extern char D_0c0ee07b[], D_0c0ee0fb[], D_0c0ee11b[];

void *memset(void *, int, int);
void *memmove(void *, void *, int);
int memcmp(void *, void *, int);
char *strcpy(char *, char *);
int syRtcGetDate(SYS_RTC_DATE *);
void syRtcDateToCount(SYS_RTC_DATE *, int *);
int buInit(int, int, void *, void (*)(void));
int buExit(void);
int buStat(int);
int buGetLastError(int);
int buGetDiskInfo(int, BUS_DISKINFO *);
int buGetFileInfo(int, char *, BUS_FILEINFO *);
int buGetFileSize(int, char *);
int buLoadFile(int, char *, void *, int);
int buDeleteFile(int, char *);
int buSaveFile(int, char *, void *, int, BUS_TIME *, int);
void buSetCompleteCallback(int (*)(int, int, int, int));
void buSetProgressCallback(int (*)(int, int, int, int));
int buAnalyzeBackupFileImage(BUS_BACKUPFILEHEADER *, void *);
int buMakeBackupFileImage(void *, BUS_BACKUPFILEHEADER *);
int buCalcBackupFileSize(int, int, int);
void *nlMalloc(int);
void nlFree(void *);
void nlLocate(int, int);
void nlPrintf(char *, ...);
void CheckSetDrive(int, int);

void __init_dteapi_cc_f(void);
int BupCompleteCallback(int drive, int op, int stat, int param);
int BupProgressCallback(int drive, int op, int count, int max);
void saveBufferInit(SAVESLOT *slot);

void BupInit(void)
{
    int i;

    memset(D_0c28fb58, 0, sizeof(D_0c28fb58));
    buInit(15, 255, D_0c28fdb8, __init_dteapi_cc_f);
    D_0c2881f0.head = D_0c09c5c0;
    for (i = 0; i < 4; i++)
        saveBufferInit(&D_0c2881f0.slot[i]);
    D_0c2881f0.rank[0] = D_0c09c5d0;
    D_0c2881f0.rank[1] = D_0c09c990;
    D_0c28d5a8 = D_0c2881f0;
    memset(&D_0c28a7a0, 0, 8);
}

void vmuExit(void)
{
    while (buExit() != 0)
        ;
}

BACKUPINFO *BupGetInfo(int drive)
{
    return &D_0c28fb58[drive];
}

int BupLoad(int drive, char *name, void *buf)
{
    return buLoadFile(drive, name, buf, 0);
}

int BupSave(int drive, char *name, void *buf, int nblock)
{
    BUS_TIME time;
    SYS_RTC_DATE date;

    syRtcGetDate(&date);
    time = *(BUS_TIME *)&date;
    return buSaveFile(drive, name, buf, nblock, &time, 0x80000000);
}

int BupDelete(int drive, char *name)
{
    return buDeleteFile(drive, name);
}

char *BupGetErrorString(int err)
{
    switch (err) {
        case 0: return "OK\0";
        case -1: return "BUSY\0";
        case -256: return "INVALID PARAMETER\0";
        case -127: return "ILLEGAL DISK\0";
        case -125: return "UNKNOWN DISK\0";
        case -255: return "NO DISK\0";
        case -253: return "UNFORMAT\0";
        case -252: return "DISK FULL\0";
        case -251: return "FILE NOT FOUND\0";
        case -250: return "FILE EXIST\0";
        case -249: return "CANNOT OPEN\0";
        case -248: return "CANNOT CREATE\0";
        case -247: return "EXECUTABLE FILE EXIST\0";
        case -246: return "CANNOT DELETE\0";
        case -245: return "ACCESS DENIED\0";
        case -240: return "VERIFY ERROR\0";
        case -192: return "WRITE ERROR\0";
        case -191: return "FILE BROKEN\0";
        case -224: return "BUPFILE CRC\0";
        case -223: return "BUPFILE ILLEGAL\0";
        case (int)0xFFFF0000: return "GENERIC ERROR\0";
        default: return "UNKNOWN ERROR\0";
    }
}

char *BupGetOperationString(int op)
{
    switch (op) {
        case 0: return "NOP\0";
        case 1: return "MOUNTED\0";
        case 2: return "UNMOUNTED\0";
        case 3: return "FORMATDISK\0";
        case 4: return "CLOSEFILE\0";
        case 5: return "READFILE\0";
        case 6: return "WRITEFILE\0";
        case 7: return "DELETEFILE\0";
        case 8: return "RENAMEFILE\0";
        case 9: return "DEFRAGDISK\0";
        case 10: return "SETFILEATTR\0";
        case 11: return "LOADFILE\0";
        case 12: return "SAVEFILE\0";
        case 13: return "SAVEEXECFILE\0";
        case 14: return "LOADFILEEX\0";
        case 15: return "READIMAGE\0";
        case 16: return "WRITEIMAGE\0";
        case 17: return "DELETEFILEEX\0";
        case 18: return "CONNECT\0";
        case 19: return "REMOVE\0";
        case 20: return "REWRITEEXECFILE\0";
        default: return "UNKNOWN OPERATION\0";
    }
}

void __init_dteapi_cc_f(void)
{
    buSetCompleteCallback(BupCompleteCallback);
    buSetProgressCallback(BupProgressCallback);
}

int BupCompleteCallback(int drive, int op, int stat, int param)
{
    BACKUPINFO *info = &D_0c28fb58[drive];
    int ret;

    switch (op) {
        case 1:                     /* connected */
            if (stat == 0) {
                info->Ready = 1;
                ret = buGetDiskInfo(drive, &info->DiskInfo);
                if (ret == 0)
                    info->IsFormat = 1;
                info->LastError = 0;
            }
            break;
        case 2:                     /* removed */
            info->Ready = 0;
            info->IsFormat = 0;
            info->ProgressCount = 0;
            info->ProgressMax = 0;
            info->Operation = 0;
            memset(&info->DiskInfo, 0, sizeof(BUS_DISKINFO));
            break;
        default:
            info->LastError = stat;
            buGetDiskInfo(drive, &info->DiskInfo);
            break;
    }
    info->Operation = 0;
    switch (op) {
        case 2:
            CheckSetDrive(drive, op);
            break;
    }
    return 0;
}

int BupProgressCallback(int drive, int op, int count, int max)
{
    BACKUPINFO *info = &D_0c28fb58[drive];

    info->ProgressCount = count;
    info->ProgressMax = max;
    info->Operation = op;
    if (op == 1)
        CheckSetDrive(drive, op);
    return 0;
}

void DispBackupHeadInfo(int x, int y, void *image)
{
    BUS_BACKUPFILEHEADER head;
    int err;

    err = buAnalyzeBackupFileImage(&head, image);
    nlLocate(x, y);
    nlPrintf("MEMORY CARD HEAD ...%d", err);
    if (err == 0) {
        nlLocate(x, y + 1);
        nlPrintf(" VMS_COMMENT :%s\n", head.vms_comment);
        nlPrintf(" BTR_COMMENT :%s\n", head.btr_comment);
        nlPrintf(" GAME_NAME   :%s\n", head.game_name);
        nlPrintf("*ICON_PALETTE:%x\n", head.icon_palette);
        nlPrintf("*ICON_DATA   :%x\n", head.icon_data);
        nlPrintf(" ICON_NUM    :%d\n", head.icon_num);
        nlPrintf(" ICON_SPEED  :%d\n", head.icon_speed);
        nlPrintf("*VISUAL_DATA :%x\n", head.visual_data);
        nlPrintf(" VISUAL_TYPE :%d\n", head.visual_type);
        nlPrintf(" RESERVED    :%d\n", head.reserved);
        nlPrintf("*SAVE_DATA   :%x\n", head.save_data);
        nlPrintf(" SAVE_SIZE   :%d\n", head.save_size);
    }
}

void saveBufferInit(SAVESLOT *slot)
{
    memmove(slot->mark, "---", 4);
    slot->used = 0;
    memset(slot->data, -1, sizeof(slot->data));
}

int rtcGetSeconds(void)
{
    SYS_RTC_DATE date;
    int count;

    syRtcGetDate(&date);
    syRtcDateToCount(&date, &count);
    return count;
}

void CopyBackupBuffer(void)
{
    D_0c28d5a8 = D_0c2881f0;
}

int CompBackupBuffer(void)
{
    if (memcmp(&D_0c2881f0, &D_0c28d5a8, sizeof(SAVEDATA)))
        return 1;
    return 0;
}

int LoadBackupData(int drive)
{
    BUS_BACKUPFILEHEADER head;
    BUS_FILEINFO file;
    int err, n;

    n = buGetFileSize(drive, "CRAZYTAXI_DC");
    err = n;
    if (n != 23)
        return 0xFFFF0000;
    err = buLoadFile(drive, "CRAZYTAXI_DC", D_0c28a7a8, err);
    if (err == 0) {
        while (buStat(drive) == -1)
            ;
        err = buGetLastError(drive);
        if (err == 0) {
            err = buAnalyzeBackupFileImage(&head, D_0c28a7a8);
            if (err == 0) {
                memmove(&D_0c28d5a8, head.save_data, sizeof(SAVEDATA));
                D_0c2881f0 = D_0c28d5a8;
                err = buGetFileInfo(drive, "CRAZYTAXI_DC", &file);
                if (err == 0)
                    memmove(&D_0c28a7a0, &file.time, 8);
            }
        }
    }
    return err;
}

int SaveBackupData(int drive)
{
    BUS_BACKUPFILEHEADER head;
    BUS_TIME time;
    SYS_RTC_DATE date;
    int size, nblock;
    void *buf;

    memset(&head, 0, sizeof(head));
    strcpy(head.vms_comment, D_0c0eda30);
    strcpy(head.btr_comment, D_0c0eda40);
    memmove(head.game_name, D_0c0eda4b, 16);
    head.icon_palette = D_0c0eda5b;
    head.icon_data = D_0c0eda7b;
    head.icon_num = 3;
    head.icon_speed = 2;
    head.visual_data = 0;
    head.visual_type = 0;
    D_0c28d5a8 = D_0c2881f0;
    head.save_data = &D_0c28d5a8;
    head.save_size = sizeof(SAVEDATA);
    nblock = buCalcBackupFileSize(head.icon_num, head.visual_type, head.save_size);
    if (nblock != 23)
        return 0xFFFF0000;
    buf = nlMalloc(nblock * 512);
    if (buf == 0)
        return 0xFFFF0000;
    size = buMakeBackupFileImage(buf, &head);
    if (size <= 0) {
        nlFree(buf);
        return 0xFFFF0000;
    }
    syRtcGetDate(&date);
    time = *(BUS_TIME *)&date;
    size = buSaveFile(drive, "CRAZYTAXI_DC", buf, size, &time, 0x80000000);
    if (size != 0) {
        nlFree(buf);
        return size;
    }
    for (;;) {
        if (buStat(drive) != -1) {
            memmove(&D_0c28a7a0, &time, 8);
            nlFree(buf);
            break;
        }
    }
    size = buGetLastError(drive);
    return size;
}

int MakeBackupHeadInfo(int drive, char *name, void *data, int size)
{
    BUS_BACKUPFILEHEADER head;
    int nblock, n, err;
    void *buf;

    memset(&head, 0, sizeof(head));
    strcpy(head.vms_comment, "CRAZY_VM_COMME");
    strcpy(head.btr_comment, "CRAZY BOOT CO");
    memmove(head.game_name, D_0c0eda4b, 16);
    head.icon_palette = D_0c0eda5b;
    head.icon_data = D_0c0eda7b;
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

int SaveVMSicon(int drive)
{
    ICONFILE *buf;
    int nblock, size, err;

    nblock = 1;
    nblock++;
    buf = nlMalloc(size = nblock * 512);
    if (buf == 0)
        return -1;
    memset(buf, 0, size);
    strcpy(buf->comment, "CRAZY TAXI LOGO");
    buf->mono_offset = 32;
    buf->color_offset = 160;
    memset(buf->reserved, 0, 8);
    memmove(buf->mono, D_0c0ee07b, 128);
    memmove(buf->palette, D_0c0ee0fb, 32);
    memmove(buf->color, D_0c0ee11b, 512);
    err = BupSave(drive, D_0c09d104, buf, nblock);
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
