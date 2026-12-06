/* UI render-state save/restore, GS defaults, and normalized scissor conversion (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float g_renderProjectionBaseScale_Metropolis; /* 0x259a30 */
extern float g_uiSavedProjectionScale_Metropolis;    /* 0x2493d8 */
extern int g_uiSavedFont_Metropolis;                 /* 0x2493dc */
extern int g_fontCurrent_Metropolis;                 /* 0x2415f0 */
extern float g_uiViewportWidth_Metropolis;           /* 0x245db8 */
extern float g_uiViewportHeight_Metropolis;          /* 0x245dbc */

extern void renderRefreshProjectionScalars_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int registerId, unsigned int value);
extern void vaFontSet_Metropolis(int font);
extern void vaSetScissor_Metropolis(int left, int right, int top, int bottom);

/* uiEmitDefaultTex1Register_Metropolis  9 instructions
 * proposed : uiEmitDefaultTex1Register  == uiEmitDefaultTex1Register_Metropolis 0x4d4c18
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : emits GS register id 0x47 with fixed TEX1 value 0x33001
 */
void uiEmitDefaultTex1Register_Metropolis(void)
{
    vaVU0_addGSRegister_Metropolis(0x47, 0x33001);
}

/* uiEnginePushRenderState_Metropolis  22 instructions
 * proposed : uiEnginePushRenderState  == uiEnginePushRenderState_Metropolis 0x4d4c40
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : this is one global save slot, not a nestable stack; nested pushes overwrite it
 * evidence : saves projection scale, installs exact 0x3f1eb852, refreshes projection, emits
 *            TEX1 0x33001, then snapshots the current font word
 */
void uiEnginePushRenderState_Metropolis(void)
{
    g_uiSavedProjectionScale_Metropolis = g_renderProjectionBaseScale_Metropolis;
    g_renderProjectionBaseScale_Metropolis = 0.620000005f; /* exact bits 0x3f1eb852 */
    renderRefreshProjectionScalars_Metropolis();
    vaVU0_addGSRegister_Metropolis(0x47, 0x33001);
    g_uiSavedFont_Metropolis = g_fontCurrent_Metropolis;
}

/* uiEnginePopRenderState_Metropolis  14 instructions
 * proposed : uiEnginePopRenderState  == uiEnginePopRenderState_Metropolis 0x4d4c98
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : consumes the singleton save slot without a matching-push guard
 * evidence : restores the saved font first, restores projection scale second, then refreshes
 *            all derived projection scalars
 */
void uiEnginePopRenderState_Metropolis(void)
{
    vaFontSet_Metropolis(g_uiSavedFont_Metropolis);
    g_renderProjectionBaseScale_Metropolis = g_uiSavedProjectionScale_Metropolis;
    renderRefreshProjectionScalars_Metropolis();
}

/* uiSetNormalizedScissor_Metropolis  23 instructions
 * proposed : uiSetNormalizedScissor  == uiSetNormalizedScissor_Metropolis 0x4db590
 * contract : (float left, float top, float right, float bottom) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : conversion follows the EE's established boot-time rounding mode; NaN/out-of-range
 *            inputs inherit hardware conversion behavior
 * evidence : scales X edges by viewport width and Y edges by viewport height, converts all four
 *            to words, then calls `vaSetScissor(left,right,top,bottom)`
 */
void uiSetNormalizedScissor_Metropolis(float left, float top, float right, float bottom)
{
    int pixelRight = (int)(right * g_uiViewportWidth_Metropolis);
    int pixelLeft = (int)(left * g_uiViewportWidth_Metropolis);
    int pixelTop = (int)(top * g_uiViewportHeight_Metropolis);
    int pixelBottom = (int)(bottom * g_uiViewportHeight_Metropolis);

    vaSetScissor_Metropolis(pixelLeft, pixelRight, pixelTop, pixelBottom);
}
