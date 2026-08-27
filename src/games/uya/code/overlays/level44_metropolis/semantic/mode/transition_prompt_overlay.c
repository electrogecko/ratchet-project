/* Transition prompt spinner and mode-request control (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_modeOverlayPromptResult_Metropolis;                        /* 0x1a4570 */
extern int g_modeOverlayCallbackType_Metropolis;                        /* 0x1a46bc */
extern int g_modeOverlayCallbackResult_Metropolis;                      /* 0x1a46c4 */
extern int g_modeOverlayCallbackGuard_Metropolis;                       /* 0x1a46cc */
extern int g_modeOverlayReloadRequested_Metropolis;                     /* 0x1a46dc */
extern unsigned short g_modeTransitionRequestLatched_Metropolis;        /* 0x200748 */
extern int g_modeCurrentGameplayMode_Metropolis;                        /* 0x2412a8 */
extern int g_modeOverlayState_Metropolis;                               /* 0x240578 */
extern unsigned int g_modeOverlayPromptFlags_Metropolis;                /* 0x24057c */
extern int g_modeTransitionPromptTimer_Metropolis;                      /* 0x247e88 */
extern int vaGSFrame_Metropolis;                                       /* 0x248048 */

extern int vaModeRequestChange_Metropolis(
    int mode, int push, int argA, int argB, unsigned char *ackFlag);
extern void vaSetupGifPaging_Metropolis(int mode);
extern void vaVU0_addGSRegister_Metropolis(
    unsigned int reg, unsigned long long value);
extern int hudTextureResolveFrameIndex_Metropolis(int messageId, int frameIndex);
extern void hudTextureDrawFrameQuad_Metropolis(
    int frameIndex, int x, int y, int width, int height, int alpha);
extern unsigned long long vaGetFrameTex_Metropolis(int frameIndex);
extern void hudTextureDrawFrameQuadRotated_Metropolis(
    float centerX, float centerY, float halfWidth, float halfHeight,
    float rotation, int textureWidth, int textureHeight,
    unsigned long long texture);
extern void vaDoGifPaging_Metropolis(void);

/* modeUpdateTransitionPromptOverlay  151 instructions
 * contract : () -> void; coordinates transition-mode requests and draws the animated wait spinner while its trigger remains active
 * confidence: high -- trigger set, abort path, latch handshake, timer rules, five-lane requests, draw ABIs, angle, and state-three clear are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the signed frame remainder follows EE `div`; texture helpers trust message/frame indices
 *
 * ## THE TWO DRAW CALLS HAVE TEN HIDDEN ARGUMENT LANES BETWEEN THEM
 *
 * Ghidra reduced the plain quad to four arguments, dropping `$t0/$t1 = (0x40,0x80)`. The rotated
 * quad actually receives five floats in `$f12..$f16` and three integers in `$a0..$a2`:
 * `(7312,4512,272,272,angle; 64,64,texture)`. Its angle is the negative full-circle phase
 * `(vaGSFrame % 55) * -2*pi / 55`.
 *
 * ## TIMER -1 IS A MODE-CHANGE HANDSHAKE, NOT A COUNTDOWN VALUE
 *
 * A mode-zero request stores -1 and returns. Once gameplay mode returns to zero, the function
 * raises the halfword latch at 0x200748 if needed and clears the timer. Abort overwrites prompt
 * flags with exactly 0x40 and requests push mode one from gameplay mode zero, otherwise mode two.
 */
void modeUpdateTransitionPromptOverlay_Metropolis(void)
{
    int callbackTrigger =
        (unsigned int)(g_modeOverlayCallbackType_Metropolis - 15) < 2 ||
        g_modeOverlayCallbackResult_Metropolis == 15;
    int frameIndex;
    unsigned long long texture;
    float angle;

    if (!callbackTrigger && g_modeTransitionPromptTimer_Metropolis == 0)
        return;

    if (g_modeOverlayCallbackGuard_Metropolis != 0 ||
        g_modeOverlayPromptResult_Metropolis != 0) {
        g_modeOverlayReloadRequested_Metropolis = 0;
        g_modeOverlayState_Metropolis = 0x18;
        g_modeOverlayPromptFlags_Metropolis = 0x40;
        g_modeTransitionPromptTimer_Metropolis = 0;
        vaModeRequestChange_Metropolis(
            4, g_modeCurrentGameplayMode_Metropolis == 0 ? 1 : 2,
            1, 0, 0);
        return;
    }

    if (g_modeTransitionPromptTimer_Metropolis == -1) {
        if (g_modeCurrentGameplayMode_Metropolis != 0)
            return;
        if (g_modeTransitionRequestLatched_Metropolis == 0)
            g_modeTransitionRequestLatched_Metropolis = 1;
        g_modeTransitionPromptTimer_Metropolis = 0;
        return;
    }

    if (g_modeCurrentGameplayMode_Metropolis == 0 &&
        g_modeTransitionRequestLatched_Metropolis == 0) {
        vaModeRequestChange_Metropolis(4, 1, 2, 0, 0);
        g_modeTransitionPromptTimer_Metropolis = -1;
        return;
    }

    if (callbackTrigger)
        g_modeTransitionPromptTimer_Metropolis = 30;
    else
        --g_modeTransitionPromptTimer_Metropolis;

    vaSetupGifPaging_Metropolis(0);
    vaVU0_addGSRegister_Metropolis(0x47, 0x2004B);
    frameIndex = hudTextureResolveFrameIndex_Metropolis(0x755D, 0);
    hudTextureDrawFrameQuad_Metropolis(
        frameIndex, 0x1A9, 0xFA, 0x40, 0x40, 0x80);

    frameIndex = hudTextureResolveFrameIndex_Metropolis(0x755D, 1);
    texture = vaGetFrameTex_Metropolis(frameIndex);
    angle = (float)(vaGSFrame_Metropolis % 55) * -6.2831855f / 55.0f;
    hudTextureDrawFrameQuadRotated_Metropolis(
        7312.0f, 4512.0f, 272.0f, 272.0f, angle,
        0x40, 0x40, texture);
    vaDoGifPaging_Metropolis();

    if (g_modeOverlayState_Metropolis == 3)
        g_modeTransitionPromptTimer_Metropolis = 0;
}
