/* @unit 0C169950-0C169AD0 +r08 +res00 +abs=_mwsnd_err_dma_dst_align=0C1700BC,_mwsnd_err_dma_handle_null=0C17004C,_mwsnd_err_dma_size_align=0C1700FC,_mwsnd_err_dma_src_align=0C17007C */
/* From FrescoFlacko/power-stone-2 dea4d1c, src/sdk/adx/mwsnd_pcm_dma_transfer.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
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

extern int FUN_0c07d728(int channel, int value, int position, int size);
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
    result = (send = FUN_0c07d728)(*(int *)((char *)object->channel + byte_index), payload, position, bytes);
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
    result = FUN_0c07d728(*(int *)((char *)object->channel + byte_index), payload, start, 32);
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
