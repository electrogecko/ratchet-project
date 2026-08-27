/* Text-area widget draw: four print passes and a marquee state machine
 * (Task 17, semantic reconstruction -- not linked).
 *
 * The largest routine in the widget cluster.  It picks one of two font
 * back-ends, builds a 24-byte stack "window" descriptor for it, and -- when the
 * text does not fit its rectangle -- drives a three-phase auto-scroll.
 *
 * FOUR PRINT PASSES, and which ones run is decided by two independent tests:
 *
 *   aux+0x18 != 0   -> pass D  (list printer, no padding)          0x4deed0
 *   aux+0x18 == 0:
 *       packedFlag(0x40) && aux+0x18 != 0 -> pass A (see note)     0x4de62c
 *       aux+0x48 & 4  -> pass B (scaled printer, MEASURE)          0x4de8dc
 *                        then the scroll machine, then pass C
 *       otherwise     -> pass C (scaled printer, DRAW)             0x4deccc
 *
 * Pass A's guard is `packedFlag(0x40) && aux+0x18 != 0`, but the very next
 * test at 0x4de8b8 sends every `aux+0x18 != 0` case to pass D.  So pass A runs
 * only as a PRE-PASS to pass D, never on its own: the padded print happens
 * first, then the unpadded one.  Reading pass A as an alternative to pass D
 * gets the drop-shadow layering backwards.
 *
 * ---------------------------------------------------------------------------
 * THREE DELAY-SLOT READINGS THIS FUNCTION TURNS ON.  Each one inverts a
 * behaviour if read as ordinary straight-line code.
 *
 * 1. THE JUSTIFY FLAGS (0x4de5f8..0x4de610).  A movz/movn pair straddling a
 *    call:
 *
 *        ori   $2,$17,0x2        ; $2 = flags|2      <-- BEFORE the call
 *        jal   uiWidgetHasPackedFlag
 *        movz  $17,$2,$3         ; DELAY SLOT: uses the PRE-CALL $2 and $3
 *        ori   $3,$17,0x20
 *        movn  $17,$3,$2         ; uses the POST-CALL $2 = the return value
 *
 *    The movz runs in the delay slot, so it sees $2/$3 as they were before the
 *    jal -- $3 is `vJustify ^ 1`, and movz WRITES WHEN THAT IS ZERO, i.e. when
 *    vJustify == 1.  The movn runs after the call returns, so its condition
 *    register is the packed-flag RESULT, not the stale `flags|2`.  Net:
 *
 *        flags = (hJustify == 1) | (vJustify == 1 ? 2 : 0)
 *                                | (packedFlag(0x40) ? 0x20 : 0)
 *
 *    Read the movz as post-call and bit 1 tracks the wrong operand; read the
 *    movn as pre-call and `flags|2` is never zero, so bit 5 becomes
 *    unconditional and every text area gets padding metrics it should not.
 *
 * 2. THE MEASURE-BIT CLEAR (0x4deaec).  `bc1f` is an ordinary branch, so its
 *    delay slot `and $17,$17,-5` executes on BOTH paths.  Bit 2 (value 4) is
 *    set for the measuring pass B and is ALWAYS cleared before pass C draws,
 *    whether or not the text overflowed.  It looks like it belongs to the
 *    overflow arm and does not.
 *
 * 3. THE SCROLL-RESET SELECT (0x4debe8).  `beqzl` is branch-LIKELY; its delay
 *    slot `mov.s $f1,$f0` is annulled on fall-through.  So the reset value is
 *    the computed height only when aux+0x48 bit 4 is CLEAR; with the bit set
 *    the value stays 0.0f.
 * ---------------------------------------------------------------------------
 *
 * THE WINDOW DESCRIPTOR is 24 bytes of halfwords at sp+32, rebuilt from
 * scratch for every pass:
 *
 *   +0  top      +2  bottom   +4  left     +6  right    (pixels)
 *   +8  anchorX  +10 anchorY  +12 outW     +14 outH     (+12/+14 are OUT)
 *   +16 lineSpacing  +18 flags  +20 shadowX<<4  +22 shadowY/16 remainder
 *
 * +12/+14 are written by the printer and read back afterwards.  Passes B and C
 * divide them by the viewport to get normalized extents; PASS D DOES NOT -- it
 * stores raw pixels into the same two locals, which are then never read again.
 * Those two stores at 0x4df098/0x4df0ac are dead.
 *
 * Bit 3 (value 8) of the flags is set unless BOTH drop-shadow components
 * (aux+0x3c, aux+0x40) are exactly 0.0f -- two `c.eq.s` against a zeroed
 * register, an exact compare with no epsilon.
 */
