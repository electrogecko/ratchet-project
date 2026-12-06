/* Text and animation widget draw entry points
 * (Task 17, semantic reconstruction -- not linked).
 *
 * Both are vtable draw slots reached through uiWidgetDispatchDraw (0x4db4d0),
 * which has already tested packed-flag bit 0 before calling.  Neither rechecks
 * it.  Both begin by asking their own vtable for a computed rectangle and then
 * hand pixel coordinates to a renderer.
 *
 * ---------------------------------------------------------------------------
 * THE GLOBAL DRAW TRANSFORM.  Four globals participate in every widget draw in
 * this cluster and are worth pinning once here:
 *
 *   0x245da8  scale X    0x245db0  offset X
 *   0x245dac  scale Y    0x245db4  offset Y
 *
 * uiInitDefaultScreenMetrics (0x4d4d70) seeds them at 0x4d4d88..0x4d4d94 to
 * scale (1.0f, 1.0f) and offset (0, 0), and NOTHING in the overlay writes them
 * again -- one writer, twelve readers.  So in retail they are an identity
 * transform and the multiplies and adds below are no-ops at runtime.  They are
 * still written out: a byte-exact attempt needs the arithmetic, and the
 * variables plainly exist so something outside this overlay (or a debug build)
 * could move the whole UI.
 *
 * They are also another split-addressing pair: the single writer reaches them
 * through $gp, all twelve readers through `lui $1` + absolute offset.  One
 * symbol, two addressing modes -- do not split them into two symbols.
 * ---------------------------------------------------------------------------
 *
 * uiWidgetAdjustRectNoop_Metropolis (0x4db540) IS AN EMPTY SHIM -- 8 bytes,
 * `jr $31` + `nop`.  Both routines call it on the rect they just computed and
 * then re-read the rect unchanged.  It is a real call in retail (it must be
 * emitted, and it costs a delay slot), but it adjusts nothing.  Do not "clean
 * it up" and do not assume the rect changed across it.
 */
#include "uya_overlay_types.h"

#define W_FLAGS        0x0c
#define W_VTABLE       0x08
#define W_POS_X        0x10
#define W_POS_Y        0x14
#define W_SIZE_X       0x18
#define W_SIZE_Y       0x1c
#define W_PAD_X        0x20
#define W_PAD_Y        0x24
#define W_TEXT_STYLE   0x28   /* forwarded to vaFontPrintFunc as-is (lwu)     */
#define W_ANIM_TINT    0x38
#define W_ANIM_FRAME   0x3c
#define W_TEXT         0x3c
#define W_ANIM_KEY     0x40
#define W_ANIM_OWNER   0x44
#define W_TEXT_COLOR   0x50   /* forwarded to vaFontPrintFunc as-is (lwu)     */
#define W_TEXT_CACHE_W 0x5c
#define W_TEXT_CACHE_H 0x60

#define VT_COMPUTE_RECT 0x20  /* vtable slot: (widget, parent, out, withPad)  */

#define WFLAG_RAW_POSITION 0x100
#define WFLAG_APPLY_PADDING 0x40

extern int  uiWidgetHasPackedFlag_Metropolis(void *w, int mask);              /* 0x4db348 */
extern void uiWidgetAdjustRectNoop_Metropolis(void *w, float *rect);          /* 0x4db540, empty */
extern int  guiFindWidgetAnimResource_Metropolis(void *owner, int key);       /* 0x4c6578, Task 18 */
extern void guiDrawAnimAtFrame_Metropolis(void *res, int tint, float x, float y,
                                          float w, float h, float frame);     /* 0x4c4a10, Task 18 */
extern void vaFontPrintFunc_Metropolis(unsigned int color, const char *text, int count,
                                       int flag, int usePadding, unsigned int style,
                                       float x, float y, float scaleW, float scaleH,
                                       float padX, float padY);               /* 0x453b80 */

extern float g_uiDrawScaleX_Metropolis;    /* 0x245da8, retail 1.0f */
extern float g_uiDrawScaleY_Metropolis;    /* 0x245dac, retail 1.0f */
extern float g_uiDrawOffsetX_Metropolis;   /* 0x245db0, retail 0    */
extern float g_uiDrawOffsetY_Metropolis;   /* 0x245db4, retail 0    */
extern float g_uiViewportWidth_Metropolis; /* 0x245db8 */
extern float g_uiViewportHeight_Metropolis;/* 0x245dbc */
extern float g_uiGlyphFactorB_Metropolis;  /* 0x245dd4 */

