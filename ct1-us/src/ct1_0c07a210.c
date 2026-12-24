/* @unit 0C07A210-0C07A390 -align16 -round=zero -macsave=1 +abs=_nl_mv_mode=0C2B4A50,_nl_mv_closing=0C2B4A54,_nl_mv_param=0C2B05E8,_nl_mv_or=0C2B4DF8 +asmfunc=put_volume */
/* Models drawn as modifier volumes (shadows), closed or open. put_volume keeps its original instructions: the original keeps
   "open" on the stack and steps a pointer through the parameters, our C holds "open" in a register. */
typedef int Sint32;
typedef unsigned int Uint32;
typedef struct { Sint32 gflags; Uint32 pad[5]; Uint32 list; } OBJ;
extern Sint32 nl_mv_mode, nl_mv_closing;
extern Uint32 nl_mv_param[], nl_mv_or;
extern void kmSetCheapShadowMode(Sint32);
extern void nlMakeModelProjectMatrix_objput(void);
extern void nlMakeModelViewProjectMatrix_objput(void);
extern void nlObjPutMVAsm(OBJ *, Uint32 *, Sint32, Sint32);
extern void nlPopMatrix(Sint32);
void nlObjPutMvSetMode(Sint32 mode);
void nlObjPutMvSetClosingMode(Sint32 mode);
static void put_volume(OBJ *obj, Sint32 open);
void nlObjPutMvInit(Sint32 v)
{
    kmSetCheapShadowMode(v);
    nlObjPutMvSetMode(1);
    nlObjPutMvSetClosingMode(1);
}
void nlObjPutMvSetIntensity(Sint32 v) { kmSetCheapShadowMode(v); }
void nlObjPutMvSetMode(Sint32 mode)
{
    if (mode != 2) mode = 1;
    nl_mv_mode = mode << 29;
}
Sint32 nlObjPutMvGetMode(void) { return nl_mv_mode >> 29; }
void nlObjPutMvSetClosingMode(Sint32 mode)
{
    if (mode != -1) mode = 1;
    nl_mv_closing = mode;
}
Sint32 nlObjPutMvGetClosingMode(void) { return nl_mv_closing; }
void nlObjPutMvClosedVolume(OBJ *obj) { nlMakeModelProjectMatrix_objput(); put_volume(obj, 0); }
void nlObjPutMvOpenedVolume(OBJ *obj) { nlMakeModelProjectMatrix_objput(); put_volume(obj, -1); }
void nlObjPutMvClosedVolumeV(OBJ *obj) { nlMakeModelViewProjectMatrix_objput(); put_volume(obj, 0); }
void nlObjPutMvOpenedVolumeV(OBJ *obj) { nlMakeModelViewProjectMatrix_objput(); put_volume(obj, -1); }
static void put_volume(OBJ *obj, Sint32 open)
{
    Uint32 list = obj->list;
    if (obj->gflags >= 0 && list) {
        *(volatile Uint32 *)0xFF000038 = 12;
        *(volatile Uint32 *)0xFF00003C = 12;
        nl_mv_param[0] = ((list | nl_mv_or) & 0x30000) | 0x818C0000;
        nl_mv_param[1] = 0;
        nl_mv_param[2] = nl_mv_mode;
        nlObjPutMVAsm(obj, nl_mv_param, open, nl_mv_closing);
    }
    nlPopMatrix(1);
}
