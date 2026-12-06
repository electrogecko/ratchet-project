/* shelf-compile-profile: g8_opt_stack */

/* Render frame-pass policy wrappers (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_renderFramePassFlags_Metropolis;                              /* 0x248044 */
extern int g_renderConditionalValue_Metropolis;                            /* 0x245d4c */
extern int g_renderConditionalSource_Metropolis;                           /* 0x245d54 */
extern void renderFrameViewPass_Metropolis(int view);                      /* 0x44a408 */
extern void renderQueueBlendStatePreset_Metropolis(int preset);           /* 0x4590c8 */
extern int modeOverlayCanRenderFullFrame_Metropolis(void);                 /* 0x4598a0 */
extern void modeOverlayRenderStatusPrompt_Metropolis(void);                /* 0x459a40 */
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);    /* 0x44c880 */

/* renderFullGameplayFramePass  40 bytes / 10 instructions
 * contract : () -> void; renders view zero with policy word 0x100ff
 * confidence: high -- constant, delay-slot store, view argument, and call are direct
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : policy bits remain deliberately neutral rather than speculatively named
 */

extern void renderFullGameplayFramePass_Metropolis(void);
extern void renderMinimalGameplayFramePass_Metropolis(void);
extern void renderLevelStreamFadeFramePass_Metropolis(void);
extern void renderConditionalFullFramePass_Metropolis(void);

void renderOverlayFreezeFramePass_Metropolis(void)
{
    renderQueueBlendStatePreset_Metropolis(0);
    vaDrawScreenOverlay_Metropolis(0, 0, 0, 0x80);
    g_renderFramePassFlags_Metropolis = 0xF0;
    renderFrameViewPass_Metropolis(0);
}
