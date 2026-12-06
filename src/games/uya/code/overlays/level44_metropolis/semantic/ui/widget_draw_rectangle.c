/* Rectangle widget draw: a four-band border that converges on the anchor
 * (Task 17, semantic reconstruction -- not linked).
 */
#include "uya_overlay_types.h"

#define W_VTABLE      0x08
#define W_POS_X       0x10   /* the anchor both axes clamp toward            */
#define W_POS_Y       0x14
#define W_PAD_X       0x20
#define W_PAD_Y       0x24
#define W_BORDER_RGBA 0x28   /* colour of the optional padded pass           */
#define W_FILL_RGBA   0x30   /* colour of the main pass (batch 25)           */
#define W_SCROLL_X    0x34   /* band thickness driver, X (batch 25)          */
#define W_SCROLL_Y    0x38   /* band thickness driver, Y                     */

#define VT_COMPUTE_RECT 0x20
#define WFLAG_APPLY_PADDING 0x40

extern int  uiWidgetHasPackedFlag_Metropolis(void *w, int mask);           /* 0x4db348 */
extern void uiWidgetAdjustRectNoop_Metropolis(void *w, float *rect);       /* 0x4db540, empty shim */
extern void clampValueFloat_Metropolis(float *inout, float lo, float hi);  /* 0x4d3338 */
extern void renderDrawScreenRectOutline_Metropolis(int x0, int y0, int x1, int y1,
                                                   int flags, const unsigned int *colors); /* 0x44de08 */

extern float g_uiViewportWidth_Metropolis;   /* 0x245db8 */
extern float g_uiViewportHeight_Metropolis;  /* 0x245dbc */

/* ==========================================================================
 * uiDrawRectangleWidget_Metropolis  0x4dc090  1500 bytes / 375 words
 * proposed: name retained == TSV_symbol 0x4dc090
 * contract: (widget, parentRect) -> void
 * confidence: high on mechanics; MEDIUM on intent -- see the note below
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * WHAT IT ACTUALLY DOES.  Not one rectangle: FOUR bands, drawn left, right,
 * top, bottom, in that order, each by its own call to the outline renderer.
 * With the padding flag set each band is drawn twice -- a padded pass in the
 * border colour (+0x28) followed by the main pass in the fill colour (+0x30) --
 * so a padded rectangle widget issues EIGHT draw calls per frame, not one.
 *
 * The inner edge of each band comes from the scroll pair at +0x34/+0x38,
 * clamped against the widget's own normalized anchor at +0x10/+0x14:
 *
 *     innerLeft   = clamp(rect.left   + scrollX, rect.left,  posX)
 *     innerRight  = clamp(rect.right  - scrollX, posX,       rect.right)
 *     innerTop    = clamp(rect.top    + scrollY, rect.top,   posY)
 *     innerBottom = clamp(rect.bottom - scrollY, posY,       rect.bottom)
 *
 * Both horizontal bounds converge on posX and both vertical bounds on posY, so
 * as the scroll values grow the four bands close in on the anchor point.  That
 * reads as a wipe or a border whose thickness is animated, but nothing in this
 * function names the effect, so the CONTRACT is stated in terms of the bands
 * and the interpretation is flagged rather than baked into the name.
 *
 * Details that matter for a byte-exact attempt:
 *
 * - Each band re-tests packed flag 0x40 with its own call to
 *   uiWidgetHasPackedFlag.  Four calls, not one hoisted test.
 *
 * - Each band recomputes its clamps by calling clampValueFloat through a
 *   POINTER to the stack slot; the clamps are in-place, not returned.  The
 *   top and bottom bands need only one clamp each, the left and right bands
 *   need three, and retail does exactly that -- eight clamp calls total, not
 *   a uniform four per band.
 *
 * - Every coordinate is snapped with `trunc.w.s` + `mfc1` and passed as int.
 *   Unlike the text and atlas draws there is no convert-back-to-float step
 *   here, because the outline renderer takes integers.
 *
 * - The four-entry colour array is rebuilt for every pass, and each main pass
 *   builds it at sp+32 then copies it to sp+16 with the ldl/ldr idiom before
 *   the call.  The copy is not redundant: sp+16 is the buffer the padded pass
 *   left holding the border colour.
 *
 * - The final draw sets $9 outside the delay slot (0x4dc5cc) where the other
 *   seven set it inside.  Pure scheduling, no semantic content, but it is the
 *   kind of difference that makes a diff-based matcher report a mismatch.
 */
