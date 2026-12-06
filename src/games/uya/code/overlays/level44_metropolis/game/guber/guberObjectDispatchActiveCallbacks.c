/* shelf-compile-profile: opt_stack_nosplit */
typedef struct Obj {
    int f0;
    int f4;
    int f8;
    struct Obj* fc;
    int f10;
    struct { int f0; int f4; int f8; void (*fc)(struct Obj*); }* f14;
} Obj;
extern Obj* D_002494C0[8];
void guberObjectDispatchActiveCallbacks_Metropolis(void) {
    int i;
    for (i = 0; i < 8; i++) {
        Obj* p = D_002494C0[i];
        while (p != 0) {
            Obj* cur = p;
            p = p->fc;
            cur->f14->fc(cur);
        }
    }
}
