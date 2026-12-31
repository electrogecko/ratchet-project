// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DAB38

extern int D_0033FB30[30][3];
extern int D_001DAB38;

void family2ActorTargetEnsureSearchTableInit_Metropolis(void)
{
    if (!D_001DAB38) {
        int (*p)[3];
        p = D_0033FB30;
        do {
            (*p)[0] = -1;
            (*p)[1] = -1;
            (*p)[2] = -1;
            ++p;
        } while ((int)p < (int)(D_0033FB30 + 30));
        D_001DAB38 = 1;
    }
}
