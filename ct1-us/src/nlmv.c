/* @unit 0C07B5A0-0C07C690 +r28 -align16 -round=zero -size -extra=a=400 -macsave=1 +asmfunc=nlMvObjPutSub,nlMvPutModel,nlMvCalcEdgeA,nlMvCalcEdgeB,nlMvClipEdge,nlMvPutPolygon,nlMvPutFaceClip,nlMvPutStrip,nlMvSendTriangle +dsym=0C148888 +abs=_mv_edge_use=0C2B4B14,_mv_face_light=0C2B4B18,_mv_far=0C2B4B04,_mv_far_cut=0C2B4B10,_mv_first_param=0C2B4B4C,_mv_last_param=0C2B4B54,_mv_light=0C2B4B20,_mv_light_point=0C2B4B30,_mv_near=0C2B4B00,_mv_near_cut=0C2B4B0C,_mv_shift=0C2B4B40,_mv_side_cut=0C2B4B08,_mv_started=0C2B4B2C,_mv_write=0C2B4B3C,_nl_list=0C2B615C,_nl_near_clip=0C2B507C */
/* nlmv: the NAOMI library's modifier volumes (shadows). Each model has faces with a normal, and strips: the edges between two faces.
   Every edge that one lit face owns alone becomes a side of the volume, and the lit faces and their shifted copies close it. 
   The original instructions stay in place for the functions named in +asmfunc: their C does the same work, but its registers
   differ. SHC 5.0 release 28 with -align16 built this library. */

typedef short Sint16;
typedef unsigned short Uint16;
typedef int Sint32;
typedef unsigned int Uint32;

typedef struct {
    float x, y, z;
} VEC3;

/* a corner on the screen. w is 1/z, or -1 behind the near plane */
typedef struct {
    float x, y, z;
    union {
        float f;
        Sint32 i;
        Uint32 u;
    } w;
} MVVERTEX;

typedef struct {
    VEC3 normal;
    Sint16 vertex[3];
    Sint16 edge[3];
} MVFACE;

typedef struct {
    Sint16 a, b;
} MVEDGE;

typedef struct {
    VEC3 *vertices;
    MVEDGE *edges;
    MVFACE *faces;
    Sint16 nvertices;
    Sint16 nedges;
    Sint16 nfaces;
} MVMODEL;

/* flags bit 0: light is a point, else a direction */
typedef struct {
    Uint32 flags;
    Sint32 max_vertices;
    Sint32 max_faces;
    Sint32 max_edges;
    Sint32 shadow;
    float length;
    VEC3 light;
} MVWORK;

typedef struct {
    Uint32 word[2];
} MVPARAM;

typedef struct {
    Uint32 pad;
    Uint32 write;
} MVLIST;

typedef struct {
    Uint32 attr;
    Uint32 pad[18];
    Sint32 size;
} POLYGON;

typedef void (*FACESENDER)(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge);

extern void kmSetCheapShadowMode(Sint32 mode);
extern void kmUseAnotherModifier(Sint32 mode);
extern void nlMakeFastModelProjectMatrix(void);
extern void nlMakeFastModelProjectMatrixVM(void);
extern void nlPushMatrix(void *matrix);
extern void nlPopMatrix(Sint32 count);
extern void nlTransposeMatrix(void);
extern void nlInvertMatrix(void *matrix);
extern void nlGetMatrix(float *matrix);
extern void nlLoadMatrix(float *matrix);
extern void nlCalcVector(VEC3 *from, VEC3 *to);
extern void nlCalcPoint(VEC3 *from, VEC3 *to);
extern void nlSubVector3op(VEC3 *to, VEC3 *a, VEC3 *b);
extern void nlScaleUnitVector(VEC3 *from, VEC3 *to, float length);
extern float nlInnerProduct(VEC3 *a, VEC3 *b);

extern float nl_near_clip;
extern MVLIST *nl_list;

extern MVVERTEX *mv_near;
extern MVVERTEX *mv_far;
extern MVVERTEX *mv_side_cut;
extern MVVERTEX *mv_near_cut;
extern MVVERTEX *mv_far_cut;
extern signed char *mv_edge_use;
extern VEC3 *mv_face_light;
extern VEC3 mv_light;
extern Sint32 mv_started;
extern VEC3 mv_light_point;
extern Uint32 *mv_write;
extern VEC3 mv_shift;
extern MVPARAM mv_first_param;
extern MVPARAM mv_last_param;

