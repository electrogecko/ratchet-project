// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern unsigned D_0025B94C[];
extern unsigned g_gfxFrameDmaBufferSize_Metropolis;

int levelStreamResolveBackBufferOffset_Metropolis(unsigned offset, char **out)
{
    if (offset > 0x40000) {
        *out = 0;
        return -1;
    }
    *out = (char *)(D_0025B94C[0] + g_gfxFrameDmaBufferSize_Metropolis - offset);
    return 0;
}
