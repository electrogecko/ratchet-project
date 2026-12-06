/* Widget rectangle computation: alignment, text measurement, anim bounds
 * (Task 17, semantic reconstruction -- not linked).
 *
 * Seven routines that turn a widget's normalized position/size plus its
 * alignment bits into a concrete rectangle.  They are the layout half of the
 * widget cluster; the draw half consumes what these produce.
 *
 * ---------------------------------------------------------------------------
 * READ THIS BEFORE EDITING: three of these are byte-identical clones and one
 * is not.  0x4dc670, 0x4dd400 and 0x4df158 are the SAME 152-word function
 * emitted three times (verified instruction-for-instruction, branch targets
 * normalized -- 150/150 identical rows including the two zero-word elision
 * markers, at the same positions).  0x4db9f8 looks like a fourth copy and is
 * not: it differs in exactly one place, the horizontal formula, and the
 * difference INVERTS the meaning of two of the three alignment codes.  See
 * the note on horizontal alignment below.  This is precisely the trap the
 * cluster brief warns about ("the tail always looks like the head"); the
 * divergence is 11 instructions inside 150 identical ones.
 * ---------------------------------------------------------------------------
 *
 * `ldl`/`ldr`/`sdl`/`sdr` IS NOT A HAND-WRITTEN TELL.  It appears in six of
 * the seven routines here and reads like one, so state the evidence once:
 *
 *   - 901 sites across 70 functions overlay-wide.  A tell present in 70
 *     functions of a binary whose byte-exact gate is a GCC 3.2.3 build is not
 *     a tell.
 *   - Functions Task 17 ALREADY delivered as reconstructable contain it --
 *     uiGetPlayerStatusHudHandle, uiGetPlayerPercentHudHandle, all five
 *     *GetComputedRectProperty adapters, uiInitGroupHandle, uiResetGroupState.
 *     Declining it now would retroactively invalidate shipped work.
 *   - The shape is always the same: an 8-byte-at-a-time copy of a 16-byte
 *     object whose alignment GCC cannot prove.  That is the standard inline
 *     expansion of `memcpy(dst, src, 16)` / a struct assignment through a
 *     pointer parameter, not hand-scheduling.
 *
 * The sweep was calibrated first against the mtlo/madd figure Task 18 had
 * already measured by hand (expected 40 sites / 12 functions, got 40 / 12)
 * before the unaligned query was trusted.  Verifying a detector where the
 * answer is already known is the only discipline that has caught all three of
 * this project's silent-miscount bugs.
 *
 * Zero-word elisions: objdump prints a bare `...` for runs of zero words, so
 * the listed instruction count falls short of size/4.  Every elision in this
 * file sits immediately before a `div.s` and is two `nop`s -- the R5900 FPU
 * latency pad.  Counts per function are recorded in each header block.
 */
#include "uya_overlay_types.h"

/* ---- widget layout (established by batches 7, 8, 24, 25) ---------------- */
#define W_FLAGS        0x0c   /* packed flags; align fields at shifts 9, 11  */
#define W_POS_X        0x10
#define W_POS_Y        0x14
#define W_SIZE_X       0x18
#define W_SIZE_Y       0x1c
#define W_PAD_X        0x20
#define W_PAD_Y        0x24
/* text widget */
#define W_TEXT         0x3c
#define W_FIT_WIDTH    0x48   /* normalized width budget for fit scaling     */
#define W_FIT_SCALE    0x4c   /* base scale handed to fontComputeFitScale    */
#define W_FONT_MODE    0x58   /* signed; only mode 1 selects font 1          */
#define W_TEXT_CACHE_W 0x5c
#define W_TEXT_CACHE_H 0x60
/* animation widget */
#define W_ANIM_KEY     0x40
#define W_ANIM_OWNER   0x44
#define W_ANIM_FRAME   0x3c
/* text-area widget */
#define W_TA_LINE      0x34   /* cache word, cleared on geometry change      */
#define W_TA_DIRTY     0x30   /* cache byte, cleared on geometry change      */

#define WFLAG_ANIM_FILL_PARENT 0x100  /* set by the animation initializer    */
#define WFLAG_TEXT_SCREEN_FIT  0x2000
#define WFLAG_APPLY_PADDING    0x40

