// shelf-compile-profile: g32_opt_stack_eeas_loop6_g32
// shelf-hoist-only: D_1DCFD0 D_001DCFE4

extern int D_1DCFD0[5], D_001DCFE4;
extern void uiClearGroupHandlePointer_Metropolis(int *);

int *uiGetPlayerGroupHandle_Metropolis(int index)
{
    if (!D_001DCFE4) {
        int *p = D_1DCFD0;
        int i = 4;
        do {
            uiClearGroupHandlePointer_Metropolis(p);
            ++p;
        } while (--i != -1);
        D_001DCFE4 = 1;
    }
    return D_1DCFD0 + index;
}