static void nlMvObjPutSub(MVMODEL **models, MVWORK *work, void (*project)(void));
static void nlMvLoadFlatMatrix(void);
static void nlMvPutModel(MVMODEL *model, MVWORK *work);
static void nlMvCalcEdgeA(VEC3 *vertex, Sint32 count, MVWORK *work);
static void nlMvCalcEdgeB(VEC3 *vertex, Sint32 count, MVWORK *work);
static void nlMvClipEdge(MVVERTEX *a, MVVERTEX *b, MVVERTEX *cut);
static void nlMvPutPolygon(MVFACE *face, Sint32 count, MVEDGE *edges, MVWORK *work);
static void nlMvPutFaceClip(Sint32 near_mask, Sint32 far_mask, Sint16 *vertex, Sint16 *edge);
static Sint32 nlMvGetFaceVerts(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge);
void nlMvSendFace1(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge);
void nlMvSendFace2(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge);
void nlMvSendFace3(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge);
void nlMvSendFace4(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge);
void nlMvSendFace5(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge);
void nlMvSendFace6(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge);
void nlMvSendFace7(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge);
void nlMvDummy(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge);
static void nlMvPutStrip(MVEDGE *edge, Sint32 count);
static void nlMvInitParam(void);
static void nlMvSendTriangle(MVVERTEX *a, MVVERTEX *b, MVVERTEX *c);
static void nlMvSendQuad(MVVERTEX *a, MVVERTEX *b, MVVERTEX *c, MVVERTEX *d);
static void nlMvSendFan3(MVVERTEX *a, MVVERTEX *b, MVVERTEX *c, MVVERTEX *d, MVVERTEX *e);
static void nlMvEndList(void);
static void nlMvChgObjPutPolAttr(POLYGON *polygon, Uint32 mask, Uint32 value);
static Sint32 nlMvChgIndexPolAttr(void *model, Uint32 mask, Uint32 value);

Sint32 mv_max_vertices = 0;
Sint32 mv_max_faces = 0;
Sint32 mv_max_edges = 0;

/* one sender for each set of corners behind the near plane */
FACESENDER mv_senders[8] = {
    nlMvSendFace1, nlMvSendFace6, nlMvSendFace4, nlMvSendFace3, nlMvSendFace2, nlMvSendFace5, nlMvSendFace7, nlMvDummy,
};

void nlMvSetWorkBuffer(char *buffer, MVWORK *work)
{
    Sint32 offset;
    Sint32 vertices;
    Sint32 faces;
    Sint32 edges;

    mv_max_vertices = work->max_vertices;
    mv_max_faces = work->max_faces;
    mv_max_edges = work->max_edges;
    vertices = work->max_vertices * sizeof(MVVERTEX);
    faces = work->max_faces * sizeof(MVVERTEX);
    edges = work->max_edges * sizeof(VEC3);
    offset = 0;
    mv_near = (MVVERTEX *)((Uint32)buffer + offset);
    offset += vertices;
    mv_far = (MVVERTEX *)((Uint32)buffer + offset);
    offset += vertices;
    mv_side_cut = (MVVERTEX *)((Uint32)buffer + offset);
    offset += vertices;
    mv_near_cut = (MVVERTEX *)((Uint32)buffer + offset);
    offset += faces;
    mv_far_cut = (MVVERTEX *)((Uint32)buffer + offset);
    offset += faces;
    mv_face_light = (VEC3 *)((Uint32)buffer + offset);
    offset += edges;
    mv_edge_use = (signed char *)((Uint32)buffer + offset);
    kmSetCheapShadowMode(work->shadow);
    nlMvInitParam();
    kmUseAnotherModifier(1);
}

void nlMvObjPut(MVMODEL **models, MVWORK *work)
{
    nlMvObjPutSub(models, work, nlMakeFastModelProjectMatrix);
}

void nlMvObjPutUseViewMatrix(MVMODEL **models, MVWORK *work)
{
    nlMvObjPutSub(models, work, nlMakeFastModelProjectMatrixVM);
}

