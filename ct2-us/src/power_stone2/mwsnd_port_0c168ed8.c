/* @unit 0C168ED8-0C169950 +r08 +res00 -macsave=0 +abs=_mw_sound_dma_buffers=0C306D80,_mw_sound_dma_slots=0C307580,_mw_sound_ports=0C306A40,_mwsnd_err_close_dma_handle=0C16FFD8,_mwsnd_err_create_shdhn=0C16FFAC,_mwsnd_err_header_info=0C17000C,_mwsnd_err_illegal_nch=0C16FEA4,_mwsnd_err_no_instance=0C16FED4,_mwsnd_err_open_dma_handle=0C16FF08,_mwsnd_err_open_free_dma_handle=0C16FF3C,_mwsnd_err_stream_open=0C16FF70,_mwsnd_port_interface=0C17250C,_mwsnd_version=0C1724F0,_nlsnd_sample_rate_shift_table=0C16FDA4 */
/* From FrescoFlacko/power-stone-2 dea4d1c, src/sdk/adx/middleware_mw_rna_sound_port.c, and nlsnd_stream_and_sound_controls.c, changed where this version differs. Credit: FrescoFlacko. See ORIGIN.md.
 * CRI sound port ("mwNm Ver.1.33 Build:Mar 06 2000"). The two Crazy Taxi 1 files middleware_mw_rna_sound_port_0c16f5fc.c and
 * nlsnd_stream_and_sound_controls_0c16f98c.c are one file here. New here: loops over the channels, the version string read in mwSbInit. */
/* names the other files of this repo use for these */
#define nlsndG2DmaHandleOpen FUN_0c07d668
#define nlsndG2DmaHandleClose FUN_0c07d68e
#define nlsndStreamOpen FUN_0c07cf48
#define nlsndStreamClose FUN_0c07cfd0
#define nlsndStreamGenerateHdInfo FUN_0c07d1ce
#define nlsndStreamGetBufInfo FUN_0c07ceac
#define nlsndStreamStop FUN_0c07d050
#define nlsndStreamSetHdInfo FUN_0c07ce10
#define nlsndStreamStart FUN_0c07d00c
#define nlsndStreamSetHdChs FUN_0c07d1f4
#define nlsndStreamGetPlayPos FUN_0c07cf18
#define nlsndStreamSetHdOctFns FUN_0c07d1e4
#define nlsndStreamGetFreq FUN_0c07ced8
#define nlsndStreamSetHdBitSize FUN_0c07d254
#define nlsndStreamGetBitSize FUN_0c07cef8
#define nlsndStreamSetHdVol FUN_0c07d222
#define nlsndStreamChgVol FUN_0c07d3be
#define nlsndStreamGetParam FUN_0c07d2aa
#define nlsndStreamSetHdPan FUN_0c07d22e
#define nlsndStreamChgPan FUN_0c07d42a
#define nlsndStreamSetHdFx FUN_0c07d27e
#define nlsndStreamChgFx FUN_0c07d4bc
#define nlsndStreamTranspose FUN_0c07d460
#define nlsndStreamDetune FUN_0c07d48e
#define nlsndStreamChgFilter FUN_0c07d54c
#define nlsndStreamSetHdGain FUN_0c07d298
#define nlsndStreamGetHdInfo FUN_0c07cdf4
#define memmove memcpy
#define mwSbFinish FUN_0c16ae20
#define mwSbOpenPort FUN_0c16aef4
#define mwSbClosePort FUN_0c16b0b6
#define mwSbPlay FUN_0c16b196
#define mwSbStop FUN_0c16b244
#define mwSbGetBufSize FUN_0c16b280
#define mwSbSetVol FUN_0c16b372
#define mwSbGetVol FUN_0c16b442
#define mwSbGetPan FUN_0c16b4d8
#define mwSbSetExPrm FUN_0c16b784

extern char mwsnd_err_illegal_nch[];
extern char mwsnd_err_no_instance[];
extern char mwsnd_err_open_dma_handle[];
extern char mwsnd_err_open_free_dma_handle[];
extern char mwsnd_err_stream_open[];
extern char mwsnd_err_create_shdhn[];
extern char mwsnd_err_close_dma_handle[];
extern char mwsnd_port_interface[];

