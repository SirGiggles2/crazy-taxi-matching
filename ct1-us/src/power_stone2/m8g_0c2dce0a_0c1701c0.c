/* @unit 0C1701C0-0C170238 +r08 +abs=_mwsnd_driver_interface=0C1764AC,_mwsnd_err_mblk_stat=0C174AC4 */
/* From FrescoFlacko/power-stone-2 dea4d1c, src/sdk/adx/m8g_0c2dce0a.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
extern char mwsnd_err_mblk_stat[];
extern char mwsnd_driver_interface[];
typedef struct {
    char reserved0[5];
    signed char previous;
    char reserved6[90];
    signed char current;
} StreamState;

typedef struct {
    char reserved0[44];
    int dma[1];
} SndObj;

extern int nlsndG2DmaGetStatus(int ch);
extern void mwRnaErrCallFunc(const char *fmt, ...);

int mwSbGetTrnsStat(void *handle, int idx)
{
    SndObj *obj = (SndObj *)handle;
    int ret;
    int st = nlsndG2DmaGetStatus(obj->dma[idx]);
    if (st == 0x100) {
        ret = 1;
    } else if (st == 0x101) {
        ret = 2;
    } else {
        mwRnaErrCallFunc((const char *)mwsnd_err_mblk_stat);
        ret = 0;
    }
    return ret;
}

void mwsnd_empty_method(void)
{

}

int mwlSbClearTrnsReq(StreamState *state, int unused, int *result)
{
    state->previous = state->current;
    state->current = 0;
    *result = 0;
    return 0;
}

int mwlSbDummyFunc(void)
{
    return 0x0;
}

void *mwlSbGetWorkTbl(void)
{
    return (void *)mwsnd_driver_interface;
}