static void nlMvObjPutSub(MVMODEL **models, MVWORK *work, void (*project)(void))
{
    float length;

    nlPushMatrix(0);
    kmSetCheapShadowMode(work->shadow);
    mv_light.x = work->light.x;
    mv_light.y = work->light.y;
    mv_light.z = work->light.z;
    nlTransposeMatrix();
    nlCalcVector(&mv_light, &mv_light);
    nlTransposeMatrix();
    if (work->flags & 1) {
        nlPushMatrix(0);
        nlInvertMatrix(0);
        nlCalcPoint(&work->light, &mv_light_point);
        nlPopMatrix(1);
    }
    project();
    nlMvLoadFlatMatrix();
    if (!(work->flags & 1)) {
        length = -work->length;
        mv_shift.x = mv_light.x * length;
        mv_shift.y = mv_light.y * length;
        mv_shift.z = mv_light.z * length;
        nlCalcVector(&mv_shift, &mv_shift);
    }
    while (*models) {
        mv_started = 0;
        nlMvPutModel(*models++, work);
    }
    nlPopMatrix(1);
}

/* the third column becomes the fourth, so a point's z is its depth */
static void nlMvLoadFlatMatrix(void)
{
    struct {
        float m[16];
    } m;

    nlGetMatrix((float *)&m);
    m.m[2] = m.m[3];
    m.m[6] = m.m[7];
    m.m[10] = m.m[11];
    m.m[14] = m.m[15];
    nlLoadMatrix((float *)&m);
}

#pragma inline(nlMvClearEdgeUse, nlMvCalcFaceLight)

static void nlMvClearEdgeUse(Sint32 count)
{
    Sint32 i;
    Sint32 words;
    Uint32 *use = (Uint32 *)mv_edge_use;

    words = (Uint32)count >> 2;
    if (count & 3) {
        words++;
    }
    for (i = 0; i < words; i++) {
        *use++ = 0;
    }
}

static void nlMvCalcFaceLight(VEC3 *vertices, MVFACE *face, Sint32 count)
{
    VEC3 *light = mv_face_light;
    VEC3 *vertex;
    float x = mv_light_point.x;
    float y = mv_light_point.y;
    float z = mv_light_point.z;

    count++;
    while (--count) {
        vertex = &vertices[face->vertex[0]];
        light->x = x - vertex->x;
        light->y = y - vertex->y;
        light->z = z - vertex->z;
        face++;
        light++;
    }
}

static void nlMvPutModel(MVMODEL *model, MVWORK *work)
{
    nlMvClearEdgeUse(model->nedges);
    if (!(work->flags & 1)) {
        nlMvCalcEdgeA(model->vertices, model->nvertices, work);
    } else {
        nlMvCalcFaceLight(model->vertices, model->faces, model->nfaces);
        nlMvCalcEdgeB(model->vertices, model->nvertices, work);
    }
    nlMvPutPolygon(model->faces, model->nfaces, model->edges, work);
    nlMvPutStrip(model->edges, model->nedges);
    nlMvEndList();
}

static void nlMvCalcEdgeA(VEC3 *vertex, Sint32 count, MVWORK *work)
{
    MVVERTEX *a = mv_near;
    MVVERTEX *b = mv_far;
    MVVERTEX *cut = mv_side_cut;
    VEC3 unused;
    float near_z = nl_near_clip;
    Sint32 i;

    for (i = 0; i < count; i++) {
        nlCalcPoint(vertex, (VEC3 *)a);
        b->x = a->x + mv_shift.x;
        b->y = a->y + mv_shift.y;
        b->z = a->z + mv_shift.z;
        if (near_z > a->z) {
            a->w.f = -1.0f;
        } else {
            a->w.f = 1.0f / a->z;
        }
        if (near_z > b->z) {
            b->w.f = -1.0f;
        } else {
            b->w.f = 1.0f / b->z;
        }
        nlMvClipEdge(a, b, cut);
        a++;
        cut++;
        vertex++;
        b++;
    }
}