extern int  uiWidgetGetAlignmentBits_Metropolis(void *w, int *outH, int *outV); /* 0x4db390 */
extern int  uiWidgetHasPackedFlag_Metropolis(void *w, int mask);                /* 0x4db348 */
extern void uiWidgetSetBasePosition_Metropolis(void *w, float x, float y);      /* 0x4db3b8 */
extern int  uiTextWidgetHasLocalFlag_Metropolis(void *w, int mask);             /* 0x4dd7f8 */
extern void uiGetNormalizedScreenScale_Metropolis(float *outX, float *outY);    /* 0x4d4d58 */
extern void vaFontSet_Metropolis(int font);                                     /* 0x4534e8 */
extern int  fontGetTextWidthScaled_Metropolis(const char *s, float scale, int n);/* 0x456198 */
extern float fontComputeFitScale_Metropolis(const char *s, float scale, int n, int budget);/* 0x455ff0 */
extern int  guiFindWidgetAnimResource_Metropolis(void *owner, int key);         /* 0x4c6578, Task 18 */
extern void guiMeasureAnimBounds_Metropolis(void *res, float *outW, float sx,
                                            float sy, float frame, float *outH);/* 0x4c46c0, Task 18 */
extern void memFillLike(void *dst, int value, int size);                        /* 0x11d534 */

extern float g_uiViewportWidth_Metropolis;   /* 0x245db8 */
extern float g_uiViewportHeight_Metropolis;  /* 0x245dbc */
extern float g_uiGlyphFactorA_Metropolis;    /* 0x245dd0, see note below */

/* NOTE on 0x245dd0.  Batch 3 pinned it as `maxGlyphWidth / screenHeight`, the
 * first of the two factors uiInitDefaultScreenMetrics stores (0x4d4e30 writes
 * it via $gp, 0x4ddc2c reads it via lui -- one symbol, two addressing modes,
 * the split-addressing case the handoff documents).  It is the ONLY reader in
 * the overlay, and it uses the factor as a VERTICAL extent: the text rect's
 * half-height is `cachedH * g_uiGlyphFactorA / vDiv`.  Either batch 3's
 * out-parameter order for 0x456080 is reversed, or retail deliberately uses a
 * width-derived quantity as the line height.  Recorded, not resolved: nothing
 * in this batch distinguishes the two, and renaming on a guess would spread
 * the error.  The observable behaviour is preserved either way.
 */

/* Alignment code -> factor.  Both axes use {3 -> 0}, but the other codes do
 * NOT agree, and the disagreement is real, not a transcription slip:
 *
 *      code   horizontal factor   vertical factor
 *        0          -1                  +1
 *        1          +1                  +1
 *        2          -1                  -1
 *        3           0                   0
 *
 * Code 0 is the one that differs.  It does not bite in practice because
 * uiInitBaseWidget seeds alignment 3/3 (centred, factor 0 on both axes), so a
 * widget only reaches code 0 if something set it explicitly.
 */

/* ==========================================================================
 * uiWidgetComputeAlignedRect_Metropolis  0x4db9f8  600 bytes / 150 words
 * proposed: uiWidgetComputeAlignedRect == TSV_symbol 0x4db9f8   (name retained)
 * contract: (widget, parentRect, outRect, applyAlignment) -> void
 * confidence: high; risks: all four pointers unchecked, exactly as retail
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: one marker at the tail, 0 hidden words inside the body
 *
 * THE OUTLIER.  Horizontal placement here is
 *
 *     x = anchorX - sizeX * (h + 1) / 2
 *
 * while the three derived clones below use
 *
 *     x = anchorX - sizeX / 2 + h * sizeX / 2
 *
 * Same value at h = 0 (centred), opposite at h = +/-1:
 *
 *     hAlign   generic (this)          derived (frame/text/anim)
 *       1      right edge at anchor    left edge at anchor
 *       3      centred                 centred
 *       0,2    left edge at anchor     right edge at anchor
 *
 * So alignment code 1 means "far edge" for a plain widget and "near edge" for
 * every derived widget.  Vertical placement is identical in all four.
 *
 * The redundant float assignments (`hDiv = 2.0f` re-stored in arms where it is
 * already 2.0, and `mov.s $f23,$f22` at 0x4dba7c where f23 already equals f22)
 * are preserved.  They are source-level redundancy that GCC did not fold, and
 * a byte-exact attempt needs them written out.
 */