void *memset(void *, int, unsigned int);
void mwlSbFreeWork(void *);
typedef unsigned char U8;
typedef struct {
    void *vtbl;
    U8 used, f5;
    short port;
    int nch8, nch12;
    int f16, f20, f24;
    int *shdhn;
    int buf[2], f40;
    int dma0[2];
    int dma1[2];
    int f60, f64, f68;
    int f72, f76, f80, f84;
    short f88, f90;
    int f92;
    U8 f96;
    signed char f97;
    short f98;
    char padding[4];
} MwSndPort;
extern void mwRnaErrCallFunc(const char *fmt, ...);
extern int nlsndG2DmaHandleOpen(void);
extern int nlsndG2DmaHandleClose(int handle);
extern short nlsndStreamOpen(short nch);
extern void nlsndStreamClose(short port);
extern void nlsndStreamGenerateHdInfo(void *);
extern int nlsndStreamGetBufInfo(short port, short ch, int *out);
typedef struct {
    void *vtable;
    U8 used, configured;
    short port;
    int channels, mode, volume, pan, active;
    int *sound;
    int reserved[3];
    int dma0[2], dma1[2];
    int f60, f64, f68, f72, f76, f80, f84;
    short f88, f90;
    int f92, tail[2];
} ClosingPort;
extern void nlsndStreamStop(short);

typedef struct { int used; char *data; } DmaSlot;
extern DmaSlot mw_sound_dma_slots[8];
extern MwSndPort mw_sound_ports[8];
extern char mw_sound_dma_buffers[8][256];

/* Version string, read once so the linker keeps it. */
extern const char *volatile mwsnd_version;

void mwSbInit(void)
{
    mwsnd_version;
    memset(mw_sound_dma_buffers, 0, sizeof(mw_sound_dma_buffers));
    memset(mw_sound_dma_slots, 0, sizeof(mw_sound_dma_slots));
    memset(mw_sound_ports, 0, sizeof(mw_sound_ports));
}

void mwSbFinish(void)
{
    memset(mw_sound_dma_buffers, 0, sizeof(mw_sound_dma_buffers));
    memset(mw_sound_dma_slots, 0, sizeof(mw_sound_dma_slots));
    memset(mw_sound_ports, 0, sizeof(mw_sound_ports));
}

void *mwlSbAllocWork(short port)
{
    int i;
    DmaSlot *result;
    if (port < 0)
        return 0;
    result = 0;
    for (i = 0; i < 8; i++) {
        if (mw_sound_dma_slots[i].used == 0) {
            result = &mw_sound_dma_slots[i];
            result->data = mw_sound_dma_buffers[i];
            result->used = 1;
            break;
        }
    }
    return result;
}

void mwlSbFreeWork(void *handle)
{
    DmaSlot *slot = handle;
    if (slot) {
        memset(slot->data, 0, 256);
        memset(slot, 0, sizeof(*slot));
        slot->used = 0;
    }
}

void *mwlSbAlloc(void)
{
    register MwSndPort *entry, *slot;
    MwSndPort *end = mw_sound_ports;
    register MwSndPort *result = 0;
    entry = end;
    slot = end;
    end += 8;
    for (; entry < end; ++entry, ++slot) {
        if (entry->used == 0) {
            result = slot;
            break;
        }
    }
    return result;
}

void *mwSbOpenPort(int nch)
{
    MwSndPort *p;
    int i, n;
    int extra;
    if (nch < 1 || nch > 2) {
        mwRnaErrCallFunc((const char *)mwsnd_err_illegal_nch);
        return 0;
    }
    p = (MwSndPort *)mwlSbAlloc();
    if (p == 0) {
        mwRnaErrCallFunc((const char *)mwsnd_err_no_instance);
        return 0;
    }
    p->vtbl = (void *)mwsnd_port_interface;
    {
        for (n = 0; n < nch; n++) {
            int h = nlsndG2DmaHandleOpen();
            if (h == 0) {
                mwRnaErrCallFunc((const char *)mwsnd_err_open_dma_handle);
                for (i = 0; i < n; i++) {
                    if (nlsndG2DmaHandleClose(p->dma0[i]) < 0) mwRnaErrCallFunc((const char *)mwsnd_err_open_free_dma_handle);
                    p->dma0[i] = 0;
                }
                return 0;
            }
            p->dma0[n] = h;
        }
        for (n = 0; n < nch; n++) {
            int h = nlsndG2DmaHandleOpen();
            if (h == 0) {
                mwRnaErrCallFunc((const char *)mwsnd_err_open_dma_handle);
                for (i = 0; i < n; i++) {
                    if (nlsndG2DmaHandleClose(p->dma1[i]) < 0) mwRnaErrCallFunc((const char *)mwsnd_err_open_free_dma_handle);
                    p->dma0[i] = 0;
                }
                return 0;
            }
            p->dma1[n] = h;
        }
    }
    p->port = nlsndStreamOpen(nch);
    if (p->port < 0 || p->port > 7) {
        mwRnaErrCallFunc((const char *)mwsnd_err_stream_open);
        return 0;
    }
    p->shdhn = (int *)mwlSbAllocWork(p->port);
    if (p->shdhn == 0) {
        mwRnaErrCallFunc((const char *)mwsnd_err_create_shdhn);
        nlsndStreamClose(p->port);
        return 0;
    }
    nlsndStreamGenerateHdInfo(((DmaSlot *)p->shdhn)->data);
    p->f96 = 0;
    p->f5 = 0;
    p->f24 = 0;
    p->nch12 = nch;
    p->nch8 = nch;
    for (n = 0; n < p->nch8; n++) p->buf[n] = nlsndStreamGetBufInfo(p->port, n, &extra);
    p->f40 = extra;
    p->f60 = 0;
    p->f72 = 0;
    p->f76 = -45;
    p->f80 = 0;
    p->f84 = 0;
    p->f88 = 0;
    p->f90 = 0;
    p->f92 = 0;
    p->f97 = -1;
    p->f98 = -1;
    p->used = 1;
    return p;
}

