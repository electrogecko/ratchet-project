/* shelf-compile-profile: shared */

extern void gfxWaitFrameDmaMask_Metropolis(int);
extern void renderSelectDisplayBackend_Metropolis(void);
extern void renderInitGsDisplayPackets_Metropolis(int, int, int, int, int, int);
extern void loadingImageInitAllPackets_Metropolis(void);

void modeOverlayInitRenderPackets_Metropolis(void) {
    gfxWaitFrameDmaMask_Metropolis(1);
    renderSelectDisplayBackend_Metropolis();
    if (*(int *)0x00241520 != 0) {
        renderInitGsDisplayPackets_Metropolis(512, 416, 640, 448, 0, 0);
    } else {
        renderInitGsDisplayPackets_Metropolis(512, 416, 512, 448, 0, 0);
    }
    loadingImageInitAllPackets_Metropolis();
}
