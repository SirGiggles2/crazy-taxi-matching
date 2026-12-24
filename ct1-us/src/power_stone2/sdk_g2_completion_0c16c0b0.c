/* @unit 0C16C0B0-0C16C138 +r32 +abs=_g2_istnrm_register=0C176478,_g2_work=0C176480 */
/* From FrescoFlacko/power-stone-2 dea4d1c, src/sdk/shinobi/sdk_g2_completion.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
typedef struct { int pad[5]; int active; int pad18[2]; } G2Channel;
typedef struct { G2Channel *channels; int pad04[58]; unsigned count[4]; } G2State;
extern G2State *g2_work;
extern int *g2_istnrm_register;
typedef struct {
    int channel;
    int pad04[6];
    void (*callback)(int);
    int argument;
    int pad24[2];
    int active, complete;
} G2Request;
void syG2DmaEndIntrruptHandler(G2Request *request)
{
    int mask = _builtin_get_imask();
    _builtin_set_imask(15);
    { G2Channel *channel = g2_work->channels;
      channel += request->channel;
      channel->active = 0;
    }
    request->active = 0;
    request->complete = 1;
    g2_work->count[request->channel]++;
    *g2_istnrm_register = 1 << (request->channel + 15);
    if (request->callback) request->callback(request->argument);
    _builtin_set_imask(mask);
}
