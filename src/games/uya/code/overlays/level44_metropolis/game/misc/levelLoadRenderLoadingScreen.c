extern void vaSetupGifPaging_Metropolis(int a0);
extern void levelLoadDrawScrollingLoadingBackdrop_Metropolis(void);
extern void levelLoadDrawPulsingLoadingText_Metropolis(void);
extern void vaDoGifPaging_Metropolis(void);
void levelLoadRenderLoadingScreen_Metropolis(void) {
    vaSetupGifPaging_Metropolis(1);
    levelLoadDrawScrollingLoadingBackdrop_Metropolis();
    levelLoadDrawPulsingLoadingText_Metropolis();
    vaDoGifPaging_Metropolis();
}