void uiWidgetComputeAlignedRect_Metropolis(void *widget, const float *parent,
                                           float *out, int applyAlignment)
{
    char *w = (char *)widget;
    float hFactor = 0.0f, vFactor = 0.0f, hDiv = 2.0f, vDiv = 2.0f;
    float anchorX, anchorY, sizeX, sizeY, padX, padY, local[4];
    int h = 0, v = 0;

    if (applyAlignment) {
        uiWidgetGetAlignmentBits_Metropolis(widget, &h, &v);
        if (h == 3)      { hFactor =  0.0f; }
        else if (h == 1) { hFactor =  1.0f; }
        else             { hFactor = -1.0f; hDiv = 2.0f; }   /* redundant store, retail */
        if (v == 3)      { vFactor =  0.0f; }
        else if (v == 2) { vDiv = 2.0f; vFactor = -1.0f; }   /* redundant store, retail */
        else             { vDiv = 2.0f; vFactor =  1.0f; }   /* redundant store, retail */
    }

    anchorX = parent[0] + (parent[2] - parent[0]) * *(float *)(w + W_POS_X);
    anchorY = parent[1] + (parent[3] - parent[1]) * *(float *)(w + W_POS_Y);
    sizeX   = *(float *)(w + W_SIZE_X);
    sizeY   = *(float *)(w + W_SIZE_Y);

    out[0] = anchorX - sizeX * (hFactor + 1.0f) / hDiv;      /* <-- the outlier */
    out[1] = anchorY - sizeY / vDiv + sizeY * vFactor / vDiv;
    out[2] = out[0] + sizeX;
    out[3] = out[1] + sizeY;

    if (!uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING))
        return;

    /* Padding extends the rect in the DIRECTION OF THE PADDING'S SIGN, one
     * edge per axis -- it is not a symmetric inflate.  min() on the near edge
     * and max() on the far edge of the same value means a positive padX moves
     * only the right edge and a negative padX moves only the left.
     *
     * The zero-fill immediately below is dead: the 16-byte copy that follows
     * overwrites every byte of `local`.  Retail emits both (a `Rect t = {0};`
     * followed by `t = *out;`), so both are written here.  The four stores
     * back into `local` afterwards are dead too -- nothing reads it again.
     */
    padX = *(float *)(w + W_PAD_X);
    padY = *(float *)(w + W_PAD_Y);
    memFillLike(local, 0, 16);                    /* dead: fully overwritten */
    local[0] = out[0]; local[1] = out[1];         /* the ldl/ldr 16-byte copy */
    local[2] = out[2]; local[3] = out[3];

    local[0] = out[0] + padX;                     /* dead stores, retail */
    local[1] = out[1] + padY;
    local[2] = out[2] + padX;
    local[3] = out[3] + padY;

    out[0] = (out[0] + padX < out[0]) ? out[0] + padX : out[0];
    out[2] = (out[2] < out[2] + padX) ? out[2] + padX : out[2];
    out[3] = (out[3] < out[3] + padY) ? out[3] + padY : out[3];
    out[1] = (out[1] + padY < out[1]) ? out[1] + padY : out[1];
}

/* ==========================================================================
 * uiFrameWidgetComputeAlignedRect_Metropolis  0x4dc670  608 bytes / 152 words
 * uiTextWidgetComputeBaseRect_Metropolis      0x4dd400  608 bytes / 152 words
 * uiAnimWidgetComputeBaseRect_Metropolis      0x4df158  608 bytes / 152 words
 * proposed: all three names retained == TSV_symbols 0x4dc670 / 0x4dd400 / 0x4df158
 * contract: (widget, parentRect, outRect, applyAlignment) -> void
 * confidence: high; risks: pointers unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: 2 markers / 4 hidden words each (two nop pairs before div.s)
 *
 * Verified identical to one another instruction-for-instruction.  They are
 * written once here and aliased, with the three separate entry points kept so
 * the vtables and the symbol mapping stay honest.  Do NOT collapse them in a
 * byte-exact attempt: retail emits three distinct bodies at three addresses,
 * so the source must instantiate this three times (a shared static inline, or
 * three textual copies) rather than one function called three ways.
 *
 * Codegen note: the unconditional `beqz $0` at 0x4dc720 carries `lwc1 $f5,0($18)`
 * in its delay slot and branches PAST the identical `lwc1` at 0x4dc738, so the
 * parent-left load appears twice in the listing for two different paths.
 */
