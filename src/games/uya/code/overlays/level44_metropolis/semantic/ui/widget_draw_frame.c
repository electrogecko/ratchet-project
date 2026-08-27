/* Frame widget draw: fade state machine and the two frame backends
 * (Task 17, semantic reconstruction -- not linked).
 *
 * uiDrawFrameWidget runs a five-state alpha fade over the widget's four corner
 * colours, then dispatches to one of two backends depending on whether the
 * widget owns a streaming image provider or an atlas frame id.
 *
 * ---------------------------------------------------------------------------
 * THE FADE DISPATCH IS A JUMP TABLE, AND ITS CASE ORDER IS NOT ITS CODE ORDER.
 * 0x4dd0c0 is `jr $4` through a table at 0x39d650.  That table lives in a data
 * section objdump's code listing does not carry, so it was read out of the
 * ELF image directly (tmp/17-ui/rd.py).  It is:
 *
 *     state 0 -> 0x4dd0c8      state 3 -> 0x4dd11c
 *     state 1 -> 0x4dd150      state 4 -> 0x4dd0d0
 *     state 2 -> 0x4dd0fc
 *
 * The case bodies appear in memory as 0, 4, 2, 3, 1.  Inferring the mapping
 * from the order the blocks happen to sit in -- the obvious shortcut when the
 * table is not in the listing -- produces a state machine that is wrong for
 * four of the five states.  Read the table.
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

#define W_VTABLE      0x08
#define W_PAD_X       0x20
#define W_PAD_Y       0x24
#define W_BORDER_RGBA 0x28   /* flat colour for the optional padded pass      */
#define W_ROTATION    0x2c   /* radians; wrapped by angleWrapPi before use    */
#define W_COLOR_0     0x38   /* four corner colours, 0x38/0x3c/0x40/0x44      */
#define W_COLOR_1     0x3c
#define W_COLOR_2     0x40
#define W_COLOR_3     0x44
#define W_FRAME_ID    0x48   /* halfword                                     */
#define W_ATLAS_ID    0x4a   /* halfword                                     */
#define W_FADE_LEN    0x4c   /* byte, duration in ticks                      */
#define W_FADE_TICK   0x4d   /* byte, current tick                           */
#define W_FADE_STATE  0x4e   /* byte, 0..4; values >= 5 skip the machine     */
#define W_PROVIDER    0x50

#define VT_COMPUTE_RECT 0x20
#define WFLAG_APPLY_PADDING 0x40

extern int  uiWidgetHasPackedFlag_Metropolis(void *w, int mask);           /* 0x4db348 */
extern void uiWidgetAdjustRectNoop_Metropolis(void *w, float *rect);       /* 0x4db540, empty shim */
extern int  uiFrameWidgetDrawProviderFrame_Metropolis(void *w, const float *rect); /* 0x4dce30 */
extern void uiFrameWidgetDrawAtlasFrame_Metropolis(void *w, const float *rect);    /* 0x4dcb30 */
extern void renderDrawScreenRectOutline_Metropolis(int x0, int y0, int x1, int y1,
                                                   int flags, const unsigned int *colors); /* 0x44de08 */
extern void renderDrawUiTexturedRect_Metropolis(int x, int y, int w, int h,
                                                int a, int b, int u, int v,
                                                float rotation,
                                                unsigned long color,
                                                unsigned long tex);        /* 0x44cb80 */
extern int  hudTextureResolveFrameIndex_Metropolis(int frameId, int atlasId);/* 0x45d820 */
extern void hudTextureDrawFrameQuadRotatedColoredCorners_Metropolis(
                int frame, const unsigned int *colors,
                float cx, float cy, float halfW, float halfH, float angle); /* 0x45dfb0 */
extern void *levelTextureBuildScratchFrameTex_Metropolis(void *desc);      /* 0x465398 */
extern float angleWrapPi_Metropolis(float radians);                        /* 0x452f98 */

extern float g_uiViewportWidth_Metropolis;   /* 0x245db8 */
extern float g_uiViewportHeight_Metropolis;  /* 0x245dbc */

