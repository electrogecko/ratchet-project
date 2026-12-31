// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern void *D_00261028[256];

void mobyClearTrackedOverflowTable_Metropolis(void)
{
    int i;
    for (i = 255; i >= 0; --i) D_00261028[i] = 0;
}
