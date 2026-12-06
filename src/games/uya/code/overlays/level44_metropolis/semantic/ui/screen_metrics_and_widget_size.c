/* UI screen metrics, glyph normalization, and widget allocation-size state
 * (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int fontGetCurrentMaxGlyphSize_Metropolis(
    float *outWidth, float *outHeight, int useFallbackGlyph);

extern float g_uiMetricUnitX_Metropolis;              /* %gp_rel -9112, 0x245da8 */
extern float g_uiMetricUnitY_Metropolis;              /* %gp_rel -9108, 0x245dac */
extern float g_uiNormalizedOffsetX_Metropolis;        /* %gp_rel -9104, 0x245db0 */
extern float g_uiNormalizedOffsetY_Metropolis;        /* %gp_rel -9100, 0x245db4 */
extern float g_uiScreenWidth_Metropolis;              /* %gp_rel -9096, 0x245db8 */
extern float g_uiScreenHeight_Metropolis;             /* %gp_rel -9092, 0x245dbc */
extern float g_uiReferenceWidth_Metropolis;           /* %gp_rel -9088, 0x245dc0 */
extern float g_uiReferenceHeight_Metropolis;          /* %gp_rel -9084, 0x245dc4 */
extern float g_uiNormalizedScreenScale_Metropolis[2]; /* %gp_rel -9080, 0x245dc8 */
extern float g_uiGlyphWidthOverScreenHeight_Metropolis; /* %gp_rel -9072, 0x245dd0 */
extern float g_uiGlyphLineOverScreenHeight_Metropolis;  /* %gp_rel -9068, 0x245dd4 */
extern int g_uiCurrentWidgetAllocationSize_Metropolis;  /* %gp_rel -9064, 0x245dd8 */

/* uiRefreshNormalizedScreenScale_Metropolis  13 instructions
 * proposed : uiRefreshNormalizedScreenScale  == uiRefreshNormalizedScreenScale_Metropolis 0x4d4d20
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : neither reference dimension is checked for zero
 * evidence : the setter changes current viewport width/height, while this routine divides
 *            them by the reference pair and the text widget consumes the resulting factors
 *
 * ## OBJDUMP HIDES FOUR REAL ZERO WORDS
 *
 * Two `nop`s precede each `div.s` at 0x4d4d30/34 and 0x4d4d3c/40. Objdump collapses both
 * pairs into bare `...` lines; the split assembly confirms all 13 instructions. They are
 * floating-point scheduling padding and have no additional C semantics.
 */
void uiRefreshNormalizedScreenScale_Metropolis(void)
{
    g_uiNormalizedScreenScale_Metropolis[0] =
        g_uiScreenWidth_Metropolis / g_uiReferenceWidth_Metropolis;
    g_uiNormalizedScreenScale_Metropolis[1] =
        g_uiScreenHeight_Metropolis / g_uiReferenceHeight_Metropolis;
}

/* uiGetNormalizedScreenScale_Metropolis  5 instructions
 * proposed : uiGetNormalizedScreenScale  == uiGetNormalizedScreenScale_Metropolis 0x4d4d58
 * contract : (float *outXScale, float *outYScale) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : `uiTextWidgetComputeTextRect_Metropolis` receives the two outputs and applies
 *            them to the widget's horizontal and vertical scale fields respectively
 */
void uiGetNormalizedScreenScale_Metropolis(float *outXScale, float *outYScale)
{
    *outXScale = g_uiNormalizedScreenScale_Metropolis[0];
    *outYScale = g_uiNormalizedScreenScale_Metropolis[1];
}

/* uiInitDefaultScreenMetrics_Metropolis  52 instructions
 * proposed : uiInitDefaultScreenMetrics  == uiInitDefaultScreenMetrics_Metropolis 0x4d4d70
 * contract : (int heightMode) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : modes outside 0/1 deliberately retain old reference/current heights and
 *            reference width, then divide and derive glyph factors from that retained state
 * evidence : menu-engine initialization passes mode 0; the branch bodies establish 512x416
 *            for mode 0 and 512x448 for mode 1 before refreshing normalized factors
 *
 * ## GLYPH FACTORS COME FROM OUT-PARAMETERS THAT GHIDRA DROPS
 *
 * The export prints both results as `0.0 / height`. Assembly passes stack floats to
 * `fontGetCurrentMaxGlyphSize_Metropolis`, then stores `maxWidth / screenHeight` and
 * `(maxHeight + maxWidth * 0.5) / screenHeight`. The reconstructed font wrapper confirms
 * the out-width/out-height contract and the third fallback-glyph argument.
 *
 * ## INVALID MODES ARE A PARTIAL INITIALIZATION
 *
 * The `beql` at 0x4d4da4 annuls its reference-width store when `heightMode` is neither 0 nor
 * 1. Unit factors, offsets, and current width are still reset before the old height/reference
 * values are reused. This is preserved rather than normalized into a default case.
 */