/* ==========================================================================
 * uiDrawFrameWidget_Metropolis  0x4dd048  948 bytes / 237 words
 * proposed: name retained == TSV_symbol 0x4dd048
 * contract: (widget, parentRect) -> void
 * confidence: high; risks: provider vtable trusted; fade byte arithmetic is
 *             unsigned and wraps; division by W_FADE_LEN is unguarded
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * THE FADE MACHINE.  Runs only when the widget owns a provider; a null
 * provider skips the whole block, and the colour save/restore at the tail is
 * gated on the same condition, so the two stay symmetric and the modulated
 * colours never leak into a later frame.
 *
 *   state 0  idle/opaque.  Clears the tick and JUMPS PAST the scale block, so
 *            the corner alphas pass through at full strength.
 *   state 4  fading out.  tick++ toward W_FADE_LEN; on overshoot the tick is
 *            clamped to the duration and the state becomes 2.
 *   state 2  ready-to-swap.  Calls provider vtable +8 with (frameId - 1),
 *            sets state 3, and FALLS THROUGH INTO CASE 3 -- there is no break.
 *   state 3  waiting.  tick = duration, and if the provider's first word is 2
 *            (the "transfer complete" state batch 23 pinned) the state becomes
 *            1.  Then forces all four alphas to 0: the frame is invisible for
 *            the whole of state 3.
 *   state 1  fading in.  tick-- toward 0; at zero the state and tick both
 *            reset to 0.
 *
 * A state byte >= 5 skips the dispatch entirely (`sltiu $2,$3,5`) and leaves
 * the colours untouched.
 *
 * Alpha scaling is integer: `alpha * (duration - tick) / duration`, four
 * separate `mult`/`div` pairs, each result masked to 8 bits.  These are the
 * R5900 three-operand `mult rd,rs,rt` and plain `div` -- NOT `mult1`/`div1`,
 * which would use the second pipeline and would be a hand-written tell.  There
 * are zero `mult1`/`div1` sites in the overlay.  Note the division is by
 * W_FADE_LEN with no zero check.
 *
 * Two more findings:
 *
 * - IF ALL FOUR ALPHAS COME OUT ZERO the routine still computes the rect and
 *   still calls the no-op adjust hook, then skips both draw passes via a
 *   `bnezl`.  The vtable rect call is not skipped, so its side effects happen
 *   on invisible frames too.
 *
 * - THE ATLAS BACKEND SUPPRESSES THE BORDER PASS.  The selector variable is 1
 *   when there is no frame id, the provider pointer when the provider backend
 *   ran, and 0 after the atlas backend -- and 0 skips the outline/quad block
 *   below.  So a frame drawn from the atlas never gets the padded outline or
 *   the corner-coloured quad; a frame drawn from a provider gets both.
 */
