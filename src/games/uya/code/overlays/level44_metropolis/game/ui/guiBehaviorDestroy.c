/* shelf-compile-profile: opt_stack_nosplit */
typedef struct { int f0; void* f4; } GuiBehavior;
extern void* D_00245370;
void cppOperatorDeleteNoop_Metropolis(void*);
void guiBehaviorDestroy_Metropolis(GuiBehavior* a0, int a1) {
    a0->f4 = &D_00245370;
    if (a1 & 1) {
        cppOperatorDeleteNoop_Metropolis(a0);
    }
}
