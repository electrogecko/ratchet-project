/* shelf-compile-profile: opt_stack_nosplit */
typedef struct {
    void *f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
} UiFixedBlockAllocator;

extern void *D_00245F60;

void *uiFixedBlockAllocatorConstruct_Metropolis(UiFixedBlockAllocator *a0) {
    a0->f4 = 0;
    a0->f0 = &D_00245F60;
    a0->f8 = 0;
    a0->fc = 0;
    a0->f18 = 0;
    a0->f10 = 0;
    a0->f14 = 0;
    return a0;
}