void uiDrawFrameWidget_Metropolis(void *widget, const float *parent)
{
    char *w = (char *)widget;
    unsigned int c0, c1, c2, c3, colors[4], saved[4];
    unsigned int a0, a1, a2, a3;
    unsigned char len, tick;
    float rect[4];
    int allTransparent = 0, selector;

    c0 = *(unsigned int *)(w + W_COLOR_0);
    c1 = *(unsigned int *)(w + W_COLOR_1);
    c2 = *(unsigned int *)(w + W_COLOR_2);
    c3 = *(unsigned int *)(w + W_COLOR_3);
    a0 = c0 >> 24; a1 = c1 >> 24; a2 = c2 >> 24; a3 = c3 >> 24;

    if (*(void **)(w + W_PROVIDER) != 0) {
        int scale = 1;
        if ((unsigned char)*(w + W_FADE_STATE) < 5) {
            switch (*(unsigned char *)(w + W_FADE_STATE)) {
            case 0:
                *(unsigned char *)(w + W_FADE_TICK) = 0;
                scale = 0;                      /* jumps past the scale block */
                break;
            case 4:
                len  = *(unsigned char *)(w + W_FADE_LEN);
                tick = *(unsigned char *)(w + W_FADE_TICK);
                *(unsigned char *)(w + W_FADE_TICK) = (unsigned char)(tick + 1);
                if (len < (unsigned char)(tick + 1)) {
                    *(unsigned char *)(w + W_FADE_TICK)  = len;
                    *(unsigned char *)(w + W_FADE_STATE) = 2;
                }
                break;
            case 2:
                (*(void (**)(void *, int))
                    (*(char **)(*(char **)(w + W_PROVIDER) + 4) + 8))(
                        *(void **)(w + W_PROVIDER),
                        *(unsigned short *)(w + W_FRAME_ID) - 1);
                *(unsigned char *)(w + W_FADE_STATE) = 3;
                /* FALLS THROUGH into case 3 -- retail has no break here */
            case 3:
                *(unsigned char *)(w + W_FADE_TICK) =
                    *(unsigned char *)(w + W_FADE_LEN);
                if (**(int **)(w + W_PROVIDER) == 2)
                    *(unsigned char *)(w + W_FADE_STATE) = 1;
                a0 = a1 = a2 = a3 = 0;
                scale = 0;
                break;
            case 1:
                tick = *(unsigned char *)(w + W_FADE_TICK);
                *(unsigned char *)(w + W_FADE_TICK) = (unsigned char)(tick - 1);
                if ((unsigned char)(tick - 1) == 0) {
                    *(unsigned char *)(w + W_FADE_STATE) = 0;
                    *(unsigned char *)(w + W_FADE_TICK)  = 0;
                }
                break;
            }
            if (scale) {
                len  = *(unsigned char *)(w + W_FADE_LEN);
                tick = *(unsigned char *)(w + W_FADE_TICK);
                a3 = (a3 * (len - tick) / len) & 0xff;
                a0 = (a0 * (len - tick) / len) & 0xff;
                a1 = (a1 * (len - tick) / len) & 0xff;
                a2 = (a2 * (len - tick) / len) & 0xff;
            }
        }
        allTransparent = (a0 == 0 && a1 == 0 && a2 == 0 && a3 == 0);
        *(unsigned int *)(w + W_COLOR_0) = (a0 << 24) | (c0 & 0x00ffffff);
        *(unsigned int *)(w + W_COLOR_1) = (a1 << 24) | (c1 & 0x00ffffff);
        *(unsigned int *)(w + W_COLOR_2) = (a2 << 24) | (c2 & 0x00ffffff);
        *(unsigned int *)(w + W_COLOR_3) = (a3 << 24) | (c3 & 0x00ffffff);
    }

    (*(void (**)(void *, const float *, float *, int))
        (*(char **)(w + W_VTABLE) + VT_COMPUTE_RECT))(widget, parent, rect, 1);
    uiWidgetAdjustRectNoop_Metropolis(widget, rect);          /* empty shim */

    if (!allTransparent) {
        selector = 1;
        if (*(unsigned short *)(w + W_FRAME_ID) != 0) {
            if (*(void **)(w + W_PROVIDER) != 0) {
                uiFrameWidgetDrawProviderFrame_Metropolis(widget, rect);
                selector = (int)*(void **)(w + W_PROVIDER);
            } else {
                uiFrameWidgetDrawAtlasFrame_Metropolis(widget, rect);
                selector = 0;                    /* suppresses the border pass */
            }
        }
        if (selector != 0) {
            if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING)) {
                unsigned int flat = *(unsigned int *)(w + W_BORDER_RGBA);
                colors[0] = colors[1] = colors[2] = colors[3] = flat;
                renderDrawScreenRectOutline_Metropolis(
                    (int)((rect[0] + *(float *)(w + W_PAD_X)) * g_uiViewportWidth_Metropolis),
                    (int)((rect[1] + *(float *)(w + W_PAD_Y)) * g_uiViewportHeight_Metropolis),
                    (int)((rect[2] + *(float *)(w + W_PAD_X)) * g_uiViewportWidth_Metropolis),
                    (int)((rect[3] + *(float *)(w + W_PAD_Y)) * g_uiViewportHeight_Metropolis),
                    0, colors);
            }
            saved[0] = *(unsigned int *)(w + W_COLOR_0);
            saved[1] = *(unsigned int *)(w + W_COLOR_1);
            saved[2] = *(unsigned int *)(w + W_COLOR_2);
            saved[3] = *(unsigned int *)(w + W_COLOR_3);
            colors[0] = saved[0]; colors[1] = saved[1];   /* the ldl/ldr copy */
            colors[2] = saved[2]; colors[3] = saved[3];
            renderDrawScreenRectOutline_Metropolis(
                (int)(rect[0] * g_uiViewportWidth_Metropolis),
                (int)(rect[1] * g_uiViewportHeight_Metropolis),
                (int)(rect[2] * g_uiViewportWidth_Metropolis),
                (int)(rect[3] * g_uiViewportHeight_Metropolis),
                0, colors);
        }
    }

    if (*(void **)(w + W_PROVIDER) != 0) {
        *(unsigned int *)(w + W_COLOR_3) = c3;
        *(unsigned int *)(w + W_COLOR_0) = c0;
        *(unsigned int *)(w + W_COLOR_1) = c1;
        *(unsigned int *)(w + W_COLOR_2) = c2;
    }
}

