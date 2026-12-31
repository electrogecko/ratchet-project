// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern void *g_mobyAnimBlendOwner[], *g_mobyAnimBlendAux[];

void mobyAnimBlendRegistryClear_Metropolis(void)
{
    int i;
    for (i = 0; i < 16; ++i) {
        g_mobyAnimBlendOwner[i] = 0;
        g_mobyAnimBlendAux[i] = 0;
    }
}
