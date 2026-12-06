/* shelf-compile-profile: opt_stack_nosplit */
typedef struct {
    int f0;
    int f4;
    void *f8;
} UiRefCounted;

extern void *D_00245D90;

void *uiRefCountedConstruct_Metropolis(UiRefCounted *a0) {
    a0->f0 = 0;
    a0->f8 = &D_00245D90;
    return a0;
}