#include "uya_overlay_types.h"

#define W_VTABLE        0x08
#define W_PAD_X         0x20
#define W_PAD_Y         0x24
#define W_STYLE         0x28   /* lwu, forwarded untouched                    */
#define W_AUX           0x2c
#define W_CACHE_VALID   0x30   /* byte; pass C sets it, CenterInRect clears it*/
#define W_CACHE_HEIGHT  0x34   /* float; pass C fills it                      */

/* Text-area auxiliary block (0x5c bytes, batch 25). */
#define A_TEXT          0x10   /* scaled-printer string                       */
#define A_LIST          0x14   /* list-printer payload                        */
#define A_LIST_COUNT    0x18   /* lh; NON-ZERO selects the list printer       */
#define A_LIST_COUNT2   0x1a   /* lh                                          */
#define A_SCALE         0x28   /* float, $f12 to both printers                */
#define A_OUT_X         0x2c   /* float, normalized measured width            */
#define A_OUT_Y         0x30   /* float, normalized measured height           */
#define A_COLOR         0x34   /* lwu                                         */
#define A_COLOR2        0x38   /* lwu, list printer only                      */
#define A_SHADOW_X      0x3c   /* float                                       */
#define A_SCROLL_Y      0x40   /* float; doubles as the marquee offset        */
#define A_LINE_SPACING  0x44   /* float                                       */
#define A_FLAGS         0x48   /* lhu                                         */
#define A_DWELL_POST    0x4c   /* lhu, reload for phase 2 -> 0                */
#define A_SCROLL_SPEED  0x50   /* float, subtracted per frame in phase 1      */
#define A_DWELL_MID     0x54   /* lhu, reload for phase 1 -> 2                */
#define A_COUNTDOWN     0x56   /* lhu                                         */
#define A_FONT_MODE     0x58   /* lbu                                         */
#define A_SCROLL_PHASE  0x59   /* lbu, 0/1/2 -- see the reconciliation note   */
#define A_SCROLL_ARMED  0x5a   /* lbu                                         */

#define AFLAG_CENTRE_X     0x01
#define AFLAG_MEASURE_PASS 0x04
#define AFLAG_RESET_ZERO   0x10
#define AFLAG_SEED_HEIGHT  0x40

#define VT_COMPUTE_RECT    0x20
#define WFLAG_APPLY_PADDING 0x40

/* NOTE reconciling A_SCROLL_PHASE with batch 25.  That batch recorded
 * uiTextAreaWidgetSetScrollOffset as storing `!resetOnUpdate` at aux+0x59.
 * Here the same byte is plainly a three-phase marquee state, incremented to 1
 * and 2 and reset to 0.  The two readings agree rather than conflict: the
 * setter seeds the phase, so `resetOnUpdate == false` starts the text already
 * in the scrolling phase and `true` starts it in the leading dwell.  The field
 * is a phase; `!resetOnUpdate` is just what the setter happens to seed it with.
 *
 * NOTE on A_LIST_COUNT.  Batch 25 records the text-area message range as
 * defaulting to -1.  If that range is this halfword, then a freshly
 * initialized text area takes the list-printer path (pass D) because -1 is
 * non-zero, and the scaled paths only become reachable once something writes
 * zero.  Stated as a tension rather than a conclusion: nothing in this
 * function identifies the field, and the observable rule -- non-zero selects
 * the list printer -- holds either way.
 */