void uiInitDefaultScreenMetrics_Metropolis(int heightMode)
{
    float maxGlyphWidth = 0.0f;
    float maxGlyphHeight = 0.0f;

    g_uiMetricUnitY_Metropolis = 1.0f;
    g_uiMetricUnitX_Metropolis = 1.0f;
    g_uiNormalizedOffsetX_Metropolis = 0.0f;
    g_uiNormalizedOffsetY_Metropolis = 0.0f;
    g_uiScreenWidth_Metropolis = 512.0f;

    if (heightMode == 0) {
        g_uiReferenceWidth_Metropolis = 512.0f;
        g_uiReferenceHeight_Metropolis = 416.0f;
        g_uiScreenHeight_Metropolis = 416.0f;
    } else if (heightMode == 1) {
        g_uiReferenceWidth_Metropolis = 512.0f;
        g_uiReferenceHeight_Metropolis = 448.0f;
        g_uiScreenHeight_Metropolis = 448.0f;
    }

    uiRefreshNormalizedScreenScale_Metropolis();
    (void)fontGetCurrentMaxGlyphSize_Metropolis(
        &maxGlyphWidth, &maxGlyphHeight, 1);
    g_uiGlyphWidthOverScreenHeight_Metropolis =
        maxGlyphWidth / g_uiScreenHeight_Metropolis;
    g_uiGlyphLineOverScreenHeight_Metropolis =
        (maxGlyphHeight + maxGlyphWidth * 0.5f) / g_uiScreenHeight_Metropolis;
}

/* uiSetScreenMetrics_Metropolis  8 instructions
 * proposed : uiSetScreenMetrics  == uiSetScreenMetrics_Metropolis 0x4d4e40
 * contract : (float width, float height) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero dimensions are accepted and can create zero/NaN downstream scales
 * evidence : reconstructed viewport layout passes its computed pixel width/height through
 *            the property wrapper; the callee reads `$f12` and independent `$f13`
 */
void uiSetScreenMetrics_Metropolis(float width, float height)
{
    g_uiScreenWidth_Metropolis = width;
    g_uiScreenHeight_Metropolis = height;
    uiRefreshNormalizedScreenScale_Metropolis();
}

/* uiSetCurrentWidgetAllocationSize_Metropolis  2 instructions
 * proposed : uiSetCurrentWidgetAllocationSize  == uiSetCurrentFontLineHeight_Metropolis 0x4d4e60
 * contract : (int byteSize) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * evidence : six widget-ensure routines store their concrete object size here, immediately
 *            retrieve it, and pass it to the engine-group allocator
 *
 * ## THE TSV'S FONT-LINE-HEIGHT NAME IS WRONG
 *
 * Observed values are the exact placement-new sizes for frame-container (`0x30`), rectangle
 * (`0x3c`), text-area (`0x38`), animation (`0x48`), frame (`0x54`), and text (`0x64`)
 * widgets. No font calculation reads this word. The semantic name corrects a wrong name that
 * obscured allocator meaning while retaining the TSV mapping above.
 */
void uiSetCurrentWidgetAllocationSize_Metropolis(int byteSize)
{
    g_uiCurrentWidgetAllocationSize_Metropolis = byteSize;
}

/* uiGetCurrentWidgetAllocationSize_Metropolis  2 instructions
 * proposed : uiGetCurrentWidgetAllocationSize  == uiGetCurrentFontLineHeight_Metropolis 0x4d4e68
 * contract : (void) -> int
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * evidence : each widget-ensure routine passes the returned value as the allocator's byte
 *            count before placement-new uses the same literal size
 */
int uiGetCurrentWidgetAllocationSize_Metropolis(void)
{
    return g_uiCurrentWidgetAllocationSize_Metropolis;
}