static void uiWidgetComputeDerivedAlignedRect(void *widget, const float *parent,
                                              float *out, int applyAlignment)
{
    char *w = (char *)widget;
    float hFactor = 0.0f, vFactor = 0.0f, hDiv = 2.0f, vDiv = 2.0f;
    float anchorX, anchorY, sizeX, sizeY, padX, padY, local[4];
    int h = 0, v = 0;

    if (applyAlignment) {
        uiWidgetGetAlignmentBits_Metropolis(widget, &h, &v);
        if (h == 3)      { hFactor =  0.0f; }
        else if (h == 1) { hFactor =  1.0f; }
        else             { hFactor = -1.0f; hDiv = 2.0f; }
        if (v == 3)      { vFactor =  0.0f; }
        else if (v == 2) { vDiv = 2.0f; vFactor = -1.0f; }
        else             { vDiv = 2.0f; vFactor =  1.0f; }
    }

    anchorX = parent[0] + (parent[2] - parent[0]) * *(float *)(w + W_POS_X);
    anchorY = parent[1] + (parent[3] - parent[1]) * *(float *)(w + W_POS_Y);
    sizeX   = *(float *)(w + W_SIZE_X);
    sizeY   = *(float *)(w + W_SIZE_Y);

    out[0] = anchorX - sizeX / hDiv + sizeX * hFactor / hDiv;  /* <-- differs from generic */
    out[1] = anchorY - sizeY / vDiv + sizeY * vFactor / vDiv;
    out[2] = out[0] + sizeX;
    out[3] = out[1] + sizeY;

    if (!uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING))
        return;

    padX = *(float *)(w + W_PAD_X);
    padY = *(float *)(w + W_PAD_Y);
    memFillLike(local, 0, 16);                    /* dead: fully overwritten */
    local[0] = out[0]; local[1] = out[1];
    local[2] = out[2]; local[3] = out[3];

    local[0] = out[0] + padX;                     /* dead stores, retail */
    local[1] = out[1] + padY;
    local[2] = out[2] + padX;
    local[3] = out[3] + padY;

    out[0] = (out[0] + padX < out[0]) ? out[0] + padX : out[0];
    out[2] = (out[2] < out[2] + padX) ? out[2] + padX : out[2];
    out[3] = (out[3] < out[3] + padY) ? out[3] + padY : out[3];
    out[1] = (out[1] + padY < out[1]) ? out[1] + padY : out[1];
}

void uiFrameWidgetComputeAlignedRect_Metropolis(void *w, const float *p, float *o, int a)
{ uiWidgetComputeDerivedAlignedRect(w, p, o, a); }

void uiTextWidgetComputeBaseRect_Metropolis(void *w, const float *p, float *o, int a)
{ uiWidgetComputeDerivedAlignedRect(w, p, o, a); }

void uiAnimWidgetComputeBaseRect_Metropolis(void *w, const float *p, float *o, int a)
{ uiWidgetComputeDerivedAlignedRect(w, p, o, a); }