static void nlMvCalcEdgeB(VEC3 *vertex, Sint32 count, MVWORK *work)
{
    MVVERTEX *a = mv_near;
    MVVERTEX *b = mv_far;
    MVVERTEX *cut = mv_side_cut;
    float length = work->length;
    VEC3 unused;
    float near_z = nl_near_clip;
    Sint32 i;

    for (i = 0; i < count; i++) {
        nlSubVector3op(&mv_shift, vertex, &mv_light_point);
        nlScaleUnitVector(&mv_shift, &mv_shift, length);
        nlCalcVector(&mv_shift, &mv_shift);
        nlCalcPoint(vertex, (VEC3 *)a);
        b->x = a->x + mv_shift.x;
        b->y = a->y + mv_shift.y;
        b->z = a->z + mv_shift.z;
        if (near_z > a->z) {
            a->w.f = -1.0f;
        } else {
            a->w.f = 1.0f / a->z;
        }
        if (near_z > b->z) {
            b->w.f = -1.0f;
        } else {
            b->w.f = 1.0f / b->z;
        }
        nlMvClipEdge(a, b, cut);
        a++;
        cut++;
        vertex++;
        b++;
    }
}

/* where the line from b to a goes through the near plane */
static void nlMvClipEdge(MVVERTEX *a, MVVERTEX *b, MVVERTEX *cut)
{
    float z;
    float t;

    if ((*(Sint32 *)&a->w ^ *(Sint32 *)&b->w) >= 0) {
        cut->w.f = -1.0f;
    } else {
        z = nl_near_clip;
        t = 1.0f / (a->z - b->z);
        cut->w.f = 1.0f / z;
        cut->z = z;
        z = (z - b->z) * t;
        cut->x = b->x + (a->x - b->x) * z;
        cut->y = b->y + (a->y - b->y) * z;
    }
}

static void nlMvPutPolygon(MVFACE *face, Sint32 count, MVEDGE *edges, MVWORK *work)
{
    VEC3 *point_light = mv_face_light;
    VEC3 *light = &mv_light;
    VEC3 **which;
    Sint16 *index;
    Sint32 i;
    Sint32 k;
    Sint32 a;
    Sint32 b;
    Sint32 near_mask;
    Sint32 far_mask;
    signed char *use;

    which = &light;
    if (work->flags & 1) {
        which = &point_light;
    }
    while (count > 0) {
        if (nlInnerProduct(&face->normal, *which) < 0.0f) {
            index = face->edge;
            i = 3;
            do {
                k = *index++;
                use = &mv_edge_use[k];
                if (*use) {
                    *use = 2;
                } else {
                    *use = 1;
                    a = edges[k].a;
                    b = edges[k].b;
                    nlMvClipEdge(&mv_near[a], &mv_near[b], &mv_near_cut[k]);
                    nlMvClipEdge(&mv_far[a], &mv_far[b], &mv_far_cut[k]);
                }
            } while (--i);
            near_mask = nlMvGetFaceVerts(mv_near, face->vertex, mv_near_cut, face->edge);
            far_mask = nlMvGetFaceVerts(mv_far, face->vertex, mv_far_cut, face->edge);
            if (near_mask | far_mask) {
                nlMvPutFaceClip(near_mask, far_mask, face->vertex, face->edge);
            }
        }
        face++;
        count--;
        point_light++;
    }
}

/* the piece of the near plane that closes the volume */
static void nlMvPutFaceClip(Sint32 near_mask, Sint32 far_mask, Sint16 *vertex, Sint16 *edge)
{
    MVVERTEX *side = mv_side_cut;
    MVVERTEX *b = mv_far_cut;
    MVVERTEX *a;

    if (near_mask == 0) {
        if (far_mask == 7) {
            nlMvSendTriangle(&side[vertex[0]], &side[vertex[1]], &side[vertex[2]]);
        } else {
            nlMvGetFaceVerts(side, vertex, b, edge);
        }
        return;
    }
    if (near_mask == 7) {
        if (far_mask == 7) {
            return;
        }
        if (far_mask == 0) {
            nlMvSendTriangle(&side[vertex[0]], &side[vertex[1]], &side[vertex[2]]);
        } else {
            nlMvGetFaceVerts(side, vertex, b, edge);
        }
        return;
    }
    a = mv_near_cut;
    if (far_mask == 0 || far_mask == 7) {
        nlMvGetFaceVerts(side, vertex, a, edge);
        return;
    }
    if (near_mask == far_mask) {
        switch (near_mask) {
        case 3:
        case 4:
            nlMvSendQuad(&a[edge[0]], &a[edge[2]], &b[edge[2]], &b[edge[0]]);
            break;
        case 2:
        case 5:
            nlMvSendQuad(&a[edge[1]], &a[edge[0]], &b[edge[0]], &b[edge[1]]);
            break;
        case 1:
        case 6:
            nlMvSendQuad(&a[edge[2]], &a[edge[1]], &b[edge[1]], &b[edge[2]]);
            break;
        }
        return;
    }
    if (near_mask & 4) {
        near_mask = ~near_mask & 7;
        far_mask = ~far_mask & 7;
    }
    switch (near_mask) {
    case 1:
        if (far_mask == 3) {
            nlMvSendFan3(&a[edge[2]], &a[edge[1]], &side[vertex[1]], &b[edge[0]], &b[edge[2]]);
        } else {
            nlMvSendFan3(&a[edge[1]], &a[edge[2]], &side[vertex[0]], &b[edge[0]], &b[edge[1]]);
        }
        break;
    case 2:
        if (far_mask == 3) {
            nlMvSendFan3(&a[edge[0]], &a[edge[1]], &side[vertex[2]], &b[edge[2]], &b[edge[0]]);
        } else {
            nlMvSendFan3(&a[edge[1]], &a[edge[0]], &side[vertex[0]], &b[edge[2]], &b[edge[1]]);
        }
        break;
    case 3:
        if (far_mask == 2) {
            nlMvSendFan3(&a[edge[0]], &a[edge[2]], &side[vertex[2]], &b[edge[1]], &b[edge[0]]);
        } else {
            nlMvSendFan3(&a[edge[2]], &a[edge[0]], &side[vertex[1]], &b[edge[1]], &b[edge[2]]);
        }
        break;
    }
}

