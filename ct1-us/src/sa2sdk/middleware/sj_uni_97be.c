/* @unit 0C1697BE-0C169868 +r13 +align-long-pools +sa2sdkflags +inc=sdk_sa2/sdk/include +abs=__quick_evn_mvn=0C0809B0 */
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

Sint32 SJUNI_IsGetChunk(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *node;
    /* @hack spelling: ck, a local copy of the front chunk, where node->ck
     * in its place would do */
    SJCK ck;

    *rbyte = 0;
    if (id < 0 || id >= LIN_MAX) {
        if (uni->err_func != NULL) {
            uni->err_func(uni->err_obj, SJ_ERR_PRM);
        }
        return FALSE;
    }
    node = uni->line[id];
    if (node == NULL) {
        return FALSE;
    }
    ck = node->ck;
    *rbyte = ck.len;
    /* @hack spelling: TRUE returned under each mode's test and FALSE after
     * both, where returning each comparison would do */
    if (uni->mode == SJUNI_MODE_JOIN) {
        if (ck.len >= nbyte) {
            return TRUE;
        }
    } else if (ck.len == nbyte) {
        return TRUE;
    }
    return FALSE;
}

Sint32 SJUNI_GetNumChunk(SJ sj, Sint32 id)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *node;
    Sint32 num;

    /* @hack spelling: num set in the for statement's first clause, where a
     * statement of its own before the loop would do */
    for (node = uni->line[id], num = 0; node != NULL; node = node->next) {
        num++;
    }
    return num;
}

Sint32 SJUNI_GetNumChainPool(SJ sj)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *node;
    Sint32 num;

    /* @hack spelling: num set in the for statement's first clause, where a
     * statement of its own before the loop would do */
    for (node = uni->pool, num = 0; node != NULL; node = node->next) {
        num++;
    }
    return num;
}