/* ==========================================================================
 * uiFrameWidgetDrawProviderFrame_Metropolis  0x4dce30  532 bytes / 133 words
 * proposed: name retained == TSV_symbol 0x4dce30
 * contract: (widget, rect) -> int      (ALWAYS 0)
 * confidence: high; risks: provider vtable and descriptor trusted
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Draws only when the provider's first word is exactly 2 -- the "transfer
 * complete, source usable" state from batch 23.  Every other state returns
 * without drawing.  The return value is a hard-coded 0 and the sole caller
 * discards it, so the int return is vestigial.
 *
 * TWO PASSES, NOT TWO ALTERNATIVES.  With packed flag 0x40 set it draws a
 * padded backdrop first, using the flat colour at +0x28; then, unconditionally,
 * it draws the frame itself at the unpadded rect using corner colour 0.  Each
 * pass makes its OWN call to provider vtable +0x18 and its own call to
 * levelTextureBuildScratchFrameTex -- the descriptor is not shared between
 * them, so a provider whose descriptor changes between the two calls will draw
 * two different textures.
 *
 * The colour argument is zero-extended from 32 to 64 bits (`dsll32`/`dsrl32`)
 * and passed, with the texture handle, in the stack argument area at sp+0 and
 * sp+8 -- this build passes integer arguments in $4..$11 and spills the ninth
 * onward to the stack base, so those two `sd` stores are arguments, not locals.
 */
int uiFrameWidgetDrawProviderFrame_Metropolis(void *widget, const float *rect)
{
    char *w = (char *)widget;
    void *provider = *(void **)(w + W_PROVIDER);
    void *desc, *tex;
    float x0, y0, x1, y1;

    if (*(int *)provider != 2)
        return 0;

    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING)) {
        desc = (*(void *(**)(void *))(*(char **)((char *)provider + 4) + 0x18))(provider);
        x0 = rect[0] + *(float *)(w + W_PAD_X);
        y0 = rect[1] + *(float *)(w + W_PAD_Y);
        x1 = rect[2] + *(float *)(w + W_PAD_X);
        y1 = rect[3] + *(float *)(w + W_PAD_Y);
        tex = levelTextureBuildScratchFrameTex_Metropolis(desc);
        renderDrawUiTexturedRect_Metropolis(
            (int)(x0 * g_uiViewportWidth_Metropolis),
            (int)(y0 * g_uiViewportHeight_Metropolis),
            (int)((x1 - x0) * g_uiViewportWidth_Metropolis),
            (int)((y1 - y0) * g_uiViewportHeight_Metropolis),
            0, 0, *(int *)((char *)desc + 8), *(int *)((char *)desc + 12),
            *(float *)(w + W_ROTATION),
            (unsigned int)*(unsigned int *)(w + W_BORDER_RGBA),
            (unsigned long)tex);
    }

    desc = (*(void *(**)(void *))(*(char **)((char *)provider + 4) + 0x18))(provider);
    tex  = levelTextureBuildScratchFrameTex_Metropolis(desc);
    renderDrawUiTexturedRect_Metropolis(
        (int)(rect[0] * g_uiViewportWidth_Metropolis),
        (int)(rect[1] * g_uiViewportHeight_Metropolis),
        (int)((rect[2] - rect[0]) * g_uiViewportWidth_Metropolis),
        (int)((rect[3] - rect[1]) * g_uiViewportHeight_Metropolis),
        0, 0, *(int *)((char *)desc + 8), *(int *)((char *)desc + 12),
        *(float *)(w + W_ROTATION),
        (unsigned int)*(unsigned int *)(w + W_COLOR_0),
        (unsigned long)tex);
    return 0;
}

