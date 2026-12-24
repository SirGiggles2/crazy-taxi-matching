/* @unit 0C0199D8-0C019DF8 -macsave=1 -round=zero +abs=_D_0c097868=0C097868,_D_0c097878=0C097878,_D_0c097888=0C097888,_D_0c175fd4=0C175FD4,_D_0c175fe4=0C175FE4,_D_0c1a5ff4=0C1A5FF4,_D_0c1a5ff8=0C1A5FF8 */
/* Crazy Taxi 2 US 0C0199D8-0C019DF8: the heap (blocks with their size at both ends) and the list of events run every frame.
 * Same C as ct1-us/src/ct1_0c02937c.c, plus the three functions at the end.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define nlEventNumber FUN_0c019cfc
#define nlWorkNumber FUN_0c019d02

typedef struct block { int size; struct block *prev, *next; } BLOCK;     /* size below 0: in use */
typedef struct { BLOCK *start; char *end; BLOCK *free; } HEAP;
typedef struct event {
    void **alloc;
    struct event *prev, *next;
    void (*func)(struct event *e);
    char *name;
} EVENT;
typedef struct { EVENT *head, *tail, *w8, *run; } EVENTS;

extern EVENTS D_0c175fd4;
extern HEAP D_0c175fe4;
extern int D_0c1a5ff4, D_0c1a5ff8;
extern char D_0c097868[], D_0c097878[], D_0c097888[];

#define UNLINK(b) \
    if ((b)->prev == 0) D_0c175fe4.free = (b)->next; \
    else (b)->prev->next = (b)->next; \
    if ((b)->next != 0) (b)->next->prev = (b)->prev

void nlInitHeapMemory(void *base, unsigned int size)
{
    BLOCK *b = (BLOCK *)base;

    D_0c175fd4.head = D_0c175fd4.tail = D_0c175fd4.w8 = D_0c175fd4.run = 0;
    size &= ~3;
    D_0c175fe4.free = b;
    D_0c175fe4.start = b;
    D_0c175fe4.end = (char *)((int)b + size - 4);
    b->size = size - 8;
    b->next = 0;
    b->prev = 0;
    *(int *)((int)b + size - 4) = size - 4;
}

void *nlMalloc(unsigned int n)
{
    BLOCK *p, *q;

    if (n < 8) n = 8;
    n = (n + 3) & ~3;
    p = D_0c175fe4.free;
    while (p) {
        if ((unsigned int)p->size >= n) {
            if ((unsigned int)p->size >= n + 16) {
                p->size -= n + 8;
                *(int *)((char *)&p->prev + p->size) = ((unsigned int)p->size + 4);
                p = (BLOCK *)((char *)p + p->size + 8);
            } else {
                UNLINK(p);
                n = p->size;
            }
            p->size = -n;
            *(int *)((char *)((int *)p + 1) + n) = -4 - n;
            p->prev = 0;
            p = (BLOCK *)&p->prev;
            break;
        }
        p = p->next;
    }
    return p;
}

void nlFree(void *ptr)
{
    BLOCK *b, *n;
    int size, k, k2;

    if (ptr) {
        b = (BLOCK *)((char *)ptr - 4);
        size = b->size;
        if (size < 0) {
            size = -size;
            if (b != D_0c175fe4.start) {
                k = *(int *)((char *)b - 4);
                if (k >= 0) {
                    b = (BLOCK *)((char *)b - k - 4);
                    UNLINK(b);
                    size += k + 4;
                }
            }
            if ((char *)&b->prev + size != D_0c175fe4.end) {
                if ((k2 = ((BLOCK *)((char *)&b->next + size))->size) >= 0) {
                    n = (BLOCK *)((char *)&b->next + size);
                    UNLINK(n);
                    size += k2 + 8;
                }
            }
        }
        b->size = size;
        *(int *)((char *)&b->prev + size) = size + 4;
        b->prev = 0;
        b->next = D_0c175fe4.free;
        if (D_0c175fe4.free) D_0c175fe4.free->prev = b;
        D_0c175fe4.free = b;
    }
}

