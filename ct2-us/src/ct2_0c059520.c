/* @unit 0C059520-0C059740 +res00 */
/* Crazy Taxi 2 US 0C059520-0C059740: streamed voice channels (names from Crazy Taxi 1 where the twin has one) */

/* one line of a voice script; no == -1 ends it */
struct voice {
    int no;                     /* 00 */
    int start;                  /* 04: frame the stream starts */
    int end;                    /* 08 */
};

struct voice_ch {
    struct voice *voice;        /* 00: 0 when the channel is idle */
    int vol;                    /* 04 */
    int pan;                    /* 08 */
    int count;                  /* 0C */
};

struct voice_vol {
    int vol;                    /* 00 */
    int pan;                    /* 04 */
};

extern struct voice_ch D_0c2b49cc[4];
extern struct voice_vol D_0c2b49ac[4];
extern int D_0c1ea840;
extern int D_0c1ea82c;
extern int D_0c1ea844;
extern int D_0c2aa3f4;

extern void gdc_StreamVoiceVol(int ch, int vol);
extern void FUN_0c01ee10(int ch, int pan);
extern void gdc_StopStreamVoiceAll(void);
extern void FUN_0c01edbc(int ch, int no);
extern int gdc_GetStreamVoiceStat2(int ch);
extern int FUN_0c01ed38(int ch);
extern void FUN_0c01ec7a(int ch);

void FUN_0c058edc(int ch);
void Voice_ShutUp(int ch);

/* Voice_Init */
void FUN_0c058e20(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        D_0c2b49ac[i].vol = 120;
        D_0c2b49ac[i].pan = 0;
        D_0c2b49cc[i].voice = 0;
        D_0c2b49cc[i].vol = 120;
        D_0c2b49cc[i].pan = 0;
        D_0c2b49cc[i].count = 0;
        gdc_StreamVoiceVol(i, 120);
        FUN_0c01ee10(i, 0);
    }
    gdc_StopStreamVoiceAll();
}

/* Voice_Clear */
void FUN_0c058e82(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        Voice_ShutUp(i);
    }
}

int Voice_Execute(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (i == 0 || D_0c1ea840 == 1) {
            if (D_0c2b49cc[i].voice != 0) {
                FUN_0c058edc(i);
            }
        }
    }
    return 0;
}

/* Voice_ExecuteChannel */
void FUN_0c058edc(int ch)
{
    struct voice_ch *p = &D_0c2b49cc[ch];

    if (p->voice->start == p->count) {
        FUN_0c01edbc(ch, p->voice->no);
        gdc_StreamVoiceVol(ch, p->vol);
        FUN_0c01ee10(ch, p->pan);
    } else if (p->voice->start <= p->count) {
        if (gdc_GetStreamVoiceStat2(ch) != 0) {
            if (FUN_0c01ed38(ch) >= p->voice->end) {
                FUN_0c01ec7a(ch);
            }
        } else {
            p->voice++;
            p->count = 0;
            if (p->voice->no == -1) {
                p->voice = 0;
            }
        }
    }
    p->count++;
}

/* Voice_Request */
void FUN_0c058f64(struct voice *voice, int ch, int vol, int pan)
{
    struct voice_ch *p = &D_0c2b49cc[ch];

    if (D_0c1ea840 != 1) {
        if (D_0c1ea82c == 0) return;
        if (ch != 0) return;
    } else if (ch != 0) {
        switch (D_0c1ea844) {
        case 4:
        case 5:
            if (ch != 1) return;
            break;
        case 2:
        case 3:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            return;
        default:            /* changes the registers of the next two loads */
            break;
        }
        if (D_0c2aa3f4 != 0) return;
    }
    if (p->voice == 0) {
        p->voice = voice;
        p->vol = vol;
        p->pan = pan;
        p->count = 0;
    }
}

void Voice_ShutUp(int ch)
{
    struct voice_ch *p = &D_0c2b49cc[ch];

    if (p->voice != 0) {
        FUN_0c01ec7a(ch);
        p->voice = 0;
        p->count = 0;
    }
}
