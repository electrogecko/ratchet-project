// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DCDB8

extern int D_0024861C, D_00248618, D_001DCDB8;
extern void *D_28EAA0[];

void mobyClearClassInstanceBuckets_Metropolis(void)
{
    int i;
    for (i = D_0024861C; i < D_00248618; ++i) D_28EAA0[i] = 0;
    D_001DCDB8 = 0;
}
