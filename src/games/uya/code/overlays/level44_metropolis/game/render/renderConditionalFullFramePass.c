/* shelf-compile-profile: shared */

extern int modeOverlayCanRenderFullFrame_Metropolis(void);
extern void renderQueueBlendStatePreset_Metropolis(int);
extern void renderFrameViewPass_Metropolis(int);
extern void modeOverlayRenderStatusPrompt_Metropolis(void);
extern int D_001DA4BC;

void renderConditionalFullFramePass_Metropolis(void) {
    if (modeOverlayCanRenderFullFrame_Metropolis() == 1) {
        renderQueueBlendStatePreset_Metropolis(0);
        *(int *)0x00248044 = 0x100ff;
        D_001DA4BC = *(int *)0x00245d54;
        renderFrameViewPass_Metropolis(0);
    }
    modeOverlayRenderStatusPrompt_Metropolis();
}
