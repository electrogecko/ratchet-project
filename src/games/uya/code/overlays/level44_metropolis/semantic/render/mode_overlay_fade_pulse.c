/* Mode-overlay fade request and tick (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_renderModeOverlayFadeStep_Metropolis;                         /* 0x242cf8 */
extern unsigned char g_renderModeOverlayFadeRequested_Metropolis;         /* 0x242cfc */
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);    /* 0x44c880 */

/* renderRequestModeOverlayFadePulse  12 bytes / 3 instructions
 * contract : () -> void; sets the one-byte fade request latch
 * confidence: high -- constant and `jr` delay-slot byte store are the complete function
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : multiple requests before a tick coalesce into one increment
 */
void renderRequestModeOverlayFadePulse_Metropolis(void)
{
    g_renderModeOverlayFadeRequested_Metropolis = 1;
}

/* renderTickModeOverlayFadePulse  152 bytes / 38 instructions
 * contract : () -> void; moves fade step toward ten on request or zero otherwise, then draws black overlay
 * confidence: high -- latch clear, clamps, float arithmetic, truncation, hidden alpha lane, and draw gate are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : request is a latch rather than a counter, so bursts do not accumulate
 *
 * A requested tick clears the latch and increments the step, clamped to ten. An unrequested tick
 * decrements it, clamped to zero. Alpha is trunc((step / 10.0) * 48.0); zero skips drawing, while a
 * positive result reaches `vaDrawScreenOverlay` in `$a3`, a fourth argument omitted by Ghidra.
 */
void renderTickModeOverlayFadePulse_Metropolis(void)
{
    int alpha;
    if (g_renderModeOverlayFadeRequested_Metropolis != 0) {
        g_renderModeOverlayFadeRequested_Metropolis = 0;
        ++g_renderModeOverlayFadeStep_Metropolis;
        if (g_renderModeOverlayFadeStep_Metropolis > 10)
            g_renderModeOverlayFadeStep_Metropolis = 10;
    } else {
        --g_renderModeOverlayFadeStep_Metropolis;
        if (g_renderModeOverlayFadeStep_Metropolis < 0)
            g_renderModeOverlayFadeStep_Metropolis = 0;
    }

    alpha = (int)(((float)g_renderModeOverlayFadeStep_Metropolis / 10.0f) * 48.0f);
    if (alpha != 0)
        vaDrawScreenOverlay_Metropolis(0, 0, 0, alpha);
}