void uiDrawRectangleWidget_Metropolis(void *widget, const float *parent)
{
    char *w = (char *)widget;
    float rect[4];
    float innerLeft, innerRight, innerTop, innerBottom;
    float padX, padY;
    unsigned int colors[4], staging[4];

    (*(void (**)(void *, const float *, float *, int))
        (*(char **)(w + W_VTABLE) + VT_COMPUTE_RECT))(widget, parent, rect, 1);
    uiWidgetAdjustRectNoop_Metropolis(widget, rect);          /* empty shim */

    padX = *(float *)(w + W_PAD_X);
    padY = *(float *)(w + W_PAD_Y);

    /* ---- band 1: left ---------------------------------------------------- */
    innerTop    = rect[1] + *(float *)(w + W_SCROLL_Y);
    innerLeft   = rect[0] + *(float *)(w + W_SCROLL_X);
    innerBottom = rect[3] - *(float *)(w + W_SCROLL_Y);
    clampValueFloat_Metropolis(&innerTop,    rect[1], *(float *)(w + W_POS_Y));
    clampValueFloat_Metropolis(&innerLeft,   rect[0], *(float *)(w + W_POS_X));
    clampValueFloat_Metropolis(&innerBottom, *(float *)(w + W_POS_Y), rect[3]);

    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING)) {
        colors[0] = colors[1] = colors[2] = colors[3] = *(unsigned int *)(w + W_BORDER_RGBA);
        renderDrawScreenRectOutline_Metropolis(
            (int)((rect[0]     + padX) * g_uiViewportWidth_Metropolis),
            (int)((innerTop    + padY) * g_uiViewportHeight_Metropolis),
            (int)((innerLeft   + padX) * g_uiViewportWidth_Metropolis),
            (int)((innerBottom + padY) * g_uiViewportHeight_Metropolis),
            0, colors);
    }
    staging[0] = staging[1] = staging[2] = staging[3] = *(unsigned int *)(w + W_FILL_RGBA);
    colors[0] = staging[0]; colors[1] = staging[1];
    colors[2] = staging[2]; colors[3] = staging[3];
    renderDrawScreenRectOutline_Metropolis(
        (int)(rect[0]     * g_uiViewportWidth_Metropolis),
        (int)(innerTop    * g_uiViewportHeight_Metropolis),
        (int)(innerLeft   * g_uiViewportWidth_Metropolis),
        (int)(innerBottom * g_uiViewportHeight_Metropolis),
        0, colors);

    /* ---- band 2: right --------------------------------------------------- */
    innerTop    = rect[1] + *(float *)(w + W_SCROLL_Y);
    innerRight  = rect[2] - *(float *)(w + W_SCROLL_X);
    innerBottom = rect[3] - *(float *)(w + W_SCROLL_Y);
    clampValueFloat_Metropolis(&innerTop,    rect[1], *(float *)(w + W_POS_Y));
    clampValueFloat_Metropolis(&innerRight,  *(float *)(w + W_POS_X), rect[2]);
    clampValueFloat_Metropolis(&innerBottom, *(float *)(w + W_POS_Y), rect[3]);

    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING)) {
        colors[0] = colors[1] = colors[2] = colors[3] = *(unsigned int *)(w + W_BORDER_RGBA);
        renderDrawScreenRectOutline_Metropolis(
            (int)((innerRight  + padX) * g_uiViewportWidth_Metropolis),
            (int)((innerTop    + padY) * g_uiViewportHeight_Metropolis),
            (int)((rect[2]     + padX) * g_uiViewportWidth_Metropolis),
            (int)((innerBottom + padY) * g_uiViewportHeight_Metropolis),
            0, colors);
    }
    staging[0] = staging[1] = staging[2] = staging[3] = *(unsigned int *)(w + W_FILL_RGBA);
    colors[0] = staging[0]; colors[1] = staging[1];
    colors[2] = staging[2]; colors[3] = staging[3];
    renderDrawScreenRectOutline_Metropolis(
        (int)(innerRight  * g_uiViewportWidth_Metropolis),
        (int)(innerTop    * g_uiViewportHeight_Metropolis),
        (int)(rect[2]     * g_uiViewportWidth_Metropolis),
        (int)(innerBottom * g_uiViewportHeight_Metropolis),
        0, colors);

    /* ---- band 3: top ----------------------------------------------------- */
    innerTop = rect[1] + *(float *)(w + W_SCROLL_Y);
    clampValueFloat_Metropolis(&innerTop, rect[1], *(float *)(w + W_POS_Y));

    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING)) {
        colors[0] = colors[1] = colors[2] = colors[3] = *(unsigned int *)(w + W_BORDER_RGBA);
        renderDrawScreenRectOutline_Metropolis(
            (int)((rect[0]  + padX) * g_uiViewportWidth_Metropolis),
            (int)((rect[1]  + padY) * g_uiViewportHeight_Metropolis),
            (int)((rect[2]  + padX) * g_uiViewportWidth_Metropolis),
            (int)((innerTop + padY) * g_uiViewportHeight_Metropolis),
            0, colors);
    }
    staging[0] = staging[1] = staging[2] = staging[3] = *(unsigned int *)(w + W_FILL_RGBA);
    colors[0] = staging[0]; colors[1] = staging[1];
    colors[2] = staging[2]; colors[3] = staging[3];
    renderDrawScreenRectOutline_Metropolis(
        (int)(rect[0]  * g_uiViewportWidth_Metropolis),
        (int)(rect[1]  * g_uiViewportHeight_Metropolis),
        (int)(rect[2]  * g_uiViewportWidth_Metropolis),
        (int)(innerTop * g_uiViewportHeight_Metropolis),
        0, colors);

    /* ---- band 4: bottom -------------------------------------------------- */
    innerBottom = rect[3] - *(float *)(w + W_SCROLL_Y);
    clampValueFloat_Metropolis(&innerBottom, *(float *)(w + W_POS_Y), rect[3]);

    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING)) {
        colors[0] = colors[1] = colors[2] = colors[3] = *(unsigned int *)(w + W_BORDER_RGBA);
        renderDrawScreenRectOutline_Metropolis(
            (int)((rect[0]     + padX) * g_uiViewportWidth_Metropolis),
            (int)((innerBottom + padY) * g_uiViewportHeight_Metropolis),
            (int)((rect[2]     + padX) * g_uiViewportWidth_Metropolis),
            (int)((rect[3]     + padY) * g_uiViewportHeight_Metropolis),
            0, colors);
    }
    staging[0] = staging[1] = staging[2] = staging[3] = *(unsigned int *)(w + W_FILL_RGBA);
    colors[0] = staging[0]; colors[1] = staging[1];
    colors[2] = staging[2]; colors[3] = staging[3];
    renderDrawScreenRectOutline_Metropolis(
        (int)(rect[0]     * g_uiViewportWidth_Metropolis),
        (int)(innerBottom * g_uiViewportHeight_Metropolis),
        (int)(rect[2]     * g_uiViewportWidth_Metropolis),
        (int)(rect[3]     * g_uiViewportHeight_Metropolis),
        0, colors);
}
