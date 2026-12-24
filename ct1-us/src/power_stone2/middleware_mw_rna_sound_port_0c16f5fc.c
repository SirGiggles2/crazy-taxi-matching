/* @unit 0C16F5FC-0C16F98C +r08 +abs=_mw_sound_dma_buffers=0C2F83F4,_mw_sound_dma_slots=0C2F8BF4,_mw_sound_ports=0C2F80B4,_mwsnd_err_close_dma_handle=0C174960,_mwsnd_err_create_shdhn=0C174934,_mwsnd_err_illegal_nch=0C17482C,_mwsnd_err_no_instance=0C17485C,_mwsnd_err_open_dma_handle=0C174890,_mwsnd_err_open_free_dma_handle=0C1748C4,_mwsnd_err_stream_open=0C1748F8,_mwsnd_port_interface=0C1764C4 */
/* From FrescoFlacko/power-stone-2 dea4d1c, src/sdk/adx/middleware_mw_rna_sound_port.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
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
    int f32, f36, f40;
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
extern void nlsndStreamGenerateHdInfo(int a);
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
} SoundPort;
extern void nlsndStreamStop(short);

typedef struct { int used; char *data; } DmaSlot;
extern DmaSlot mw_sound_dma_slots[8];
extern MwSndPort mw_sound_ports[8];
extern char mw_sound_dma_buffers[8][256];

void mwSbInit(void)
{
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
    nlsndStreamGenerateHdInfo((int)((DmaSlot *)p->shdhn)->data);
    p->f96 = 0;
    p->f5 = 0;
    p->f24 = 0;
    p->nch12 = nch;
    p->nch8 = nch;
    p->f32 = nlsndStreamGetBufInfo(p->port, 0, &extra);
    p->f36 = nlsndStreamGetBufInfo(p->port, 1, &extra);
    p->f40 = extra;
    p->f72 = -1;
    p->f76 = 0;
    p->f80 = 0;
    p->f84 = 0;
    p->f88 = 0;
    p->f90 = 0;
    p->f97 = -1;
    p->f98 = -1;
    p->used = 1;
    return p;
}

void mwSbClosePort(SoundPort *port)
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
