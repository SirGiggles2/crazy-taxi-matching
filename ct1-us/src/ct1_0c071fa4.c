/* @unit 0C071FA4-0C0721B8 -extra=a=400 */
/* Crazy Taxi 1 US 0C071FA4-0C0721B8: streamed voice channels. Twin of ct2-us/src/ct2_0c059520.c */

/* one line of a voice script; no == 0 ends it */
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

extern struct voice_ch D_0c2ac078[4];
extern struct voice_vol D_0c2ac058[4];
extern int D_0c1ebf54;
extern int D_0c1ebf40;
extern int D_0c2a2b10;

extern void gdc_StreamVoiceVol(int ch, int vol);
extern void gdc_StreamVoicePan(int ch, int pan);
extern void gdc_StopStreamVoiceAll(void);
extern void adxStartAfs2(int ch, int no);
extern int gdc_GetStreamVoiceStat2(int ch);
extern int gdc_GetStreamVoicePlayTime(int ch);
extern void gdc_StopStreamVoice(int ch);

void Voice_ExecuteChannel(int ch);
void Voice_ShutUp(int ch);

void Voice_Init(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        D_0c2ac058[i].vol = 75;
        D_0c2ac058[i].pan = 0;
        D_0c2ac078[i].voice = 0;
        D_0c2ac078[i].vol = 75;
        D_0c2ac078[i].pan = 0;
        D_0c2ac078[i].count = 0;
        gdc_StreamVoiceVol(i, 75);
        gdc_StreamVoicePan(i, 0);
    }
    gdc_StopStreamVoiceAll();
}

void Voice_Clear(void)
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
        if (i == 0 || D_0c1ebf54 == 1) {
            if (D_0c2ac078[i].voice != 0) {
                Voice_ExecuteChannel(i);
            }
        }
    }
    return 0;
}

void Voice_ExecuteChannel(int ch)
{
    struct voice_ch *p = &D_0c2ac078[ch];

    if (p->voice->start == p->count) {
        adxStartAfs2(ch, p->voice->no);
        gdc_StreamVoiceVol(ch, p->vol);
        gdc_StreamVoicePan(ch, p->pan);
    } else if (p->voice->start <= p->count) {
        if (gdc_GetStreamVoiceStat2(ch) != 0) {
            if (gdc_GetStreamVoicePlayTime(ch) >= p->voice->end) {
                gdc_StopStreamVoice(ch);
            }
        } else {
            p->voice++;
            p->count = 0;
            if (p->voice->no == 0) {
                p->voice = 0;
            }
        }
    }
    p->count++;
}

void Voice_Request(struct voice *voice, int ch, int vol, int pan)
{
    struct voice_ch *p = &D_0c2ac078[ch];

    if (D_0c1ebf54 != 1) {
        if (D_0c1ebf40 == 0) return;
        if (ch != 0) return;
    } else {
        if (D_0c2a2b10 != 0 && ch != 0) return;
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
    struct voice_ch *p = &D_0c2ac078[ch];

    if (p->voice != 0) {
        gdc_StopStreamVoice(ch);
        p->voice = 0;
        p->count = 0;
    }
}

void Voice_CancelToNext(int ch)
{
    struct voice_ch *p = &D_0c2ac078[ch];

    if (p->voice != 0) {
        gdc_StopStreamVoice(ch);
        p->voice++;
        p->count = 0;
        if (p->voice->no == 0) {
            p->voice = 0;
        }
    }
}
