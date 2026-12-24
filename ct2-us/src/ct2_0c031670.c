/* @unit 0C031670-0C0319D8 @data 0C0B371C-0C0B3984 -macsave=1 +res00 */
/* CT1 US memory card messages and callbacks adapted for CT2.
 * US 0C031926 returns after clearing Operation. Only the progress
 * callback checks the drive at 0C03194E. Pool at 0C0319B8-0C0319D8. */
typedef struct { int w[14]; } BUS_DISKINFO;
typedef struct {
    unsigned short Ready, IsFormat;
    int LastError;
    int ProgressCount, ProgressMax;
    int Operation;
    BUS_DISKINFO DiskInfo;
} BACKUPINFO;                                                       /* 76 bytes */
extern BACKUPINFO D_0c2933ec[];
void *memset(void *, int, int);
int buGetDiskInfo(int, BUS_DISKINFO *);
void buSetCompleteCallback(int (*)(int, int, int, int));
void buSetProgressCallback(int (*)(int, int, int, int));
void FUN_0c03e4f4(int, int);
int FUN_0c0318b4(int drive, int op, int stat, int param);
int BupProgressCallback(int drive, int op, int count, int max);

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

void FUN_0c0318a2(void)
{
    buSetCompleteCallback(FUN_0c0318b4);
    buSetProgressCallback(BupProgressCallback);
}

int FUN_0c0318b4(int drive, int op, int stat, int param)
{
    BACKUPINFO *info = &D_0c2933ec[drive];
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
    /* Keep a separate return block. Without it SHC reuses R13 at US 0C031928. */
    goto done;
done:
    return 0;
}

int BupProgressCallback(int drive, int op, int count, int max)
{
    BACKUPINFO *info = &D_0c2933ec[drive];

    info->ProgressCount = count;
    info->ProgressMax = max;
    info->Operation = op;
    if (op == 1)
        FUN_0c03e4f4(drive, op);
    return 0;
}