void mwSbClosePort(ClosingPort *port)
{
    int i;
    if (!port) return;
    if (port->active) nlsndStreamStop(port->port);
    {
        for (i = 0; i < port->channels; ++i)
            if (nlsndG2DmaHandleClose(port->dma0[i]) < 0)
                mwRnaErrCallFunc((const char *)mwsnd_err_close_dma_handle);
        for (i = 0; i < port->channels; ++i)
            if (nlsndG2DmaHandleClose(port->dma1[i]) < 0)
                mwRnaErrCallFunc((const char *)mwsnd_err_close_dma_handle);
    }
    nlsndStreamClose(port->port);
    mwlSbFreeWork(port->sound);
    port->channels = 0;
    port->mode = 0;
    memset(port, 0, 104);
    port->used = 0;
}

/* Declarations from src/sdk_c2c2992.c. */
extern void nlsndStreamStart(int);
typedef struct { int reserved; void *buffer; } PortStream;
typedef struct {
    void *vtable;
    U8 used, configured;
    short port;
    int channels, mode, volume, pan, active;
    PortStream *sound;
    int sample_word, reserved36, sample_size;
    int dma0[2], dma1[2];
    int f60, stereo_pan[2], f72, f76, f80, f84;
    short f88, f90;
    int f92;
    signed char last_configured;
    char reserved_after[3];
    int header_size;
} SoundPort;

typedef struct {
    int reserved;
    void *handle;
} StreamHandle;

typedef struct {
    char reserved00[5];
    char ready;
    short sample_id;
    char reserved08[4];
    int channels;
    int mode, rate, kind;
    StreamHandle *stream;
    char reserved20[28];
    int volume;
    int pan[2];
    int quartet, quartet_level;
    int pitch, fraction;
    short filter_a, filter_b;
    int envelope;
    int reserved60;
    int header_size;
} Sound;

extern const signed char nlsnd_sample_rate_shift_table[];
extern const char mwsnd_err_header_info[];
extern void nlsndStreamSetHdOctFns(void *, int, int);
extern int nlsndStreamGetFreq(int);
extern int nlsndStreamGetBitSize(int);
extern void nlsndStreamSetHdBitSize(void *, int);
extern void nlsndStreamSetHdVol(void *, int, int);
extern void nlsndStreamChgVol(int, int, int);
extern int nlsndStreamGetParam(unsigned char *, int, short);
extern void nlsndStreamSetHdPan(void *, int, int);
extern void nlsndStreamChgPan(int, int, int);
extern void nlsndStreamSetHdFx(void *, int, int);
extern void nlsndStreamChgFx(int, int, int);
extern void nlsndStreamTranspose(int, int);
extern void nlsndStreamDetune(int, int);
extern void nlsndStreamChgFilter(int, int, int);
extern void nlsndStreamSetHdGain(void *, int);
extern int nlsndStreamGetHdInfo(int, int *);
extern void mwRnaErrCallFunc(const char *, ...);
extern void *memmove(void *, const void *, unsigned int);
extern void nlsndStreamSetHdInfo(int, void *);

void mwSbSetSfreq(void *, int);
void mwSbSetBitPerSmpl(void *, int);
void mwSbSetVol(void *, int);
void mwSbSetPan(void *, int, int);
void mwSbSetExPrm(void *, int, int, int);
void mwSbSetNumChan(void *, int);
void nlsndStreamStop(short);
int nlsndStreamGetBufInfo(short, short, int *);
void nlsndStreamSetHdChs(void *, short);
int nlsndStreamGetPlayPos(short);

