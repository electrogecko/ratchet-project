/* shelf-compile-profile: opt_stack_nosplit */
typedef struct { int f0; int f4; void* f8; } UiWidget;
extern void* D_00245D90;
void cppOperatorDeleteNoop_Metropolis(void*);
void uiWidgetDestroyBaseOrFree_Metropolis(UiWidget* a0, int a1) {
    a0->f8 = &D_00245D90;
    if (a1 & 1) {
        cppOperatorDeleteNoop_Metropolis(a0);
    }
}