/* ==========================================================================
 * uiTextWidgetComputeTextRect_Metropolis  0x4dda10  1096 bytes / 274 words
 * proposed: name retained == TSV_symbol 0x4dda10
 * contract: (widget, parentRect, outRect, applyAlignment) -> void
 * confidence: high; risks: text pointer trusted once non-null; no rect
 *             normalization, so two alignment codes emit an inverted rect
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: 1 marker / 2 hidden words (nop pair before div.s at 0x4ddc40)
 *
 * The rich one.  Selects a font, measures the string, applies two independent
 * optional scale corrections, places the result by alignment, remaps it into
 * the parent rect, and finally applies padding.
 *
 * FIVE findings that a byte-exact attempt needs:
 *
 * 1. The font dispatch has four arms and only two outcomes.  Mode 1 -> font 1;
 *    mode < 2, mode == 2, and every other value all -> font 0.  The `mode == 2`
 *    arm and the default arm are separate blocks emitting the same call, and
 *    0x4dda6c is an unconditional `beqz $0` into the default.  Written out in
 *    full below; folding it changes the branch layout.
 *
 * 2. The horizontal half-extent uses the MEASURED text width, the vertical
 *    half-extent uses the font-global factor at 0x245dd0.  See the note on
 *    that symbol above.
 *
 * 3. Alignment is folded into the DIVISOR, not just a multiplier: hDiv is
 *    +2 or -2.  For hAlign 0 and 2 the divisor is negative, which makes the
 *    half-extent negative and emits out[2] < out[0] -- an inverted rectangle.
 *    Same for vAlign 2 on the vertical axis.  Retail never normalizes it.
 *    The net placement still reads as right/bottom alignment, and it agrees
 *    with the derived-widget convention (code 1 = near edge), but consumers
 *    that assume left <= right will misbehave.  Preserved as-is.
 *
 * 4. The parent remap scales the ORIGIN only.  out[0] and out[1] are mapped
 *    through the parent rect; out[2] and out[3] are translated by the same
 *    delta.  Width and height survive the remap unchanged.
 *
 * 5. If the parent rect is exactly {0,0,1,1} the routine skips BOTH the remap
 *    and the whole padding block, returning the unremapped rect.  The test is
 *    four `c.eq.s` against exact 0.0f/1.0f -- an exact float compare, not an
 *    epsilon.  The last of the four is a `bc1tl` whose delay slot holds the
 *    epilogue's `ld $16,32($29)`, so it branches to 0x4dde2c (one instruction
 *    PAST the epilogue head) because that load has already retired.  That is
 *    GCC sharing the epilogue through a branch-likely slot, not a second exit.
 */
