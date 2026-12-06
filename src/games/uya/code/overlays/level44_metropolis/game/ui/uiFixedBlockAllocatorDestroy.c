/* shelf-compile-profile: opt_stack_nosplit */
typedef struct { void* f0; } FixedAlloc;
extern void* D_00245F78;
void cppOperatorDeleteNoop_Metropolis(void*);
void uiFixedBlockAllocatorDestroy_Metropolis(FixedAlloc* a0, int a1) {
    a0->f0 = &D_00245F78;
    if (a1 & 1) {
        cppOperatorDeleteNoop_Metropolis(a0);
    }
}
