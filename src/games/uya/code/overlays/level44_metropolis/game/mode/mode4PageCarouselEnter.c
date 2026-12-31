extern int D_25B940[], D_2588C0[];
extern int D_00248048, D_00249158, D_00242AA0, D_00240474;
extern float D_00248050;
extern void gfxWaitFrameDmaMask_Metropolis(int mask);
extern void func_139E08(int);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void soundResetRuntimeState_Metropolis(void);

void mode4PageCarouselEnter_Metropolis(void)
{
    register int *base __asm__("$3");
    register int count __asm__("$8");
    register int end __asm__("$7");

    gfxWaitFrameDmaMask_Metropolis(1);
    func_139E08(0);

    base = D_25B940;
    count = D_00248048;
    __asm__ ("" : : "r"(base), "r"(count));
    end = D_00249158;
    D_00248048 = count + 1;
    D_2588C0[5] = end - 0x60000;
    D_2588C0[0] = base[3] + 0x60000;
    D_2588C0[1] = base[4] + 0x60000;
    D_2588C0[2] = D_2588C0[0] + 0xd0800;
    D_00242AA0 = 0x2000;
    /* Reuse the old buffer end as the page size after saving the offset. */
    D_00249158 = 0x60000;

    gfxResetFrameDmaDoubleBuffer_Metropolis();
    soundResetRuntimeState_Metropolis();
    D_2588C0[6] = D_00240474;
    D_00248050 = 1.0f;
}
