// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC960

extern unsigned int D_0024915C;
extern unsigned int g_gfxFrameDmaBufs_Metropolis[];
extern unsigned int D_00249150;
extern unsigned int g_gfxFrameDmaBufferSize_Metropolis;
extern unsigned int g_gfxFrameDmaReserveLow_Metropolis;
extern unsigned int D_00242AA4;
extern unsigned int D_002481F4;
extern unsigned int D_002481F8;
extern unsigned int D_001DC960;

void gfxSwapFrameDmaBuffer_Metropolis(void)
{
    unsigned int index = 1 - D_0024915C;
    unsigned int base = g_gfxFrameDmaBufs_Metropolis[index];
    /* Round the end down to the previous 8 KiB boundary. */
    unsigned int end = (base + g_gfxFrameDmaBufferSize_Metropolis) & ~8191U;
    unsigned int low = end - g_gfxFrameDmaReserveLow_Metropolis;

    D_0024915C = index;
    D_00249150 = base;
    D_002481F4 = end - D_00242AA4;
    D_002481F8 = low - 8192;
    D_001DC960 = low;
}
