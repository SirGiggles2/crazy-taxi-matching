/* @unit 0C059740-0C05979C +res00 */
/* Crazy Taxi 2 US 0C059740-0C05979C: the end of the voice code (Voice_CancelToNext is the Crazy Taxi 1 name) */

struct voice {
    int no;                     /* 00 */
    int start;                  /* 04 */
    int end;                    /* 08 */
};

struct voice_ch {
    struct voice *voice;        /* 00: 0 when the channel is idle */
    int vol;                    /* 04 */
    int pan;                    /* 08 */
    int count;                  /* 0C */
};

extern struct voice_ch D_0c2b49cc[4];

extern void FUN_0c01ec7a(int ch);
extern int gdc_GetStreamVoiceStat2(void);

void Voice_CancelToNext(int ch)
{
    struct voice_ch *p = &D_0c2b49cc[ch];

    if (p->voice != 0) {
        FUN_0c01ec7a(ch);
        p->voice++;
        p->count = 0;
        if (p->voice->no == 0) {
            p->voice = 0;
        }
    }
}

int FUN_0c059074(void)
{
    if (gdc_GetStreamVoiceStat2() != 0) return 1;
    return 0;
}
