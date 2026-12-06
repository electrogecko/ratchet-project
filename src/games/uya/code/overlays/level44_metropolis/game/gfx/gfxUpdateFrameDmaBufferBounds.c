/* shelf-compile-profile: shared */

extern unsigned int g_gfxFrameDmaBufs_Metropolis[];
extern unsigned int D_001DC960;

void gfxUpdateFrameDmaBufferBounds_Metropolis(void) {
    unsigned int end =
        (g_gfxFrameDmaBufs_Metropolis[*(int *)0x0024915c] + *(int *)0x00249158) & ~0x1fffu;
    unsigned int v = end - *(unsigned int *)0x00242aa0;
    *(unsigned int *)0x002481f4 = end - *(unsigned int *)0x00242aa4;
    *(unsigned int *)0x002481f8 = v - 8192;
    D_001DC960 = v;
}
