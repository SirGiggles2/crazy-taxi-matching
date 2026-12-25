/* @unit 0C07AB50-0C07AD26 +r28 -align16 -round=zero -extra=a=400 -macsave=1 */
/* Crazy Taxi 2: the same C as Crazy Taxi 1's file of this name.
   The end of nlmv.c: turn the shadow attribute of a model's polygons on or off. A file of its own until the functions in front of it
   match, because their length decides where the compiler puts the constants. */

/* names of these functions elsewhere in this repo */
typedef short Sint16;
typedef unsigned short Uint16;
typedef int Sint32;
typedef unsigned int Uint32;

typedef struct {
    Uint32 attr;
    Uint32 pad[18];
    Sint32 size;
} POLYGON;

typedef struct {
    Sint32 type;
    Uint32 pad[5];
    POLYGON polygon[1];
} OBJMODEL;

static void nlMvChgObjPutPolAttr(POLYGON *polygon, Uint32 mask, Uint32 value);
static Sint32 nlMvChgIndexPolAttr(void *model, Uint32 mask, Uint32 value);

void nlMvSetShadowObjPutPol(OBJMODEL *model)
{
    if (model->type >= 0 && model->polygon[0].attr) {
        nlMvChgObjPutPolAttr(model->polygon, 0xC0, 0x80);
    }
}

void nlMvNotShadowObjPutPol(OBJMODEL *model)
{
    if (model->type >= 0 && model->polygon[0].attr) {
        nlMvChgObjPutPolAttr(model->polygon, 0xC0, 0);
    }
}

static void nlMvChgObjPutPolAttr(POLYGON *polygon, Uint32 mask, Uint32 value)
{
    POLYGON *p;
    Uint32 more;

    while (1) {
        p = polygon;
        polygon++;
        if ((p->attr & mask) != mask) {
            p->attr = (p->attr & ~mask) | value;
        }
        polygon = (POLYGON *)((char *)polygon + p->size);
        more = polygon->attr;
        if (more == 0) {
            break;
        }
    }
}

typedef struct INDEXNODE {
    Uint32 flags;
    void *model;
    Uint32 pad[9];
    struct INDEXNODE *child;
    struct INDEXNODE *sibling;
} INDEXNODE;

void nlMvSetShadowIndexPol(INDEXNODE *node)
{
    if (node->model) {
        if (nlMvChgIndexPolAttr(node->model, 0xC0, 0x80)) {
            while (1) {
            }
        }
    }
    if (node->child) {
        nlMvSetShadowIndexPol(node->child);
    }
    if (node->sibling) {
        nlMvSetShadowIndexPol(node->sibling);
    }
}

void nlMvNotShadowIndexPol(INDEXNODE *node)
{
    if (node->model) {
        nlMvChgIndexPolAttr(node->model, 0xC0, 0);
    }
    if (node->child) {
        nlMvNotShadowIndexPol(node->child);
    }
    if (node->sibling) {
        nlMvNotShadowIndexPol(node->sibling);
    }
}

typedef struct {
    Uint32 pad[3];
    Sint16 *chunks;
} INDEXMODEL;

static Sint32 nlMvChgIndexPolAttr(void *model, Uint32 mask, Uint32 value)
{
    Sint16 *chunk;
    Sint32 type;
    Uint32 *p;
    Uint32 size;

    chunk = ((INDEXMODEL *)model)->chunks;
    while (1) {
        type = *chunk++;
        if (type < 0) {
            return 0;
        }
        switch ((unsigned char)type) {
        case 8: case 9: case 10: case 11:
            chunk++;
        case 0:
            break;
        case 2: case 3: case 4: case 5: case 6: case 7:
            size = (Uint16)*chunk++;
            p = (Uint32 *)chunk;
            chunk = (Sint16 *)((char *)chunk + size);
            if ((*p & mask) != mask) {
                *p = (*p & ~mask) | value;
            }
            break;
        case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21:
        case 24: case 25: case 26: case 27: case 28: case 29:
            size = (Uint16)*chunk++;
            chunk = (Sint16 *)((char *)chunk + size);
            break;
        default:
            return -1;
        }
    }
    return 0;           /* never reached, but the code is not the same without it */
}
