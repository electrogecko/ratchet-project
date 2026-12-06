/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef struct {
    u8 pad0[6];
    short f6;
} ModelTable;
extern int D_00249000;
extern int D_002412AC;
extern ModelTable* D_00248FA0;
void gfxUpdateDynamicModelRotation_Metropolis(int, int);
void gfxDispatchDynamicModelDraw_Metropolis(int);
void gfxUpdateAndDrawDynamicModels_Metropolis(void) {
    int dt = D_002412AC - D_00249000;
    int i;
    if (dt >= 3) {
        dt = 2;
    }
    for (i = 0; i < D_00248FA0->f6; i++) {
        gfxUpdateDynamicModelRotation_Metropolis(i, dt);
        gfxDispatchDynamicModelDraw_Metropolis(i);
    }
    D_00249000 = D_002412AC;
}