/* NOTE on the glyph factors.  0x245dd4 is the second of the pair
 * uiInitDefaultScreenMetrics computes; batch 3 read them as
 * `maxGlyphWidth / screenHeight` (0x245dd0) and
 * `(maxGlyphHeight + maxGlyphWidth * 0.5f) / screenHeight` (0x245dd4).
 * Every reader in the overlay uses BOTH as vertical quantities -- 0x245dd0 as
 * the text rect's half-height (uiTextWidgetComputeTextRect) and 0x245dd4 as
 * the baseline offset here.  That is evidence the out-parameter order batch 3
 * assumed for 0x456080 is reversed, but it is not proof, so the batch-3 names
 * are kept and the tension is recorded rather than silently corrected.
 */

/* ==========================================================================
 * uiDrawTextWidget_Metropolis  0x4dd858  440 bytes / 110 words
 * proposed: name retained == TSV_symbol 0x4dd858
 * contract: (widget, parentRect) -> void
 * confidence: high; risks: text pointer trusted once non-null; widget and
 *             vtable unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Findings:
 *
 * 1. THE POSITION IS SNAPPED TO WHOLE PIXELS, and the snap survives into the
 *    call.  Retail computes the pixel X and Y as floats, does `trunc.w.s` +
 *    `mfc1` to an integer, then `mtc1` + `cvt.s.w` straight back to float and
 *    passes the float.  The round-trip is not dead code -- it quantizes.
 *    Writing `x * viewportWidth` without the trunc/convert pair changes both
 *    the emitted instructions and the rendered position of every string.
 *
 * 2. Both branches call vaFontPrintFunc with an identical argument list except
 *    for two things: the `usePadding` flag ($8) and the padding pair
 *    ($f16/$f17).  With packed flag 0x40 set they carry the widget's padding
 *    scaled to pixels; without it they are 1 and 0.0f/0.0f respectively.
 *    Retail emits the whole call twice rather than merging it, so the shared
 *    tail below is written as two calls.
 *
 * 3. The Y coordinate is the rect CENTRE minus `glyphFactorB * cachedHeight`,
 *    i.e. the baseline sits one factor-height above centre.  cachedHeight is
 *    the value uiTextWidgetComputeTextRect left at +0x60, so this routine
 *    depends on that one having run first this frame.
 *
 * 4. +0x50 and +0x28 are read with `lwu`, not `lw`.  They are unsigned and
 *    pass through untouched; treating them as signed int is harmless here but
 *    wrong at the ABI boundary.
 */
void uiDrawTextWidget_Metropolis(void *widget, const float *parent)
{
    char *w = (char *)widget;
    float rect[4], centreX, centreY, padX = 0.0f, padY = 0.0f, baseline;
    int usePadding = 0;

    if (*(const char **)(w + W_TEXT) == 0)
        return;

    (*(void (**)(void *, const float *, float *, int))
        (*(char **)(w + W_VTABLE) + VT_COMPUTE_RECT))(widget, parent, rect, 1);

    uiWidgetAdjustRectNoop_Metropolis(widget, rect);          /* empty shim */

    centreX = rect[0] + (rect[2] - rect[0]) * 0.5f;
    centreY = rect[1] + (rect[3] - rect[1]) * 0.5f;

    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING)) {
        padX = *(float *)(w + W_PAD_X);
        padY = *(float *)(w + W_PAD_Y);
        usePadding = 1;
    }

    baseline = centreY - g_uiGlyphFactorB_Metropolis * *(float *)(w + W_TEXT_CACHE_H);

    if (usePadding) {
        /* Pixel snap: float -> int -> float, deliberately. */
        vaFontPrintFunc_Metropolis(
            *(unsigned int *)(w + W_TEXT_COLOR),
            *(const char **)(w + W_TEXT), -1, 1, 1,
            *(unsigned int *)(w + W_TEXT_STYLE),
            (float)(int)(centreX  * g_uiViewportWidth_Metropolis),
            (float)(int)(baseline * g_uiViewportHeight_Metropolis),
            *(float *)(w + W_TEXT_CACHE_W), *(float *)(w + W_TEXT_CACHE_H),
            padX * g_uiViewportWidth_Metropolis,
            padY * g_uiViewportHeight_Metropolis);
    } else {
        vaFontPrintFunc_Metropolis(
            *(unsigned int *)(w + W_TEXT_COLOR),
            *(const char **)(w + W_TEXT), -1, 1, 0,
            *(unsigned int *)(w + W_TEXT_STYLE),
            (float)(int)(centreX  * g_uiViewportWidth_Metropolis),
            (float)(int)(baseline * g_uiViewportHeight_Metropolis),
            *(float *)(w + W_TEXT_CACHE_W), *(float *)(w + W_TEXT_CACHE_H),
            0.0f, 0.0f);
    }
}