/* From src/sdk_c2c2992.c. */
void mwSbPlay(SoundPort *port)
{
    int delay;
    int i;
    void *object;
    if ((object = port, port->configured) == 0) {
        nlsndStreamGenerateHdInfo(port->sound->buffer);
        mwSbSetSfreq(object, port->pan);
        mwSbSetBitPerSmpl(object, port->volume);
        mwSbSetNumChan(object, port->mode);
        mwSbSetVol(object, port->f60);
        for (i = 0; i < port->mode; i++) mwSbSetPan(object, i, port->stereo_pan[i]);
        mwSbSetExPrm(object, 0, port->f72, port->f76);
        mwSbSetExPrm(object, 1, port->f80, port->f84);
        mwSbSetExPrm(object, 3, port->f88, port->f90);
        mwSbSetExPrm(object, 2, port->f92, 0);
    }
    for (delay = 10000; --delay != 0;) {}
    nlsndStreamSetHdInfo(port->port, port->sound->buffer);
    nlsndStreamStart(port->port);
    port->active = 1;
}

/* From src/gen_d.c. */
void mwSbStop(SoundPort *port)
{
    nlsndStreamStop(port->port);
    port->last_configured = port->configured;
    port->configured = 0;
    port->active = 0;
}

/* From src/gen_cg.c. */
int mwSbGetBufSize(SoundPort *port)
{
    int size;
    port->sample_word = nlsndStreamGetBufInfo(port->port, 0, &size);
    port->sample_size = size;
    return (size / port->volume) << 3;
}

/* From src/gen_de.c. */
void mwSbSetNumChan(void *object, int value)
{
    SoundPort *port = object;
    int mode = value;
    port->mode = (value = mode);
    nlsndStreamSetHdChs(port->sound->buffer, value);
}

/* From src/gen_db.c. */
int mwSbGetPlayPos(SoundPort *port) { return nlsndStreamGetPlayPos(port->port); }

void mwSbSetSfreq(void *object, int rate)
{
    Sound *s = object;
    int shift;
    int frequency;
    int fraction;

    shift = nlsnd_sample_rate_shift_table[44100 / (rate + 1)];
    frequency = 44100 >> shift;
    fraction = ((rate - frequency) << 10) / frequency;
    nlsndStreamSetHdOctFns(s->stream->handle, -shift & 15, fraction & 1023);
    s->rate = rate;
}

void mwSbGetSfreq(void *object)
{
    Sound *s = object;
    s->rate = nlsndStreamGetFreq(s->sample_id);
}

void mwSbSetBitPerSmpl(void *object, int mode)
{
    Sound *s = object;
    nlsndStreamSetHdBitSize(s->stream->handle, mode);
    s->mode = mode;
}

void mwSbGetBitPerSmpl(void *object)
{
    Sound *s = object;
    s->mode = nlsndStreamGetBitSize(s->sample_id);
}

void mwSbSetVol(void *object, int value)
{
    Sound *s = object;
    int volume;
    int step;
    int i;

    s->volume = value;
    if (value <= -959) volume = 0;
    else if (value >= 0) volume = 127;
    else {
        step = (value * 255 - 128) / -959;
        volume = 127 - step * 2;
        if (volume > 127) volume = 127;
        else if (volume < 0) volume = 0;
    }
    if (s->kind == 0) {
        for (i = 0; i < s->channels; i++) nlsndStreamSetHdVol(s->stream->handle, i, volume);
    } else {
        for (i = 0; i < s->channels; i++) nlsndStreamChgVol(s->sample_id, i, volume);
    }
}

/* Private call domain: the six ROM callers supply requests 5 through 10. */
int mwlSbGetStreamParam(Sound *s, int request, int value)
{
    Sound *sound = s;
    int argument = value;
    return nlsndStreamGetParam(sound->stream->handle, request, argument);
}

int mwSbGetVol(void *object)
{
    Sound *s = object;
    int value;

    value = mwlSbGetStreamParam(s, 5, 0);
    if (value <= 0) value = -959;
    else if (value >= 127) value = 0;
    else {
        int distance = 127;
        distance -= value;
        value = (128 - (distance / 2) * 959) / 255;
    }
    s->volume = value;
    return value;
}

void mwSbSetPan(void *object, int channel, int pan)
{
    register Sound *s;
    register int encoded;
    int ch = channel;
    s = object;

    s->pan[ch] = pan;
    if (pan < 0) encoded = 16 | -pan;
    else encoded = pan;
    if (s->kind == 0) nlsndStreamSetHdPan(s->stream->handle, ch, encoded);
    else nlsndStreamChgPan(s->sample_id, ch, encoded);
}