static Sint32 nlMvGetFaceVerts(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge)
{
    Sint32 mask = 0;
    Sint32 i;

    for (i = 0; i < 3; i++) {
        mask <<= 1;
        mask |= vertex[index[i]].w.u >> 31;
    }
    mv_senders[mask](vertex, index, cut, edge);
    return mask;
}

void nlMvSendFace1(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge)
{
    nlMvSendTriangle(&vertex[index[0]], &vertex[index[1]], &vertex[index[2]]);
}

void nlMvSendFace2(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge)
{
    nlMvSendQuad(&cut[edge[0]], &vertex[index[1]], &vertex[index[2]], &cut[edge[2]]);
}

void nlMvSendFace3(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge)
{
    nlMvSendTriangle(&vertex[index[0]], &cut[edge[0]], &cut[edge[2]]);
}

void nlMvSendFace4(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge)
{
    nlMvSendQuad(&cut[edge[1]], &vertex[index[2]], &vertex[index[0]], &cut[edge[0]]);
}

void nlMvSendFace5(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge)
{
    nlMvSendTriangle(&vertex[index[1]], &cut[edge[1]], &cut[edge[0]]);
}

void nlMvSendFace6(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge)
{
    nlMvSendQuad(&cut[edge[2]], &vertex[index[0]], &vertex[index[1]], &cut[edge[1]]);
}

void nlMvSendFace7(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge)
{
    nlMvSendTriangle(&vertex[index[2]], &cut[edge[2]], &cut[edge[1]]);
}

void nlMvDummy(MVVERTEX *vertex, Sint16 *index, MVVERTEX *cut, Sint16 *edge)
{
}

/* the side between an edge and its shifted copy, cut at the near plane */
static void nlMvPutStrip(MVEDGE *edge, Sint32 count)
{
    signed char *use = mv_edge_use;
    MVVERTEX *near_cut = mv_near_cut;
    MVVERTEX *far_cut = mv_far_cut;
    MVVERTEX *point[5];
    Sint16 *corner;
    Sint32 a;
    Sint32 b;
    Sint32 n;
    Sint32 last;
    Sint32 near_b;
    Sint32 far_b;
    Sint32 far_a;

    while (count-- > 0) {
        if (*use == 1) {
            corner = (Sint16 *)edge;
            a = *corner++;
            b = *corner;
            n = 0;
            last = mv_near[a].w.i;
            if (last >= 0) {
                point[n++] = &mv_near[a];
            }
            near_b = mv_near[b].w.i;
            if ((last ^ near_b) < 0) {
                point[n++] = near_cut;
                last = near_b;
            }
            if (near_b >= 0) {
                point[n++] = &mv_near[b];
            }
            far_b = mv_far[b].w.i;
            if ((last ^ far_b) < 0) {
                point[n++] = &mv_side_cut[b];
                last = far_b;
            }
            if (far_b >= 0) {
                point[n++] = &mv_far[b];
            }
            far_a = mv_far[a].w.i;
            if ((last ^ far_a) < 0) {
                point[n++] = far_cut;
                last = far_a;
            }
            if (far_a >= 0) {
                point[n++] = &mv_far[a];
            }
            if ((last ^ mv_near[a].w.i) < 0) {
                point[n++] = &mv_side_cut[a];
            }
            if (n) {
                if (n == 3) {
                    nlMvSendTriangle(point[0], point[1], point[2]);
                } else if (n == 4) {
                    nlMvSendTriangle(point[0], point[1], point[2]);
                    nlMvSendTriangle(point[0], point[2], point[3]);
                } else {
                    if (n != 5) {
                        _builtin_trapa(48);
                    }
                    nlMvSendTriangle(point[0], point[1], point[2]);
                    nlMvSendTriangle(point[0], point[2], point[3]);
                    nlMvSendTriangle(point[0], point[3], point[4]);
                }
            }
        }
        edge++;
        use++;
        near_cut++;
        far_cut++;
    }
}

