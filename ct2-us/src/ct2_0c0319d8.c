/* @unit 0C0319D8-0C031B80 @data 0C0B3984-0C0B3A90 -macsave=1 +res00 */
/* Memory card helpers from CT1 US 0C039E78. CT2 US 0C031B1C and 0C031B1E
 * give the slot payload and full copy sizes. The pool ends at 0C031B80. */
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
typedef struct { char mark[4]; int used; char data[0xb40]; } SAVESLOT;
typedef struct { int words[0x1fa8 / sizeof(int)]; } SAVEDATA;
extern SAVEDATA D_0c291444, D_0c28be0c;

int buAnalyzeBackupFileImage(BUS_BACKUPFILEHEADER *, void *);
void nlLocate(int, int);
void nlPrintf(char *, ...);
void *memcpy(void *, const void *, int);
void *memset(void *, int, int);
int syRtcGetDate(SYS_RTC_DATE *);
void syRtcDateToCount(SYS_RTC_DATE *, int *);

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
    memcpy(slot->mark, "---", 4);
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

void FUN_0c031aee(void)
{
    D_0c291444 = D_0c28be0c;
}
