/* shelf-compile-profile: shared */

extern void renderQueueBlendStatePreset_Metropolis(int);
extern void vaDrawScreenOverlay_Metropolis(int, int, int, int);
extern void renderFrameViewPass_Metropolis(int);

void mode8RenderFrame_Metropolis(void) {
    renderQueueBlendStatePreset_Metropolis(0);
    vaDrawScreenOverlay_Metropolis(0, 0, 0, 128);
    if (*(short *)0x002491ce != 0) {
        *(int *)0x00248044 = 0x100ff;
    } else {
        *(int *)0x00248044 = 112;
    }
    renderFrameViewPass_Metropolis(0);
}