void uiTextWidgetComputeTextRect_Metropolis(void *widget, const float *parent,
                                            float *out, int applyAlignment)
{
    char *w = (char *)widget;
    const char *text;
    float normTextWidth, hFactor = 0.0f, vFactor = 0.0f, hDiv = 2.0f, vDiv = 2.0f;
    float halfW, halfH, scale, sx, sy, padX, padY, delta, local[4];
    int h = 0, v = 0, mode = *(int *)(w + W_FONT_MODE);

    /* Four arms, two outcomes -- see finding 1. */
    if (mode == 1)      vaFontSet_Metropolis(1);
    else if (mode < 2)  vaFontSet_Metropolis(0);
    else if (mode == 2) vaFontSet_Metropolis(0);
    else                vaFontSet_Metropolis(0);

    text = *(const char **)(w + W_TEXT);
    /* fontGetTextWidthScaled returns an INT: retail moves it through mtc1 +
     * cvt.s.w, the int-through-FPU idiom, before the divide. */
    normTextWidth = text ? (float)fontGetTextWidthScaled_Metropolis(text, 1.0f, -1)
                           / g_uiViewportWidth_Metropolis
                         : 0.0f;

    if (applyAlignment) {
        uiWidgetGetAlignmentBits_Metropolis(widget, &h, &v);
        if (h == 3)      { hDiv =  2.0f; hFactor = 0.0f; }
        else if (h == 1) { hDiv =  2.0f; hFactor = 1.0f; }
        else             { hDiv = -2.0f; hFactor = 1.0f; }   /* inverted rect */
        if (v == 3)      { vDiv =  2.0f; vFactor = 0.0f; }
        else if (v == 2) { vDiv = -2.0f; vFactor = 1.0f; }   /* inverted rect */
        else             { vDiv =  2.0f; vFactor = 1.0f; }
    }

    *(float *)(w + W_TEXT_CACHE_W) = *(float *)(w + W_SIZE_X);
    *(float *)(w + W_TEXT_CACHE_H) = *(float *)(w + W_SIZE_Y);

    /* Optional correction A: shrink to a width budget. */
    if (uiTextWidgetHasLocalFlag_Metropolis(widget, 1)) {
        text = *(const char **)(w + W_TEXT);
        scale = text ? fontComputeFitScale_Metropolis(
                           text, *(float *)(w + W_FIT_SCALE), -1,
                           (int)(*(float *)(w + W_FIT_WIDTH) * g_uiViewportWidth_Metropolis))
                     : 0.0f;
        *(float *)(w + W_TEXT_CACHE_W) *= scale;
        *(float *)(w + W_TEXT_CACHE_H) *= scale;
    }

    /* Optional correction B: normalized screen scale, per-axis. */
    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_TEXT_SCREEN_FIT)) {
        sx = 0.0f; sy = 0.0f;
        uiGetNormalizedScreenScale_Metropolis(&sx, &sy);
        *(float *)(w + W_TEXT_CACHE_W) *= sx;
        *(float *)(w + W_TEXT_CACHE_H) *= sy;
    }

    halfW = *(float *)(w + W_TEXT_CACHE_W) * normTextWidth / hDiv;
    halfH = *(float *)(w + W_TEXT_CACHE_H) * g_uiGlyphFactorA_Metropolis / vDiv;

    out[0] = *(float *)(w + W_POS_X) - halfW + halfW * hFactor;
    out[1] = *(float *)(w + W_POS_Y) - halfH + halfH * vFactor;
    out[2] = *(float *)(w + W_POS_X) + halfW + halfW * hFactor;
    out[3] = *(float *)(w + W_POS_Y) + halfH + halfH * vFactor;

    /* Exact-compare identity check -- finding 5. */
    if (parent[0] == 0.0f && parent[2] == 1.0f &&
        parent[1] == 0.0f && parent[3] == 1.0f)
        return;

    /* Origin remapped, extent translated -- finding 4. */
    delta  = (parent[2] - parent[0]) * out[0] + parent[0];
    out[2] = out[2] + (delta - out[0]);
    out[0] = delta;
    delta  = (parent[3] - parent[1]) * out[1] + parent[1];
    out[3] = out[3] + (delta - out[1]);
    out[1] = delta;

    if (!uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING))
        return;

    padX = *(float *)(w + W_PAD_X);
    padY = *(float *)(w + W_PAD_Y);
    memFillLike(local, 0, 16);                    /* dead: fully overwritten */
    local[0] = out[0]; local[1] = out[1];
    local[2] = out[2]; local[3] = out[3];

    local[0] = out[0] + padX;                     /* dead stores, retail */
    local[1] = out[1] + padY;
    local[2] = out[2] + padX;
    local[3] = out[3] + padY;

    out[0] = (out[0] + padX < out[0]) ? out[0] + padX : out[0];
    out[2] = (out[2] < out[2] + padX) ? out[2] + padX : out[2];
    out[3] = (out[3] < out[3] + padY) ? out[3] + padY : out[3];
    out[1] = (out[1] + padY < out[1]) ? out[1] + padY : out[1];
}

/* ==========================================================================
 * uiAnimWidgetComputeAnimRect_Metropolis  0x4df6e8  544 bytes / 136 words
 * proposed: name retained == TSV_symbol 0x4df6e8
 * contract: (widget, parentRect, outRect) -> void
 * confidence: high; risks: anim resource trusted; no applyAlignment parameter
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: 6 markers / 12 hidden words (a nop pair before each of six div.s)
 *
 * Three things separate this from the base-rect routine above:
 *
 * 1. THERE IS NO applyAlignment PARAMETER.  It takes three arguments and
 *    always reads the alignment bits.  Ghidra's prototype and the sibling
 *    routines both suggest a fourth; $7 is never touched.
 *
 * 2. Packed flag 0x100 short-circuits everything.  If set, the routine writes
 *    the unit rect {0,0,1,1} and returns without measuring.  The animation
 *    initializer (batch 25) ENABLES 0x100, so this is the default path for a
 *    freshly built animation widget: fill the parent, ignore your own size.
 *
 * 3. The extent comes from guiMeasureAnimBounds (Task 18, already
 *    reconstructed -- read as a contract, not rewritten), measured in pixels
 *    and then normalized by the viewport.  The stack pair is pre-seeded to
 *    (1.0f, 1.0f), so a measure that writes nothing leaves a one-pixel box,
 *    not a zero one.
 *
 * Codegen note: the horizontal alignment arm uses a BRANCH-LIKELY (`beql` at
 * 0x4df7c8) whose delay slot holds `mov.s $f24,$f20`.  It executes only when
 * hAlign == 1; on fall-through it is annulled and hFactor keeps -1.0f.
 * Reading it as an ordinary branch inverts the default alignment.
 */
