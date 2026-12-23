/* @unit 0C169490-0C1694EA +r13 +sa2sdkflags +inc=sdk_sa2/sdk/include */
/* Extracted from reshaped's Sonic Adventure 2 sdk/middleware/sj_uni.c (see sdk_sa2/ORIGIN.md). */
/* CRI's general joints: stream joints whose lines are lists of the chunks
 * put on them */
#include <machine.h>
#include <sg_xpt.h>
#include <sj.h>

/* how many general joints there are, and how many lines each has */
#define OBJ_MAX 64
#define LIN_MAX 4

/* a chunk on a line, or a free node of the pool */
struct sjuni_node {
    struct sjuni_node *next; /* null at a list's end */
    Sint32 unk_04;
    SJCK ck;
};

/* a general joint. its nodes lie in work, the caller's storage. each line
 * is a list of nodes, from its front chunk to its last. pool is the list of
 * the free nodes */
struct sjuni {
    SJ_OBJ sj;
    Sint8 used; /* TRUE while the joint is in use */
    Sint8 mode; /* SJUNI_MODE_SEPA or SJUNI_MODE_JOIN */
    UUID *uuid;
    struct sjuni_node *work;
    Sint32 nnode; /* the nodes work holds */
    struct sjuni_node *pool;
    struct sjuni_node *line[LIN_MAX];
    /* the error function, or null, and the obj it is passed */
    void (*err_func)(void *obj, Sint32 ecode);
    void *err_obj;
};

UUID *SJUNI_GetUuid(SJ sj)
{
    struct sjuni *uni = (struct sjuni *)sj;

    return uni->uuid;
}

void SJUNI_EntryErrFunc(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj)
{
    struct sjuni *uni = (struct sjuni *)sj;

    uni->err_func = func;
    uni->err_obj = obj;
}

void SJUNI_Reset(SJ sj)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *work;
    Sint32 i;

    work = uni->work;
    uni->pool = work;
    for (i = 0; i < uni->nnode - 1; i++) {
        work[i].next = &work[i + 1];
        work[i].ck.data = NULL;
        work[i].ck.len = 0;
    }
    work[i].next = NULL;
    work[i].ck.data = NULL;
    work[i].ck.len = 0;
    for (i = 0; i < LIN_MAX; i++) {
        uni->line[i] = NULL;
    }
}
