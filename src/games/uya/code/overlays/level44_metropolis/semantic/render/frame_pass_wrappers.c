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
void renderFullGameplayFramePass_Metropolis(void)
{
    g_renderFramePassFlags_Metropolis = 0x100FF;
    renderFrameViewPass_Metropolis(0);
}

/* renderMinimalGameplayFramePass  36 bytes / 9 instructions
 * contract : () -> void; renders view zero with policy word 0x50
 * confidence: high -- constant, store order, call, and return are direct
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none beyond neutral policy naming
 */
void renderMinimalGameplayFramePass_Metropolis(void)
{
    g_renderFramePassFlags_Metropolis = 0x50;
    renderFrameViewPass_Metropolis(0);
}

/* renderLevelStreamFadeFramePass  44 bytes / 11 instructions
 * contract : () -> void; queues blend preset zero then renders view zero with policy 0x7f
 * confidence: high -- both calls, arguments, intervening constant, and store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void renderLevelStreamFadeFramePass_Metropolis(void)
{
    renderQueueBlendStatePreset_Metropolis(0);
    g_renderFramePassFlags_Metropolis = 0x7F;
    renderFrameViewPass_Metropolis(0);
}

/* renderConditionalFullFramePass  92 bytes / 23 instructions
 * contract : () -> void; optionally renders a full pass, then always renders status prompt
 * confidence: high -- exact-one gate, copy/store order, calls, and unconditional prompt are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : nonzero permission values other than one deliberately do not render the frame
 *
 * ## THE PERMISSION RESULT MUST EQUAL EXACTLY ONE
 *
 * Only return value one queues blend preset zero, copies 0x245d54 to 0x245d4c, installs policy
 * 0x100ff, and renders view zero. Every other value skips the full pass. The status prompt runs on
 * both paths.
 */
void renderConditionalFullFramePass_Metropolis(void)
{
    if (modeOverlayCanRenderFullFrame_Metropolis() == 1) {
        renderQueueBlendStatePreset_Metropolis(0);
        g_renderFramePassFlags_Metropolis = 0x100FF;
        g_renderConditionalValue_Metropolis = g_renderConditionalSource_Metropolis;
        renderFrameViewPass_Metropolis(0);
    }
    modeOverlayRenderStatusPrompt_Metropolis();
}

/* renderOverlayFreezeFramePass  64 bytes / 16 instructions
 * contract : () -> void; queues blend, black alpha-128 overlay, then view-zero policy 0xf0
 * confidence: high -- all arguments, call order, policy store, and frame call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void renderOverlayFreezeFramePass_Metropolis(void)
{
    renderQueueBlendStatePreset_Metropolis(0);
    vaDrawScreenOverlay_Metropolis(0, 0, 0, 0x80);
    g_renderFramePassFlags_Metropolis = 0xF0;
    renderFrameViewPass_Metropolis(0);
}
