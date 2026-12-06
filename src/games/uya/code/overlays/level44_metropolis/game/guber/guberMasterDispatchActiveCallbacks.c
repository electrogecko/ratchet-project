/* shelf-compile-profile: opt_stack_nosplit */
typedef struct Master {
    int f0;
    struct Master* f4;
    int f8;
    struct { int f0; int f4; int f8; int fc; void (*f10)(struct Master*); }* f12;
} Master;
extern Master* D_00249520[8];
void guberMasterDispatchActiveCallbacks_Metropolis(void) {
    int i;
    for (i = 0; i < 8; i++) {
        Master* p = D_00249520[i];
        while (p != 0) {
            Master* cur = p;
            p = p->f4;
            cur->f12->f10(cur);
        }
    }
}