void nlInitEvent(void)
{
    EVENT *e, *next;
    void **a, **an;

    for (e = D_0c175fd4.head; e; e = next) {
        for (a = e->alloc; a; a = an) {
            an = *a;
            nlFree(a);
        }
        next = e->next;
        nlFree(e);
    }
    D_0c175fd4.run = 0;
    D_0c175fd4.w8 = 0;
    D_0c175fd4.tail = 0;
    D_0c175fd4.head = 0;
    D_0c1a5ff8 = 0;
    D_0c1a5ff4 = 0;
}

EVENT *set_event(unsigned int size, void (*func)(EVENT *e))
{
    EVENT *e;

    if (size < 20) size = 20;
    if ((e = nlMalloc(size)) != 0) {
        if (D_0c175fd4.tail == 0) D_0c175fd4.head = e;
        else D_0c175fd4.tail->next = e;
        e->prev = D_0c175fd4.tail;
        e->next = 0;
        e->func = func;
        e->alloc = 0;
        e->name = D_0c097868;
        D_0c175fd4.tail = e;
        D_0c1a5ff8++;
    }
    return e;
}

EVENT *nlSetEventBefore(unsigned int size, void (*func)(EVENT *e), EVENT *before)
{
    EVENT *e;

    if (size < 20) size = 20;
    if ((e = nlMalloc(size)) != 0) {
        e->next = before;
        if (before == D_0c175fd4.run) D_0c175fd4.run = e;
        if ((e->prev = before->prev) == 0) D_0c175fd4.head = e;
        else before->prev->next = e;
        before->prev = e;
        e->func = func;
        e->alloc = 0;
        e->name = D_0c097878;
        D_0c1a5ff8++;
    }
    return e;
}

EVENT *nlSetEventNext(unsigned int size, void (*func)(EVENT *e), EVENT *after)
{
    EVENT *e;

    if (size < 20) size = 20;
    if ((e = nlMalloc(size)) != 0) {
        e->prev = after;
        if (D_0c175fd4.w8 == after) D_0c175fd4.run = e;
        if ((e->next = after->next) == 0) D_0c175fd4.tail = e;
        else after->next->prev = e;
        after->next = e;
        e->func = func;
        e->alloc = 0;
        e->name = D_0c097888;
        D_0c1a5ff8++;
    }
    return e;
}

void nlCloseEvent(EVENT *e)
{
    void **a, **an;

    if (e) {
        if (e->next == 0) D_0c175fd4.tail = e->prev;
        else e->next->prev = e->prev;
        if (e->prev == 0) D_0c175fd4.head = e->next;
        else e->prev->next = e->next;
        if (e == D_0c175fd4.run) D_0c175fd4.run = e->next;
        for (a = e->alloc; a; a = an) {
            an = *a;
            nlFree(a);
            D_0c1a5ff4--;
        }
        nlFree(e);
        D_0c1a5ff8--;
    }
}

void nlExecuteEvent(void)
{
    EVENT *e;

    D_0c175fd4.run = D_0c175fd4.head;
    while ((e = D_0c175fd4.run) != 0) {
        D_0c175fd4.run = e->next;
        e->func(e);
    }
}

int nlEventNumber(void)
{
    return D_0c1a5ff8;
}

int nlWorkNumber(void)
{
    return D_0c1a5ff4;
}

/* Three functions Crazy Taxi 1 does not have: a list of small blocks that belong to one event. */
typedef struct work {
    struct work *next, *prev, **head;
    void (*func)(struct work **head, struct work *w);
} WORK;

WORK *FUN_0c019d08(WORK **head, unsigned int size, void (*func)(WORK **head, WORK *w))
{
    WORK *w;

    w = nlMalloc(size);
    if (w) {
        if (*head) (*head)->prev = w;
        w->next = *head;
        w->prev = 0;
        *head = w;
        w->head = head;
        w->func = func;
        D_0c1a5ff4++;
    }
    return w;
}

void FUN_0c019d4a(WORK *w)
{
    if (w) {
        if (*w->head == w) *w->head = w->next;
        if (w->prev) w->prev->next = w->next;
        if (w->next) w->next->prev = w->prev;
        nlFree(w);
        D_0c1a5ff4--;
    }
}

void FUN_0c019d88(WORK **head)
{
    WORK *w;

    for (w = *head; w; w = w->next)
        if (w->func) w->func(head, w);
}
