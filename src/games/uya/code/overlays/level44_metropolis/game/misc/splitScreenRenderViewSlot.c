extern int D_00241298, D_00248614, D_001A5990[];
extern void (*D_002480C0[])(void), (*D_002480D0[])(void);
extern int D_002490B8[], D_002490C8[], D_002490D8[], D_00249118[];
extern int D_002490E8[], D_002490F8[], D_00249108[];
extern int D_00249064, D_00249068, D_00249074, D_0024909C;
extern int D_00249090, D_00249094, D_00249098;
extern float D_002481CC, D_00247E90[4];
extern void vaRefreshViewPlayerMobyFlags_Metropolis(void);
extern void renderApplyViewportLayout_Metropolis(int);
extern void renderFrameViewPass_Metropolis(int);
extern void gfxWaitFrameDmaMask_Metropolis(int);
extern void gfxFlushFrameDmaBuffer_Metropolis(void);
extern void gfxSwapFrameDmaBuffer_Metropolis(void);

void splitScreenRenderViewSlot_Metropolis(int index, int layout, int keep, int defer)
{
    float before;

    D_00241298 = index;
    vaRefreshViewPlayerMobyFlags_Metropolis();
    if (D_002480C0[index])
        D_002480C0[index]();
    renderApplyViewportLayout_Metropolis(layout);
    if (!keep)
        D_00248614 = 1;

    /* Select the render state saved for this view. */
    D_00249064 = D_002490B8[D_00241298];
    D_00249068 = D_002490C8[D_00241298];
    D_00249074 = D_002490D8[D_00241298];
    D_0024909C = D_00249118[D_00241298];
    D_00249090 = D_002490E8[D_00241298];
    D_00249094 = D_002490F8[D_00241298];
    D_00249098 = D_00249108[D_00241298];

    before = *(volatile unsigned *)0x10000800 / (D_001A5990[0] ? 11520.f : 9600.f);
    renderFrameViewPass_Metropolis(index);
    D_00247E90[index] = D_002481CC - before;

    D_002490E8[D_00241298] = D_00249090;
    D_002490F8[D_00241298] = D_00249094;
    D_00249108[D_00241298] = D_00249098;

    if (D_00241298) {
        D_00249064 = D_002490B8[0];
        D_00249068 = D_002490C8[0];
        D_00249074 = D_002490D8[0];
        D_0024909C = D_00249118[0];
        D_00249090 = D_002490E8[0];
        D_00249094 = D_002490F8[0];
        D_00249098 = D_00249108[0];
    }

    if (!defer) {
        gfxWaitFrameDmaMask_Metropolis(1);
        gfxFlushFrameDmaBuffer_Metropolis();
        gfxSwapFrameDmaBuffer_Metropolis();
    }
    if (D_002480D0[index])
        D_002480D0[index]();
}
