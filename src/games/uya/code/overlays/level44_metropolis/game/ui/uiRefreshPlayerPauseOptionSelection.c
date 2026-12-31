// shelf-compile-profile: g16_opt_stack_eeas_loop6_g16
// shelf-hoist-only: D_1D8430 D_1D8440 D_001D84A0

extern int D_1D8430[4];
extern int D_1D8440[4];
extern int D_001D84A0;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int index);
extern int uiGetPreloadedImageMenuSelection_Metropolis(void *image);

void uiRefreshPlayerPauseOptionSelection_Metropolis(void)
{
    int index = 0;

    switch (uiGetActiveGroupIndex_Metropolis()) {
    case 0: index = 0; break;
    case 1: index = 1; break;
    case 2: index = 2; break;
    case 3: index = 3; break;
    }
    D_1D8430[uiGetActiveGroupIndex_Metropolis()] =
        uiGetPreloadedImageMenuSelection_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(index));
    if (D_1D8440[uiGetActiveGroupIndex_Metropolis()] != D_1D8430[uiGetActiveGroupIndex_Metropolis()])
        D_001D84A0 = 30;
    if (D_001D84A0)
        --D_001D84A0;
    D_1D8440[uiGetActiveGroupIndex_Metropolis()] = D_1D8430[uiGetActiveGroupIndex_Metropolis()];
}
