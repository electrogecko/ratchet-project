/* Stream-fade preview moby visual treatments
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern short g_levelStreamFadePreviewMobyCount_Metropolis;             /* 0x2591c4 */
extern unsigned char *g_levelStreamFadePreviewMobys_Metropolis[];      /* 0x259320 */
extern float g_levelStreamFadePulsePhase0_Metropolis;                  /* 0x242d90 */
extern float g_levelStreamFadePulsePhase1_Metropolis;                  /* 0x242d94 */
extern float g_levelStreamFadePulsePhase2_Metropolis;                  /* 0x242d98 */

extern void levelStreamFadeVisualPreHookNoop_Metropolis(void);
extern void mobySetPulsedBlendColor_Metropolis(
    float phaseStep, void *moby, float *phase, int color0, int color1);
extern void queueDeferredCallback_Metropolis(
    void (*callback)(void *), void *argument);
extern void levelStreamFadeDeferredVisualCallback_Metropolis(void *moby); /* 0x45ed10 */

/* levelStreamFadeApplyMobyVisualTreatments  108 instructions
 * contract : () -> void; applies class-specific preview flags, pulsed blend colors, or deferred treatments to the live preview-moby array
 * confidence: high -- live signed count reload, class chain, phase sources, independent float phase-step lane, colors, callback set, and null handling are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the count is reloaded after each treated entry and may change during calls; moby pVars and phase pointers are otherwise trusted
 *
 * CORRECTION TO EARLIER MOBY WORK: `mobySetPulsedBlendColor` has an
 * independent `$f12` phase-step argument. Its wrapper forwards that register
 * unchanged into `colorPulseStepPhaseAndLerp`, which passes it as the delta to
 * `angleAddWrapPi`. The previous four-integer reconstruction dropped it.
 */
void levelStreamFadeApplyMobyVisualTreatments_Metropolis(void)
{
    int i;
    levelStreamFadeVisualPreHookNoop_Metropolis();
    for (i = 0; i < g_levelStreamFadePreviewMobyCount_Metropolis; ++i) {
        unsigned char *moby = g_levelStreamFadePreviewMobys_Metropolis[i];
        short oClass;
        if (moby == 0) continue;
        oClass = *(short *)(moby + 0xAA);
        if (oClass == 0x0E29) {
            *(unsigned short *)(moby + 0x34) |= 0x0800;
            oClass = *(short *)(moby + 0xAA);
        }
        if (oClass == 4000) {
            unsigned char *pVar = *(unsigned char **)(moby + 0x68);
            if (pVar != 0)
                mobySetPulsedBlendColor_Metropolis(
                    0x1.f46bbcp-5f, moby, (float *)(pVar + 0x0C),
                    (int)0x80AAAAD2u, (int)0x80396464u);
        } else if (oClass == 0x1DEE || oClass == 0x19BC) {
            mobySetPulsedBlendColor_Metropolis(
                0x1.06200cp-5f, moby, &g_levelStreamFadePulsePhase0_Metropolis,
                (int)0x80505080u, (int)0x80404038u);
        } else if (oClass == 0x1977) {
            mobySetPulsedBlendColor_Metropolis(
                0x1.35c8cap-5f, moby, &g_levelStreamFadePulsePhase1_Metropolis,
                (int)0x8080AAAAu, (int)0x80464646u);
        } else if (oClass == 0x1766) {
            mobySetPulsedBlendColor_Metropolis(
                0x1.c4c3p-4f, moby, &g_levelStreamFadePulsePhase2_Metropolis,
                (int)0x80AAAAFFu, (int)0x80646496u);
        } else if (oClass == 0x195B || oClass == 7000 ||
                   oClass == 0x195C || oClass == 0x175A) {
            queueDeferredCallback_Metropolis(
                levelStreamFadeDeferredVisualCallback_Metropolis, moby);
        }
    }
}