extern int   uiWidgetHasPackedFlag_Metropolis(void *w, int mask);            /* 0x4db348 */
extern void  uiWidgetAdjustRectNoop_Metropolis(void *w, float *rect);        /* 0x4db540, empty shim */
extern void  uiTextAreaWidgetGetJustifyFlags_Metropolis(void *w, int *h, int *v); /* 0x4de378 */
extern void  uiEmitDefaultTex1Register_Metropolis(void);                     /* 0x4d4c18 */
extern void  vaFontSet_Metropolis(int font);                                 /* 0x4534e8 */
extern void  fontEnableColorEscapes_Metropolis(void);                        /* 0x4560a0 */
extern void  fontDisableColorEscapes_Metropolis(void);                       /* 0x4560c0 */
extern void  fontPrintWindowScaled_Metropolis(void *window, unsigned int color,
                                              const char *text, int count,
                                              int flags, void *ctx, float scale); /* 0x456840 */
extern void  fontPrintWindowListWrapper_Metropolis(void *window, unsigned int color,
                                                   void *list, int count, void *tex,
                                                   void *table, int count2,
                                                   unsigned int color2, float scale,
                                                   int *outW, int *outH);    /* 0x456860 */
extern void *vaGetEffectTex_Metropolis(int which);                           /* 0x44afb8 */

extern float g_uiViewportWidth_Metropolis;   /* 0x245db8 */
extern float g_uiViewportHeight_Metropolis;  /* 0x245dbc */
extern float g_uiDrawOffsetX_Metropolis;     /* 0x245db0 */
extern float g_uiDrawOffsetY_Metropolis;     /* 0x245db4 */
extern void *g_uiTextAreaPrintContext_Metropolis; /* 0x2415cc */
extern void  g_uiTextAreaListTable_Metropolis;    /* 0x3b8fa0 */

/* The window descriptor, laid out exactly as the halfword stores build it. */
typedef struct {
    short top, bottom, left, right;
    short anchorX, anchorY;
    short outW, outH;
    short lineSpacing, flags;
    short shadowXScaled, shadowYFrac;
} uiTextWindow;

/* ==========================================================================
 * uiDrawTextAreaWidget_Metropolis  0x4de4b0  3236 bytes / 809 words
 * proposed: name retained == TSV_symbol 0x4de4b0
 * contract: (widget, parentRect) -> void
 * confidence: high on control flow, arithmetic and the scroll machine;
 *             MEDIUM on the two font printers' argument names (0x456840 and
 *             0x456860 are outside this cluster and were read only at their
 *             call sites)
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: 1 marker / 2 hidden words (nop pair before div.s at 0x4de850)
 *
 * Early out: BOTH aux+0x10 and aux+0x14 must be null for the routine to
 * return without drawing -- either one alone is enough to proceed, even though
 * only one of them will be used depending on the printer selected.
 *
 * The font dispatch is the same four-arm/two-outcome shape as
 * uiTextWidgetComputeTextRect: mode 1 selects font 1, and mode < 2, mode == 2
 * and every other value all select font 0 through three separate call sites.
 *
 * THE MARQUEE.  Runs only when the measured height exceeds the rectangle
 * height, and only after the measuring pass B has produced that height:
 *
 *   phase 0  leading dwell.  If not yet armed and aux+0x48 bit 6 is set, seed
 *            the scroll offset to rectHeight + 0.005f.  Count aux+0x56 down;
 *            at zero advance to phase 1, arm, and re-seed the offset (see
 *            delay-slot reading 3 for which value).
 *   phase 1  scrolling.  Subtract aux+0x50 from the offset every frame.  When
 *            the text has fully cleared the top edge, reload aux+0x56 from
 *            aux+0x54 and advance to phase 2.  The subtraction happens on both
 *            arms -- only the reload and the advance are conditional.
 *   phase 2  trailing dwell.  Count down; at zero reload aux+0x56 from
 *            aux+0x4c, return to phase 0, and reset the offset to 0.0f when
 *            aux+0x48 bit 4 is set, otherwise to rectHeight + 0.005f.
 *
 * Phase 0's completion path FALLS THROUGH into phase 1's body in the same
 * frame -- there is no branch between them at 0x4debfc.  Phases 3 and above
 * are inert.  0x3ba3d70a is 0.005f, the same literal the base-widget
 * initializer uses for padding.
 *
 * Pass C is the only pass that writes the widget-level cache: it stores 1 at
 * +0x30 and the normalized measured height at +0x34 -- exactly the pair
 * uiTextAreaWidgetCenterInRect and every geometry setter clear.
 */