/* ==========================================================================
 * uiFrameWidgetDrawAtlasFrame_Metropolis  0x4dcb30  768 bytes / 192 words
 * proposed: name retained == TSV_symbol 0x4dcb30
 * contract: (widget, rect) -> void
 * confidence: high; risks: resolved frame index used without a validity check
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Same two-pass shape as the provider backend, but the geometry is expressed
 * as CENTRE + HALF-EXTENT rather than corner + size, and the four corner
 * colours survive into the final call instead of a single flat colour.
 *
 * THE OPENING ldl/ldr COPY IS LOAD-BEARING.  The routine builds the corner
 * colour array at sp+16 and immediately copies it to sp+0.  That backup exists
 * because the padded pass overwrites sp+16..31 with four copies of the flat
 * border colour; the main pass then restores the corner colours from sp+0.
 * Deleting the copy as "redundant" silently makes every padded frame draw its
 * border colour twice.
 *
 * Both passes round the centre and half-extent to whole pixels through
 * `trunc.w.s` + `mfc1` and then convert straight back to float with
 * `mtc1` + `cvt.s.w` before the call -- the same deliberate pixel snap
 * uiDrawTextWidget uses.
 *
 * +0x2c is a ROTATION IN RADIANS: both passes pass it through angleWrapPi
 * before handing it to the quad renderer.
 */
void uiFrameWidgetDrawAtlasFrame_Metropolis(void *widget, const float *rect)
{
    char *w = (char *)widget;
    unsigned int colors[4], backup[4], padColors[4];
    float cx, cy, halfW, halfH;
    int frame;

    frame = hudTextureResolveFrameIndex_Metropolis(*(unsigned short *)(w + W_FRAME_ID),
                                                   *(unsigned short *)(w + W_ATLAS_ID));
    colors[0] = *(unsigned int *)(w + W_COLOR_0);
    colors[1] = *(unsigned int *)(w + W_COLOR_1);
    colors[2] = *(unsigned int *)(w + W_COLOR_2);
    colors[3] = *(unsigned int *)(w + W_COLOR_3);
    backup[0] = colors[0]; backup[1] = colors[1];   /* the load-bearing copy */
    backup[2] = colors[2]; backup[3] = colors[3];

    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING)) {
        unsigned int flat = *(unsigned int *)(w + W_BORDER_RGBA);
        float x0 = rect[0] + *(float *)(w + W_PAD_X);
        float x1 = rect[2] + *(float *)(w + W_PAD_X);
        float y0 = rect[1] + *(float *)(w + W_PAD_Y);
        float y1 = rect[3] + *(float *)(w + W_PAD_Y);
        halfW = (x1 - x0) * 0.5f;
        halfH = (y1 - y0) * 0.5f;
        cx = x0 + halfW;
        cy = y0 + halfH;
        colors[0] = colors[1] = colors[2] = colors[3] = flat;
        padColors[0] = padColors[1] = padColors[2] = padColors[3] = flat;
        hudTextureDrawFrameQuadRotatedColoredCorners_Metropolis(
            frame, padColors,
            (float)(int)(cx    * g_uiViewportWidth_Metropolis),
            (float)(int)(cy    * g_uiViewportHeight_Metropolis),
            (float)(int)(halfW * g_uiViewportWidth_Metropolis),
            (float)(int)(halfH * g_uiViewportHeight_Metropolis),
            angleWrapPi_Metropolis(*(float *)(w + W_ROTATION)));
    }

    halfW = (rect[2] - rect[0]) * 0.5f;
    halfH = (rect[3] - rect[1]) * 0.5f;
    cx = rect[0] + halfW;
    cy = rect[1] + halfH;
    colors[0] = backup[0]; colors[1] = backup[1];   /* restore corner colours */
    colors[2] = backup[2]; colors[3] = backup[3];
    hudTextureDrawFrameQuadRotatedColoredCorners_Metropolis(
        frame, colors,
        (float)(int)(cx    * g_uiViewportWidth_Metropolis),
        (float)(int)(cy    * g_uiViewportHeight_Metropolis),
        (float)(int)(halfW * g_uiViewportWidth_Metropolis),
        (float)(int)(halfH * g_uiViewportHeight_Metropolis),
        angleWrapPi_Metropolis(*(float *)(w + W_ROTATION)));
}
