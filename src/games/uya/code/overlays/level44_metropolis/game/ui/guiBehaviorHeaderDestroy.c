/* shelf-compile-profile: opt_stack_nosplit */
typedef struct { void* f0; } GuiBehaviorHeader;
extern void* D_00245358;
void cppOperatorDeleteNoop_Metropolis(void*);
void guiBehaviorHeaderDestroy_Metropolis(GuiBehaviorHeader* a0, int a1) {
    a0->f0 = &D_00245358;
    if (a1 & 1) {
        cppOperatorDeleteNoop_Metropolis(a0);
    }
}
