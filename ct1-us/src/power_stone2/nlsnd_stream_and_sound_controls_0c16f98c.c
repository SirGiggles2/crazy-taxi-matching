/* @unit 0C16F98C-0C1701C0 +r08 +abs=_mwsnd_err_dma_dst_align=0C174A44,_mwsnd_err_dma_handle_null=0C1749D4,_mwsnd_err_dma_size_align=0C174A84,_mwsnd_err_dma_src_align=0C174A04,_mwsnd_err_header_info=0C174994,_nlsnd_sample_rate_shift_table=0C17472C */
/* From FrescoFlacko/power-stone-2 dea4d1c, src/sdk/adx/nlsnd_stream_and_sound_controls.c, adapted to the version used here. Credit: FrescoFlacko. See ORIGIN.md. */
/* Declarations from src/sdk_c2c2992.c. */
typedef unsigned char U8;
extern void nlsndStreamGenerateHdInfo(void *);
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
    char reserved08[8];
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
    void *object;
    if ((object = port, port->configured) == 0) {
        nlsndStreamGenerateHdInfo(port->sound->buffer);
        mwSbSetSfreq(object, port->pan);
        mwSbSetBitPerSmpl(object, port->volume);
        mwSbSetNumChan(object, port->mode);
        mwSbSetVol(object, port->f60);
        mwSbSetPan(object, 0, port->stereo_pan[0]);
        mwSbSetPan(object, 1, port->stereo_pan[1]);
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
        nlsndStreamSetHdVol(s->stream->handle, 0, volume);
        nlsndStreamSetHdVol(s->stream->handle, 1, volume);
    } else {
        nlsndStreamChgVol(s->sample_id, 0, volume);
        nlsndStreamChgVol(s->sample_id, 1, volume);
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

/* From src/sdk/adx/mwsnd_pcm_dma_transfer.c. */
extern const char mwsnd_err_dma_handle_null[];
extern const char mwsnd_err_dma_src_align[];
extern const char mwsnd_err_dma_dst_align[];
extern const char mwsnd_err_dma_size_align[];
typedef struct {
    char reserved[16];
    int block_bits;
    char reserved14[12];
    int position[2];
    int size;
    int channel[2];
} SndObject;

extern int nlsndG2DmaRequest(int channel, int value, int position, int size);
extern void mwRnaErrCallFunc(const char *fmt, ...);

#define REPORT_TRANSFER_ERROR(status) \
    if ((status) < 0) { \
        if ((status) == -1) { mwRnaErrCallFunc(mwsnd_err_dma_handle_null); return; } \
        else if ((status) == -2) { mwRnaErrCallFunc(mwsnd_err_dma_src_align); return; } \
        else if ((status) == -3) { mwRnaErrCallFunc(mwsnd_err_dma_dst_align); return; } \
        else if ((status) == -4) mwRnaErrCallFunc(mwsnd_err_dma_size_align); \
    }

void mwlSbTrnsDat(SndObject *object, int index, int start, int value, int length)
{
    int byte_index, block_bits, divisor, offset, bytes, result;
    register int position;
    int (*send)(int,int,int,int);
    int payload = value;
    index *= sizeof(int);
    byte_index = index;
    index += (int)object->position;
    block_bits = object->block_bits;
    divisor = 8;
    position = *(int *)index + (start * block_bits / divisor);
    bytes = length * block_bits / divisor;
    result = (send = nlsndG2DmaRequest)(*(int *)((char *)object->channel + byte_index), payload, position, bytes);
    REPORT_TRANSFER_ERROR(result)
}

void mwlSbTrnsEx(SndObject *object, int index, int start, int value)
{
    unsigned int byte_index;
    int result;
    int payload = value;
    index *= sizeof(int);
    byte_index = index;
    index += (int)object->position;
    start = (start * object->block_bits / 8) + *(int *)index;
    result = nlsndG2DmaRequest(*(int *)((char *)object->channel + byte_index), payload, start, 32);
    REPORT_TRANSFER_ERROR(result)
}

void mwSbTrns(register SndObject *object, int index, int start, int value, int length)
{
    mwlSbTrnsDat(object, index, start, value, length);
    if (start == 0) {
        int frame = object->size / object->block_bits;
        frame *= 8;
        frame += start;
        mwlSbTrnsEx(object, index, frame, value);
    }
}
