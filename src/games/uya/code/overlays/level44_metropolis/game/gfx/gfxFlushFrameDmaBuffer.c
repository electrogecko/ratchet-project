extern char *D_00249148[];
extern int *D_00249150, D_0024915C, D_00249160, D_00249158, D_001D9798;
extern int *func_13AB50(int);
extern void func_1264E0(int);
extern void func_13AE38(int *, char *);
extern void gfxWaitFrameDmaMask_Metropolis(int);
extern void gfxSwapFrameDmaBuffer_Metropolis(void);
extern void ResetTieLightingCache_Metropolis(void);

void gfxFlushFrameDmaBuffer_Metropolis(void)
{
    int size = (char *)D_00249150 - D_00249148[D_0024915C];
    int flush;
    int *channel;

    D_001D9798 |= 31;
    D_00249160 = size < D_00249160 ? D_00249160 : size;
    flush = size > D_00249158;

    if (!flush || !D_0024915C) {
        D_00249150[0] = 0x70000000;
        D_00249150[1] = 0;
        D_00249150[2] = 0;
        D_00249150[3] = 0;

        channel = func_13AB50(1);
        channel[0] |= 192;
        func_1264E0(0);
        func_13AE38(channel, D_00249148[D_0024915C]);

        if (flush) {
            gfxWaitFrameDmaMask_Metropolis(1);
            gfxSwapFrameDmaBuffer_Metropolis();
        }
    } else {
        /* Keep the reset store out of both branch delay slots. */
        __asm__ volatile ("" : : : "memory");
        D_001D9798 = 0;
        __asm__ volatile ("" : : : "memory");
        ResetTieLightingCache_Metropolis();
    }
}
