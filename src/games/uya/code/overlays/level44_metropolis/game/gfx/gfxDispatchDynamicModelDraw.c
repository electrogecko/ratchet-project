/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    u8 pad0[2];
    u16 f2;
} Model;
typedef struct {
    u8 pad0[6];
    short f6;
    u8 pad8[0x18];
    Model* f20[1];
} ModelTable;
extern ModelTable* D_00248FA0;
void gfxDrawDynamicModelAlphaList_Metropolis(Model*);
void gfxDrawDynamicModelOpaqueList_Metropolis(Model*);
void gfxDispatchDynamicModelDraw_Metropolis(int a0) {
    ModelTable* t = D_00248FA0;
    if (a0 < t->f6) {
        Model* m = t->f20[a0];
        if (m->f2 & 1) {
            gfxDrawDynamicModelAlphaList_Metropolis(m);
        } else {
            gfxDrawDynamicModelOpaqueList_Metropolis(m);
        }
    }
}