int mwSbGetPan(void *object, int channel)
{
    Sound *s = object;
    s->pan[channel] = mwlSbGetStreamParam(s, 6, channel);
    return s->pan[channel];
}

void mwlSbSetFx(void *object, int value, int level)
{
    int v = value;
    Sound *s = object;
    int encoded;

    s->quartet = v;
    s->quartet_level = level;
    if (level < -42) encoded = 0;
    else if (level >= 0) encoded = 15;
    else encoded = level / 3 + 15;
    if (s->kind == 0) nlsndStreamSetHdFx(s->stream->handle, v, encoded);
    else nlsndStreamChgFx(s->sample_id, v, encoded);
}

void mwlSbGetFx(void *object, int *value, int *level)
{
    Sound *s = object;
    int quartet;
    int encoded;

    quartet = mwlSbGetStreamParam(s, 7, 0);
    encoded = mwlSbGetStreamParam(s, 8, 0);
    if (encoded <= 0) *level = -45;
    else if (encoded >= 15) *level = 0;
    else *level = (encoded - 15) * 3;
    s->quartet = *value = quartet;
    s->quartet_level = *level;
}

void mwlSbSetPitch(void *object, int pitch, int fraction)
{
    register Sound *s = object;
    int p;
    int f;
    if (63 <= pitch) pitch = 63;
    if (pitch <= -64) pitch = -64;
    s->pitch = pitch;
    p = pitch;
    if (fraction >= 99) fraction = 99;
    if (fraction <= -99) fraction = -99;
    s->fraction = fraction;
    f = fraction * 64 / 100;
    nlsndStreamTranspose(s->sample_id, p);
    nlsndStreamDetune(s->sample_id, f);
}

void mwlSbGetPitch(Sound *s, int *notes, int *cents) { *notes = s->pitch; *cents = s->fraction; }

void mwlSbSetFilter(void *object, int a, int b)
{
    int y = b;
    int x = a;
    Sound *s = object;
    s->filter_a = x;
    s->filter_b = y;
        if (!(x > 0)) x = 0;
    else { int high = 127; if (x >= high) x = high; }
    if (!(y > 0)) y = 0;
    else if (y >= 31) y = 31;
    nlsndStreamChgFilter(s->sample_id, x, y);
}

void mwlSbGetFilter(void *object, int *a, int *b)
{
    Sound *s = object;
    s->filter_a = mwlSbGetStreamParam(s, 9, 0);
    s->filter_b = mwlSbGetStreamParam(s, 10, 0);
    *a = s->filter_a;
    *b = s->filter_b;
}

void mwlSbSetGain(void *object, int level)
{
    Sound *s = object;
    int encoded;

    s->envelope = level;
    if (level < -42) encoded = 0;
    else if (level >= 0) encoded = 15;
    else encoded = level / 3 + 15;
    if (s->kind == 0) nlsndStreamSetHdGain(s->stream->handle, encoded);
}

int mwlSbGetGain(Sound *s)
{
    return s->envelope;
}

void mwlSbSetDrctLvl(void *object, int id)
{
    Sound *s = object;
    int size;
    int header;

    if (id == 0) {
        s->ready = 0;
        return;
    }
    header = nlsndStreamGetHdInfo(id, &size);
    if (header == 0) mwRnaErrCallFunc(mwsnd_err_header_info);
    memmove(s->stream->handle, (void *)header, size);
    nlsndStreamSetHdInfo(s->sample_id, s->stream->handle);
    s->header_size = size;
    s->ready = 1;
}

int mwlSbGetDrctLvl(Sound *s)
{
    return s->header_size;
}

void mwSbSetExPrm(void *s, int kind, int a, int b)
{
    if (kind == 0) mwlSbSetFx(s, a, b);
    else if (kind == 1) mwlSbSetPitch(s, a, b);
    else if (kind == 2) mwlSbSetGain(s, a);
    else if (kind == 3) mwlSbSetFilter(s, a, b);
    else if (kind == 4) mwlSbSetDrctLvl(s, a);
}

void mwSbGetExPrm(Sound *s, int kind, int *first, int *second)
{
    if (kind == 0) {
        mwlSbGetFx(s, first, second);
        return;
    } else if (kind == 1) {
        mwlSbGetPitch(s, first, second);
        return;
    } else if (kind == 2) {
        *first = mwlSbGetGain(s);
        *second = 0;
        return;
    } else if (kind == 3) {
        mwlSbGetFilter(s, first, second);
        return;
    } else if (kind == 4) {
        *first = mwlSbGetDrctLvl(s);
    } else {
        *first = 0;
    }
    *second = 0;
}
