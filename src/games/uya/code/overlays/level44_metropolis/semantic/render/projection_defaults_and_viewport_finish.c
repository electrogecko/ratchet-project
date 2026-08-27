/* Render projection defaults, viewport-source commit, and wide-layout tuning (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_renderViewportRecords_Metropolis[];               /* 0x24a040 */
extern unsigned char g_renderDefaultViewportRgb_Metropolis[3];           /* 0x2480e4 */
extern float g_renderDefaultViewportScalar0_Metropolis;                  /* 0x2480e8 */
extern float g_renderDefaultViewportScalar1_Metropolis;                  /* 0x2480ec */
extern float g_renderDefaultViewportScalar2_Metropolis;                  /* 0x2480f0 */
extern float g_renderDefaultViewportScalar3_Metropolis;                  /* 0x2480f4 */
extern unsigned char g_renderAlternateViewportRgb_Metropolis[3];         /* 0x245044 */
extern float g_renderAlternateViewportScalar0_Metropolis;                /* 0x245048 */
extern float g_renderAlternateViewportScalar1_Metropolis;                /* 0x24504c */
extern float g_renderAlternateViewportScalar2_Metropolis;                /* 0x245050 */
extern float g_renderAlternateViewportScalar3_Metropolis;                /* 0x245054 */
extern int g_renderViewportScratchBudget_Metropolis;                     /* 0x248818 */
extern int g_renderProjectionDirty_Metropolis;                           /* 0x2480f8 */
extern short g_renderConfiguredWidth_Metropolis;                         /* 0x228850 */
extern short g_renderConfiguredHeight_Metropolis;                        /* 0x228852 */
extern int g_renderScreenWidth_Metropolis;                               /* 0x240480 */
extern int g_renderScreenHeight_Metropolis;                              /* 0x240484 */
extern int g_renderHalfWidth_Metropolis;                                 /* 0x240488 */
extern int g_renderHalfHeight_Metropolis;                                /* 0x24048c */
extern int g_renderScreenXMinPacked_Metropolis;                          /* 0x240490 */
extern int g_renderScreenYMinPacked_Metropolis;                          /* 0x240494 */
extern int g_renderScreenXMaxPacked_Metropolis;                          /* 0x240498 */
extern int g_renderScreenYMaxPacked_Metropolis;                          /* 0x24049c */
extern unsigned char g_renderProjectionState_Metropolis[];               /* 0x259980 */
extern int g_renderWideLayoutEnabled_Metropolis;                         /* 0x1a5990 */
extern unsigned int g_renderWideLayoutParams_Metropolis[8];              /* 0x241300 */
extern void renderRefreshProjectionScalars_Metropolis(void);             /* 0x448e00 */

#define PROJECTION_WORD(offset) \
    (*(unsigned int *)(g_renderProjectionState_Metropolis + (offset)))
#define PROJECTION_FLOAT(offset) \
    (*(float *)(g_renderProjectionState_Metropolis + (offset)))

/* renderFinishViewportPass  224 bytes / 56 instructions
 * contract : (viewIndex) -> void; selects default/alternate viewport inputs, refreshes projection, and clears dirty state
 * confidence: high -- true 0x460 stride, 32-bit +0x450 selector, all source/destination widths, dead delay-slot load, and call order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : viewIndex is unchecked; source field roles are only partially named
 *
 * ## THE VIEW STRIDE IS 0x460 AND THE SELECTOR IS A WORD
 *
 * Ghidra rendered the selector like a byte indexed with stride 0x118 because of its inferred base
 * type. Assembly performs `viewIndex * 1120`, then `lw +0x450`. Zero selects 0x2480e4..f4 and a
 * scratch budget of 0x7d0000; nonzero selects 0x245044..54 and 0x40000. The load of alternate byte
 * 0x245044 occupies the selector branch delay slot and still occurs on the default path, where it
 * is overwritten.
 */
void renderFinishViewportPass_Metropolis(int viewIndex)
{
    int alternate = *(int *)(g_renderViewportRecords_Metropolis +
                             viewIndex * 0x460 + 0x450);

    if (alternate == 0) {
        g_renderViewportScratchBudget_Metropolis = 0x7D0000;
        PROJECTION_FLOAT(0x23C) = g_renderDefaultViewportScalar3_Metropolis;
        PROJECTION_FLOAT(0x228) = g_renderDefaultViewportScalar0_Metropolis;
        PROJECTION_FLOAT(0x22C) = g_renderDefaultViewportScalar1_Metropolis;
        PROJECTION_FLOAT(0x238) = g_renderDefaultViewportScalar2_Metropolis;
        PROJECTION_WORD(0x250) = g_renderDefaultViewportRgb_Metropolis[0];
        PROJECTION_WORD(0x254) = g_renderDefaultViewportRgb_Metropolis[1];
        PROJECTION_WORD(0x258) = g_renderDefaultViewportRgb_Metropolis[2];
    } else {
        g_renderViewportScratchBudget_Metropolis = 0x40000;
        PROJECTION_FLOAT(0x23C) = g_renderAlternateViewportScalar3_Metropolis;
        PROJECTION_FLOAT(0x228) = g_renderAlternateViewportScalar0_Metropolis;
        PROJECTION_FLOAT(0x22C) = g_renderAlternateViewportScalar1_Metropolis;
        PROJECTION_FLOAT(0x238) = g_renderAlternateViewportScalar2_Metropolis;
        PROJECTION_WORD(0x250) = g_renderAlternateViewportRgb_Metropolis[0];
        PROJECTION_WORD(0x254) = g_renderAlternateViewportRgb_Metropolis[1];
        PROJECTION_WORD(0x258) = g_renderAlternateViewportRgb_Metropolis[2];
    }
    renderRefreshProjectionScalars_Metropolis();
    g_renderProjectionDirty_Metropolis = 0;
}