void uiAnimWidgetComputeAnimRect_Metropolis(void *widget, const float *parent,
                                            float *out)
{
    char *w = (char *)widget;
    float hFactor = 0.0f, vFactor = 0.0f, hDiv = 2.0f, vDiv = 2.0f;
    float anchorX, anchorY, size[2];
    int h = 0, v = 0, res;

    uiWidgetGetAlignmentBits_Metropolis(widget, &h, &v);

    anchorX = parent[0] + (parent[2] - parent[0]) * *(float *)(w + W_POS_X);
    anchorY = parent[1] + (parent[3] - parent[1]) * *(float *)(w + W_POS_Y);
    size[0] = 1.0f;
    size[1] = 1.0f;

    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_ANIM_FILL_PARENT)) {
        out[1] = 0.0f; out[2] = 1.0f; out[0] = 0.0f; out[3] = 1.0f;
        return;                                   /* store order is retail's */
    }

    if (h == 3)      { hFactor =  0.0f; }
    else if (h == 1) { hFactor =  1.0f; hDiv = 2.0f; }   /* branch-likely arm */
    else             { hFactor = -1.0f; hDiv = 2.0f; }
    if (v == 3)      { vFactor =  0.0f; }
    else if (v == 2) { vDiv = 2.0f; vFactor = -1.0f; }
    else             { vDiv = 2.0f; vFactor =  1.0f; }

    res = guiFindWidgetAnimResource_Metropolis(*(void **)(w + W_ANIM_OWNER),
                                               *(int *)(w + W_ANIM_KEY));
    guiMeasureAnimBounds_Metropolis((void *)res, &size[0],
                                    *(float *)(w + W_SIZE_X),
                                    *(float *)(w + W_SIZE_Y),
                                    *(float *)(w + W_ANIM_FRAME), &size[1]);

    size[0] /= g_uiViewportWidth_Metropolis;
    size[1] /= g_uiViewportHeight_Metropolis;

    out[0] = anchorX - size[0] / hDiv + size[0] * hFactor / hDiv;
    out[1] = anchorY - size[1] / vDiv + size[1] * vFactor / vDiv;
    out[2] = out[0] + size[0];
    out[3] = out[1] + size[1];
}

/* ==========================================================================
 * uiTextAreaWidgetSetCenteredXPosition_Metropolis  0x4de438  92 bytes / 23 words
 * proposed : uiTextAreaWidgetCenterInRect  == uiTextAreaWidgetSetCenteredXPosition_Metropolis 0x4de438
 * contract: (widget, rect) -> void
 * confidence: high; risks: both pointers unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * THE TSV NAME IS WRONG, and wrong in a way that matters: it centres the
 * widget on BOTH axes, not just X.  It computes the rect's centre point --
 * `left + (right-left)/2` and `top + (bottom-top)/2` -- hands both to
 * uiWidgetSetBasePosition, and then clears the text-area cache pair at +0x34
 * (word) and +0x30 (byte), the same invalidation batch 25 pinned for every
 * text-area geometry mutation.  Published under a corrected name with the TSV
 * symbol retained in the mapping.
 *
 * Both scale factors are the literal 0.5f built by `lui $1,0x3f00`, shared
 * between the two axes in $f2.
 */
void uiTextAreaWidgetCenterInRect_Metropolis(void *widget, const float *rect)
{
    char *w = (char *)widget;
    uiWidgetSetBasePosition_Metropolis(widget,
                                       rect[0] + (rect[2] - rect[0]) * 0.5f,
                                       rect[1] + (rect[3] - rect[1]) * 0.5f);
    *(int *)(w + W_TA_LINE)           = 0;
    *(unsigned char *)(w + W_TA_DIRTY) = 0;
}
