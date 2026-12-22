/* @unit 0C07EA8C-0C07EB28 +sa2backupflags +abs=_D_0c2b4b88=0C2B4B88,_D_0c2b4b8c=0C2B4B8C */
/* shdis.py 0c07ea8c 0c07eb28. The request ring wraps at 0xa0800500. */
extern int D_0c2b4b88;  /* request lock */
extern volatile int *volatile D_0c2b4b8c;  /* next ring slot */

/* SHC placement hint only. Two markers keep the register order and split
 * the literals at 0c07eacc. Neither emits an instruction. */
#pragma inline_asm(pool_marker(size=24))
static void pool_marker(void)
{
; pool placement hint
}

int nlsndSeqRequest(int cmd)
{
    int result;

    pool_marker();
    pool_marker();
    result = 0;
    if (D_0c2b4b88)
        return -3;
    D_0c2b4b88 = -1;

    if (!(cmd & 0x80)) {
        result = -2;
        goto done;
    }
    if (*D_0c2b4b8c) {
        result = -1;
        goto done;
    }
    *D_0c2b4b8c++ = cmd;
    if (D_0c2b4b8c == (int *)0xa0800500)
        D_0c2b4b8c = (int *)0xa0800400;
done:
    D_0c2b4b88 = 0;
    return result;
}

int nlsndDriverMidiReqNum(void)
{
    return *(volatile int *)0xa08000ec;
}
