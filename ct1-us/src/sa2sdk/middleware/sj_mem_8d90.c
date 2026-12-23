/* @unit 0C168D90-0C168DD2 +r13 +sa2sdkflags +inc=sdk_sa2/sdk/include */
/* Extracted from reshaped's Sonic Adventure 2 sdk/middleware/sj_mem.c (see sdk_sa2/ORIGIN.md). */
/* CRI's memory joints: stream joints whose data line is the caller's buffer,
 * and whose free line stays empty */
#include <machine.h>
#include <sg_xpt.h>
#include <sj.h>

/* how many memory joints there are */
#define OBJ_MAX 32

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

/* a memory joint. its data line is a run of buf's first bsize bytes */
struct sjmem {
    SJ_OBJ sj;
    Bool used;
    UUID *uuid;
    Sint32 ndata; /* the bytes the data line holds */
    Sint32 data_pos; /* the data line's front, in bytes from buf */
    char *buf;
    Sint32 bsize;
    /* the error function, or null, and the obj it is passed */
    void (*err_func)(void *obj, Sint32 ecode);
    void *err_obj;
};

UUID *SJMEM_GetUuid(SJ sj)
{
    return ((struct sjmem *)sj)->uuid;
}

void SJMEM_EntryErrFunc(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj)
{
    struct sjmem *mem = (struct sjmem *)sj;

    mem->err_func = func;
    mem->err_obj = obj;
}

void SJMEM_Reset(SJ sj)
{
    struct sjmem *mem = (struct sjmem *)sj;

    mem->ndata = mem->bsize;
    mem->data_pos = 0;
}

Sint32 SJMEM_GetNumData(SJ sj, Sint32 id)
{
    struct sjmem *mem = (struct sjmem *)sj;

    if (id == SJ_LIN_DATA) {
        return mem->ndata;
    }
    if (id == SJ_LIN_FREE) {
        return 0;
    }
    if (mem->err_func != NULL) {
        mem->err_func(mem->err_obj, SJ_ERR_PRM);
    }
    return 0;
}