static void nlMvInitParam(void)
{
    MVPARAM *param;

    param = &mv_first_param;
    param->word[0] = 0x81000000;
    param->word[1] = 0;
    param = &mv_last_param;
    param->word[0] = 0x81000040;
    param->word[1] = 0x20000000;
}

#define QACR0 (*(Uint32 *)0xFF000038)
#define QACR1 (*(Uint32 *)0xFF00003C)

static void nlMvSendTriangle(MVVERTEX *a, MVVERTEX *b, MVVERTEX *c)
{
    Uint32 *p;
    float w;

    if (!mv_started) {
        mv_started = 1;
        p = (Uint32 *)nl_list->write;
        QACR0 = QACR1 = 12;
        p = (Uint32 *)(((Uint32)p & 0x03FFFFFF) | 0xE0000000);
        p[0] = mv_first_param.word[0];
        p[1] = mv_first_param.word[1];
        _builtin_prefetch(p);
        p += 8;
    } else {
        p = mv_write;
    }
    w = a->w.f;
    p[0] = 0xFFFFFFFF;
    ((float *)p)[1] = a->x * w;
    ((float *)p)[2] = a->y * w;
    ((float *)p)[3] = w;
    w = b->w.f;
    ((float *)p)[4] = b->x * w;
    ((float *)p)[5] = b->y * w;
    ((float *)p)[6] = w;
    w = c->w.f;
    ((float *)p)[7] = c->x * w;
    _builtin_prefetch(p);
    p += 8;
    ((float *)p)[0] = c->y * w;
    ((float *)p)[1] = w;
    _builtin_prefetch(p);
    p += 8;
    mv_write = p;
}

static void nlMvSendQuad(MVVERTEX *a, MVVERTEX *b, MVVERTEX *c, MVVERTEX *d)
{
    nlMvSendTriangle(a, b, c);
    nlMvSendTriangle(a, c, d);
}

static void nlMvSendFan3(MVVERTEX *a, MVVERTEX *b, MVVERTEX *c, MVVERTEX *d, MVVERTEX *e)
{
    nlMvSendTriangle(a, b, c);
    nlMvSendTriangle(a, c, d);
    nlMvSendTriangle(a, d, e);
}

static void nlMvEndList(void)
{
    Uint32 *p;
    Uint32 *list;
    MVPARAM *param;

    if (mv_started) {
        p = mv_write;
        _builtin_prefetch(p);
        p += 8;
        _builtin_prefetch(p);
        p -= 24;
        param = &mv_first_param;
        p[0] = param->word[0];
        p[1] = param->word[1];
        _builtin_prefetch(p);
        p += 8;
        param = &mv_last_param;
        p[0] = param->word[0];
        p[1] = param->word[1];
        _builtin_prefetch(p);
        p += 24;
        list = &nl_list->write;
        *list = (*list & 0xFC000000) | ((Uint32)p & 0x03FFFFFF);
    }
}

typedef struct {
    Sint32 type;
    Uint32 pad[5];
    POLYGON polygon[1];
} OBJMODEL;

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

    do {
        p = polygon;
        polygon++;
        if ((p->attr & mask) != mask) {
            p->attr = (p->attr & ~mask) | value;
        }
        polygon = (POLYGON *)((char *)polygon + p->size);
        more = polygon->attr;
    } while (more);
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
    return 0;
}