void uiDrawTextAreaWidget_Metropolis(void *widget, const float *parent)
{
    char *w = (char *)widget;
    char *aux = *(char **)(w + W_AUX);
    float rect[4], anchorX, top, padX, padY, measuredW = 0.0f, measuredH = 0.0f;
    float shadowPix, frac;
    uiTextWindow win;
    int h = 0, v = 0, flags, mode, padded;
    void *tex;

    if (*(int *)(aux + A_TEXT) == 0 && *(int *)(aux + A_LIST) == 0)
        return;

    mode = *(unsigned char *)(aux + A_FONT_MODE);
    if (mode == 1)      vaFontSet_Metropolis(1);
    else if (mode < 2)  vaFontSet_Metropolis(0);
    else if (mode == 2) vaFontSet_Metropolis(0);
    else                vaFontSet_Metropolis(0);

    (*(void (**)(void *, const float *, float *, int))
        (*(char **)(w + W_VTABLE) + VT_COMPUTE_RECT))(widget, parent, rect, 1);
    uiWidgetAdjustRectNoop_Metropolis(widget, rect);          /* empty shim */

    anchorX = rect[0];
    if (*(unsigned short *)(aux + A_FLAGS) & AFLAG_CENTRE_X)
        anchorX += (rect[2] - rect[0]) * 0.5f;
    top = rect[1];

    uiTextAreaWidgetGetJustifyFlags_Metropolis(widget, &h, &v);
    /* delay-slot reading 1 -- see the header block */
    flags  = (h == 1) ? 1 : 0;
    if (v == 1) flags |= 2;
    padded = uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING);
    if (padded) flags |= 0x20;
    padX = *(float *)(w + W_PAD_X);
    padY = *(float *)(w + W_PAD_Y);

    /* ---- pass A: padded list pre-pass ---------------------------------- */
    if (uiWidgetHasPackedFlag_Metropolis(widget, WFLAG_APPLY_PADDING)
            && *(short *)(aux + A_LIST_COUNT) != 0) {
        int outW = 0, outH = 0;
        fontDisableColorEscapes_Metropolis();
        win.left   = (short)((rect[0] + padX) * g_uiViewportWidth_Metropolis);
        win.right  = (short)((rect[2] + padX) * g_uiViewportWidth_Metropolis);
        win.top    = (short)((rect[1] + padY) * g_uiViewportHeight_Metropolis);
        win.bottom = (short)((rect[3] + padY) * g_uiViewportHeight_Metropolis);
        win.anchorX = (short)((anchorX + padX) * g_uiViewportWidth_Metropolis);
        win.anchorY = (flags & 2)
            ? (short)(((rect[1] + padY)
                       + ((rect[3] + padY) - (rect[1] + padY)) * 0.5f)
                      * g_uiViewportHeight_Metropolis)
            : (short)((top + padY) * g_uiViewportHeight_Metropolis);
        win.outW = 0; win.outH = 0;
        win.flags = (short)flags;
        shadowPix = *(float *)(aux + A_SCROLL_Y) * g_uiViewportHeight_Metropolis;
        win.anchorY = (short)(win.anchorY + (int)shadowPix);
        frac = (shadowPix - (float)(int)shadowPix) * 16.0f;
        win.shadowYFrac = (short)(int)frac;
        if (*(float *)(aux + A_SHADOW_X) != 0.0f
                || *(float *)(aux + A_SCROLL_Y) != 0.0f)
            win.flags = (short)(flags | 8);
        win.shadowXScaled = (short)(((int)(*(float *)(aux + A_SHADOW_X)
                                           * g_uiViewportWidth_Metropolis)) << 4);
        win.lineSpacing = (short)(*(float *)(aux + A_LINE_SPACING)
                                  * g_uiViewportHeight_Metropolis);
        tex = vaGetEffectTex_Metropolis(1);
        fontPrintWindowListWrapper_Metropolis(
            &win, *(unsigned int *)(aux + A_COLOR), *(void **)(aux + A_LIST),
            *(short *)(aux + A_LIST_COUNT), tex, &g_uiTextAreaListTable_Metropolis,
            *(short *)(aux + A_LIST_COUNT2), *(unsigned int *)(w + W_STYLE),
            *(float *)(aux + A_SCALE), &outW, &outH);
        *(float *)(aux + A_OUT_X) = (float)outW / g_uiViewportWidth_Metropolis
                                    + g_uiDrawOffsetX_Metropolis;
        *(float *)(aux + A_OUT_Y) = (float)outH / g_uiViewportHeight_Metropolis
                                    + g_uiDrawOffsetY_Metropolis;
        uiEmitDefaultTex1Register_Metropolis();
        fontEnableColorEscapes_Metropolis();
    }

    /* ---- pass D: unpadded list print ------------------------------------ */
    if (*(short *)(aux + A_LIST_COUNT) != 0) {
        int outW = 0, outH = 0;
        win.left   = (short)(rect[0] * g_uiViewportWidth_Metropolis);
        win.right  = (short)(rect[2] * g_uiViewportWidth_Metropolis);
        win.top    = (short)(rect[1] * g_uiViewportHeight_Metropolis);
        win.bottom = (short)(rect[3] * g_uiViewportHeight_Metropolis);
        win.anchorX = (short)(anchorX * g_uiViewportWidth_Metropolis);
        win.anchorY = (flags & 2)
            ? (short)((rect[1] + (rect[3] - rect[1]) * 0.5f) * g_uiViewportHeight_Metropolis)
            : (short)(top * g_uiViewportHeight_Metropolis);
        win.outW = 0; win.outH = 0;
        win.flags = (short)flags;
        shadowPix = *(float *)(aux + A_SCROLL_Y) * g_uiViewportHeight_Metropolis;
        win.anchorY = (short)(win.anchorY + (int)shadowPix);
        frac = (shadowPix - (float)(int)shadowPix) * 16.0f;
        win.shadowYFrac = (short)(int)frac;
        if (*(float *)(aux + A_SHADOW_X) != 0.0f
                || *(float *)(aux + A_SCROLL_Y) != 0.0f)
            win.flags = (short)(flags | 8);
        win.shadowXScaled = (short)(((int)(*(float *)(aux + A_SHADOW_X)
                                           * g_uiViewportWidth_Metropolis)) << 4);
        win.lineSpacing = (short)(*(float *)(aux + A_LINE_SPACING)
                                  * g_uiViewportHeight_Metropolis);
        tex = vaGetEffectTex_Metropolis(1);
        fontPrintWindowListWrapper_Metropolis(
            &win, *(unsigned int *)(aux + A_COLOR), *(void **)(aux + A_LIST),
            *(short *)(aux + A_LIST_COUNT), tex, &g_uiTextAreaListTable_Metropolis,
            *(short *)(aux + A_LIST_COUNT2), *(unsigned int *)(aux + A_COLOR2),
            *(float *)(aux + A_SCALE), &outW, &outH);
        /* dead: raw pixels, not normalized, and never read again */
        measuredW = (float)win.outW;
        measuredH = (float)win.outH;
        *(float *)(aux + A_OUT_X) = (float)outW / g_uiViewportWidth_Metropolis
                                    + g_uiDrawOffsetX_Metropolis;
        *(float *)(aux + A_OUT_Y) = (float)outH / g_uiViewportHeight_Metropolis
                                    + g_uiDrawOffsetY_Metropolis;
        uiEmitDefaultTex1Register_Metropolis();
        return;
    }

    /* ---- pass B: measuring pass, then the marquee ------------------------ */
    if (*(unsigned short *)(aux + A_FLAGS) & AFLAG_MEASURE_PASS) {
        flags |= AFLAG_MEASURE_PASS;
        win.left   = (short)(rect[0] * g_uiViewportWidth_Metropolis);
        win.right  = (short)(rect[2] * g_uiViewportWidth_Metropolis);
        win.top    = (short)(rect[1] * g_uiViewportHeight_Metropolis);
        win.bottom = (short)(rect[3] * g_uiViewportHeight_Metropolis);
        win.anchorX = (short)(anchorX * g_uiViewportWidth_Metropolis);
        win.anchorY = (flags & 2)
            ? (short)((rect[1] + (rect[3] - rect[1]) * 0.5f) * g_uiViewportHeight_Metropolis)
            : (short)(top * g_uiViewportHeight_Metropolis);
        win.outW = 0; win.outH = 0;
        win.flags = (short)flags;
        shadowPix = *(float *)(aux + A_SCROLL_Y) * g_uiViewportHeight_Metropolis;
        win.anchorY = (short)(win.anchorY + (int)shadowPix);
        frac = (shadowPix - (float)(int)shadowPix) * 16.0f;
        win.shadowYFrac = (short)(int)frac;
        if (*(float *)(aux + A_SHADOW_X) != 0.0f
                || *(float *)(aux + A_SCROLL_Y) != 0.0f)
            win.flags = (short)(flags | 8);
        win.shadowXScaled = (short)(((int)(*(float *)(aux + A_SHADOW_X)
                                           * g_uiViewportWidth_Metropolis)) << 4);
        win.lineSpacing = (short)(*(float *)(aux + A_LINE_SPACING)
                                  * g_uiViewportHeight_Metropolis);
        fontPrintWindowScaled_Metropolis(&win, *(unsigned int *)(aux + A_COLOR),
                                         *(const char **)(aux + A_TEXT), -1, 0,
                                         g_uiTextAreaPrintContext_Metropolis,
                                         *(float *)(aux + A_SCALE));
        measuredW = (float)win.outW / g_uiViewportWidth_Metropolis;
        measuredH = (float)win.outH / g_uiViewportHeight_Metropolis;
        uiEmitDefaultTex1Register_Metropolis();

        /* delay-slot reading 2: this clear happens on BOTH arms */
        {
            int overflows = ((rect[3] - rect[1]) < measuredH);
            flags &= ~AFLAG_MEASURE_PASS;
            if (overflows) {
                unsigned char phase = *(unsigned char *)(aux + A_SCROLL_PHASE);
                if (phase == 0) {
                    if (*(unsigned char *)(aux + A_SCROLL_ARMED) == 0
                            && (*(unsigned short *)(aux + A_FLAGS) & AFLAG_SEED_HEIGHT))
                        *(float *)(aux + A_SCROLL_Y) = (rect[3] - rect[1]) + 0.005f;
                    *(unsigned short *)(aux + A_COUNTDOWN) =
                        (unsigned short)(*(unsigned short *)(aux + A_COUNTDOWN) - 1);
                    if ((short)*(unsigned short *)(aux + A_COUNTDOWN) <= 0) {
                        float seed;
                        *(unsigned short *)(aux + A_COUNTDOWN) = 0;
                        *(unsigned char *)(aux + A_SCROLL_PHASE) =
                            (unsigned char)(*(unsigned char *)(aux + A_SCROLL_PHASE) + 1);
                        if (*(unsigned char *)(aux + A_SCROLL_ARMED) != 0) {
                            seed = (*(unsigned short *)(aux + A_FLAGS) & AFLAG_SEED_HEIGHT)
                                 ? (rect[3] - rect[1]) + 0.005f
                                 : *(float *)(aux + A_SCROLL_Y);
                            /* delay-slot reading 3: annulled when bit 4 is set */
                            *(float *)(aux + A_SCROLL_Y) =
                                (*(unsigned short *)(aux + A_FLAGS) & AFLAG_RESET_ZERO)
                                    ? 0.0f : seed;
                        } else {
                            *(unsigned char *)(aux + A_SCROLL_ARMED) = 1;
                        }
                        phase = 1;      /* falls through into phase 1 */
                    }
                }
                if (phase == 1) {
                    float off = *(float *)(aux + A_SCROLL_Y);
                    if (measuredH + rect[1] + off < rect[1]) {
                        *(float *)(aux + A_SCROLL_Y) = off - *(float *)(aux + A_SCROLL_SPEED);
                        *(unsigned short *)(aux + A_COUNTDOWN) =
                            *(unsigned short *)(aux + A_DWELL_MID);
                        *(unsigned char *)(aux + A_SCROLL_PHASE) =
                            (unsigned char)(*(unsigned char *)(aux + A_SCROLL_PHASE) + 1);
                    } else {
                        *(float *)(aux + A_SCROLL_Y) = off - *(float *)(aux + A_SCROLL_SPEED);
                    }
                } else if (phase == 2) {
                    *(unsigned short *)(aux + A_COUNTDOWN) =
                        (unsigned short)(*(unsigned short *)(aux + A_COUNTDOWN) - 1);
                    if ((short)*(unsigned short *)(aux + A_COUNTDOWN) <= 0) {
                        *(unsigned short *)(aux + A_COUNTDOWN) =
                            *(unsigned short *)(aux + A_DWELL_POST);
                        *(unsigned char *)(aux + A_SCROLL_PHASE) = 0;
                        *(float *)(aux + A_SCROLL_Y) =
                            (*(unsigned short *)(aux + A_FLAGS) & AFLAG_RESET_ZERO)
                                ? 0.0f : (rect[3] - rect[1]) + 0.005f;
                    }
                }
            }
        }
    }

    /* ---- pass C: the drawing pass --------------------------------------- */
    win.left   = (short)(rect[0] * g_uiViewportWidth_Metropolis);
    win.right  = (short)(rect[2] * g_uiViewportWidth_Metropolis);
    win.top    = (short)(rect[1] * g_uiViewportHeight_Metropolis);
    win.bottom = (short)(rect[3] * g_uiViewportHeight_Metropolis);
    win.anchorX = (short)(anchorX * g_uiViewportWidth_Metropolis);
    win.anchorY = (flags & 2)
        ? (short)((rect[1] + (rect[3] - rect[1]) * 0.5f) * g_uiViewportHeight_Metropolis)
        : (short)(top * g_uiViewportHeight_Metropolis);
    win.outW = 0; win.outH = 0;
    win.flags = (short)flags;
    shadowPix = *(float *)(aux + A_SCROLL_Y) * g_uiViewportHeight_Metropolis;
    win.anchorY = (short)(win.anchorY + (int)shadowPix);
    frac = (shadowPix - (float)(int)shadowPix) * 16.0f;
    win.shadowYFrac = (short)(int)frac;
    if (*(float *)(aux + A_SHADOW_X) != 0.0f || *(float *)(aux + A_SCROLL_Y) != 0.0f)
        win.flags = (short)(flags | 8);
    win.shadowXScaled = (short)(((int)(*(float *)(aux + A_SHADOW_X)
                                       * g_uiViewportWidth_Metropolis)) << 4);
    win.lineSpacing = (short)(*(float *)(aux + A_LINE_SPACING)
                              * g_uiViewportHeight_Metropolis);
    fontPrintWindowScaled_Metropolis(&win, *(unsigned int *)(aux + A_COLOR),
                                     *(const char **)(aux + A_TEXT), -1, 0,
                                     g_uiTextAreaPrintContext_Metropolis,
                                     *(float *)(aux + A_SCALE));
    measuredW = (float)win.outW / g_uiViewportWidth_Metropolis;
    measuredH = (float)win.outH / g_uiViewportHeight_Metropolis;
    uiEmitDefaultTex1Register_Metropolis();

    *(unsigned char *)(w + W_CACHE_VALID)  = 1;
    *(float *)(w + W_CACHE_HEIGHT) = measuredH;
}