/* renderInitScreenProjectionDefaults  340 bytes / 85 instructions
 * contract : () -> void; derives screen extents and seeds projection state from configured dimensions
 * confidence: high -- signed-halfword dimensions, halves, packed extents, float conversions, constants, offsets, and delay-slot clear are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : several projection-state fields remain named by offset pending the refresh-function closure
 *
 * Width and height are loaded unsigned then explicitly sign-extended from 16 bits. Half dimensions
 * use arithmetic shift. Packed min/max values are `(0x800 +/- half) << 4`. Projection width/height
 * scalars are seeded both as halves and as twice the full dimensions; width-1 and height-1 are
 * stored as integers. The final zero at state +0x248 is the return delay slot.
 */
void renderInitScreenProjectionDefaults_Metropolis(void)
{
    int width = (short)g_renderConfiguredWidth_Metropolis;
    int height = (short)g_renderConfiguredHeight_Metropolis;
    int halfWidth = width >> 1;
    int halfHeight = height >> 1;

    g_renderScreenXMinPacked_Metropolis = (0x800 - halfWidth) << 4;
    g_renderScreenYMinPacked_Metropolis = (0x800 - halfHeight) << 4;
    g_renderScreenXMaxPacked_Metropolis = (0x800 + halfWidth) << 4;
    g_renderScreenYMaxPacked_Metropolis = (0x800 + halfHeight) << 4;

    PROJECTION_WORD(0x0A0) = 0x42000000;
    PROJECTION_WORD(0x0A4) = 0x49800000;
    PROJECTION_WORD(0x0B0) = 0x3F1EB852;
    PROJECTION_WORD(0x1A0) = 0x45000000;
    PROJECTION_WORD(0x1A4) = 0x45000000;
    PROJECTION_FLOAT(0x210) = (float)width * 0.5f;
    PROJECTION_FLOAT(0x214) = (float)height * 0.5f;
    PROJECTION_FLOAT(0x218) = (float)width * 0.5f * 4.0f;
    PROJECTION_FLOAT(0x21C) = (float)height * 0.5f * 4.0f;
    PROJECTION_WORD(0x228) = 0;
    PROJECTION_WORD(0x22C) = 0x49000000;
    PROJECTION_WORD(0x238) = 0x437F0000;
    PROJECTION_WORD(0x23C) = 0;
    PROJECTION_WORD(0x240) = 0;
    PROJECTION_WORD(0x244) = width - 1;
    PROJECTION_WORD(0x248) = 0;
    PROJECTION_WORD(0x24C) = height - 1;
    PROJECTION_WORD(0x268) = 0;

    g_renderScreenWidth_Metropolis = width;
    g_renderScreenHeight_Metropolis = height;
    g_renderHalfWidth_Metropolis = halfWidth;
    g_renderHalfHeight_Metropolis = halfHeight;
}

/* renderApplyWideLayoutTuning  288 bytes / 72 instructions
 * contract : (wide) -> void; selects one of two exact eight-word layout parameter sets
 * confidence: high -- zero/nonzero split, all constants, store order, mode flag, and gp-relative delay-slot stores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : parameter roles are not resolved; values are retained as exact float bit patterns
 *
 * Argument zero writes mode zero and words `{1,1,1,0.0166667,0.0002778,0.00000463,5,0.0166667}`.
 * Any nonzero argument writes mode one and the exact wide set below. The normal branch writes
 * parameter 3, and the wide branch parameter 7, through distinct gp-relative aliases in their
 * respective return delay slots.
 */
void renderApplyWideLayoutTuning_Metropolis(int wide)
{
    if (wide == 0) {
        g_renderWideLayoutEnabled_Metropolis = 0;
        g_renderWideLayoutParams_Metropolis[2] = 0x3F800000;
        g_renderWideLayoutParams_Metropolis[4] = 0x3991A2B4;
        g_renderWideLayoutParams_Metropolis[5] = 0x369B5837;
        g_renderWideLayoutParams_Metropolis[6] = 5;
        g_renderWideLayoutParams_Metropolis[7] = 0x3C888889;
        g_renderWideLayoutParams_Metropolis[0] = 0x3F800000;
        g_renderWideLayoutParams_Metropolis[1] = 0x3F800000;
        g_renderWideLayoutParams_Metropolis[3] = 0x3C888889;
    } else {
        g_renderWideLayoutEnabled_Metropolis = 1;
        g_renderWideLayoutParams_Metropolis[0] = 0x3F99999A;
        g_renderWideLayoutParams_Metropolis[1] = 0x3FB851EC;
        g_renderWideLayoutParams_Metropolis[2] = 0x3F555555;
        g_renderWideLayoutParams_Metropolis[3] = 0x3CA3D70B;
        g_renderWideLayoutParams_Metropolis[4] = 0x39D1B718;
        g_renderWideLayoutParams_Metropolis[5] = 0x370637BD;
        g_renderWideLayoutParams_Metropolis[6] = 6;
        g_renderWideLayoutParams_Metropolis[7] = 0x3CA3D70A;
    }
}