/* ==========================================================================
 * uiDrawAnimWidget_Metropolis  0x4df560  392 bytes / 98 words
 * proposed: name retained == TSV_symbol 0x4df560
 * contract: (widget, parentRect) -> void
 * confidence: high; risks: anim owner tested, resource result tested, tint and
 *             frame trusted
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Findings:
 *
 * 1. THE COMPUTED RECT IS DISCARDED ON THE FLAG-SET PATH.  The routine always
 *    calls vtable +0x20 to fill a stack rect, but when packed flag 0x100 is
 *    set it then ignores that rect entirely and draws at the widget's own
 *    +0x10/+0x14 position.  The call is not dead -- the rect slot is a real
 *    out-parameter and the callee may have side effects -- but its result is.
 *
 *    This is the same flag uiAnimWidgetComputeAnimRect short-circuits on, and
 *    the animation initializer (batch 25) sets it.  So for a default animation
 *    widget: compute-rect returns the unit rect, and draw ignores it and uses
 *    the raw position.  0x100 means "I place myself", on both sides.
 *
 * 2. The two paths differ in the POSITION SOURCE only.  Flag set uses
 *    +0x10/+0x14; flag clear uses the centre of the computed rect.  Both then
 *    apply the same global offset, the same viewport scale, and the same
 *    +0x18/+0x1c size times the global scale pair.  Retail emits the whole
 *    fifteen-instruction coordinate block twice.
 *
 * 3. Both paths call guiFindWidgetAnimResource and BOTH test its result for
 *    null before drawing, but the flag-clear path does the lookup after the
 *    no-op adjust call, so the two lookups are not shareable without moving
 *    the call.
 *
 * 4. Unlike the text draw there is NO pixel snap here -- the coordinates go to
 *    guiDrawAnimAtFrame as unrounded floats.
 */
void uiDrawAnimWidget_Metropolis(void *widget, const float *parent)
{
    char *w = (char *)widget;
    float rect[4], centreX, centreY;
    int res;

    if (*(void **)(w + W_ANIM_OWNER) == 0)
        return;

    (*(void (**)(void *, const float *, float *, int))
        (*(char **)(w + W_VTABLE) + VT_COMPUTE_RECT))(widget, parent, rect, 1);

    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_RAW_POSITION)) {
        /* rect computed above is deliberately unused on this path */
        res = guiFindWidgetAnimResource_Metropolis(*(void **)(w + W_ANIM_OWNER),
                                                   *(int *)(w + W_ANIM_KEY));
        if (res == 0)
            return;
        guiDrawAnimAtFrame_Metropolis(
            (void *)res, *(int *)(w + W_ANIM_TINT),
            (*(float *)(w + W_POS_X) + g_uiDrawOffsetX_Metropolis) * g_uiViewportWidth_Metropolis,
            (*(float *)(w + W_POS_Y) + g_uiDrawOffsetY_Metropolis) * g_uiViewportHeight_Metropolis,
            *(float *)(w + W_SIZE_X) * g_uiDrawScaleX_Metropolis,
            *(float *)(w + W_SIZE_Y) * g_uiDrawScaleY_Metropolis,
            *(float *)(w + W_ANIM_FRAME));
        return;
    }

    uiWidgetAdjustRectNoop_Metropolis(widget, rect);          /* empty shim */
    centreX = rect[0] + (rect[2] - rect[0]) * 0.5f;
    centreY = rect[1] + (rect[3] - rect[1]) * 0.5f;

    res = guiFindWidgetAnimResource_Metropolis(*(void **)(w + W_ANIM_OWNER),
                                               *(int *)(w + W_ANIM_KEY));
    if (res == 0)
        return;
    guiDrawAnimAtFrame_Metropolis(
        (void *)res, *(int *)(w + W_ANIM_TINT),
        (centreX + g_uiDrawOffsetX_Metropolis) * g_uiViewportWidth_Metropolis,
        (centreY + g_uiDrawOffsetY_Metropolis) * g_uiViewportHeight_Metropolis,
        *(float *)(w + W_SIZE_X) * g_uiDrawScaleX_Metropolis,
        *(float *)(w + W_SIZE_Y) * g_uiDrawScaleY_Metropolis,
        *(float *)(w + W_ANIM_FRAME));
}
