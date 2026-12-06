/* Player-status HUD widget layouts: base, solo meter, multi meter, expanded
 * (Task 17, semantic reconstruction -- not linked).
 *
 * Four routines that place the player-status widget set.  They differ in where
 * their numbers come from, and that difference is the whole story:
 *
 *   uiApplyPlayerStatusBaseLayout      every value an INLINE IMMEDIATE
 *   uiApplyPlayerStatusSoloMeterLayout  table rows 0..11
 *   uiApplyPlayerStatusMultiMeterLayout table rows 12..23
 *   uiApplyPlayerStatusExpandedLayout   table rows 24..61
 *
 * ---------------------------------------------------------------------------
 * THE LAYOUT TABLE AT 0x24388c IS STATIC INITIALIZED DATA WITH ZERO WRITERS.
 * 62 floats, present in the ELF image, and nothing in the overlay stores to any
 * of them ($gp-relative store sweep over the whole range: 0 hits).  So these
 * are constants that happen to live in a data section rather than in the
 * instruction stream -- the same values the base layout builds with `lui`/`ori`
 * pairs, just reached differently.  Decoded in full:
 *
 *   [ 0] 0.29     [ 1] 0.123    [ 2] 0.7      [ 3] 0.6        solo   0x2000a
 *   [ 4] 0.44     [ 5] 0.495    [ 6] 0.85     [ 7] 1.0        solo   0x20009
 *   [ 8] 0.93     [ 9] 0.57     [10] 1.0      [11] 0.55       solo   0x2000e/d
 *   [12] 0.29     [13] 0.115    [14] 0.4      [15] 0.4        multi  0x2000a
 *   [16] 0.44     [17] 0.496    [18] 0.85     [19] 1.0        multi  0x20009
 *   [20] 0.93     [21] 0.4      [22] 1.0      [23] 0.8        multi  0x2000e/d
 *   [24] 0.5      [25] 0.66     [26] 1.0      [27] 1.0        exp    0x20003/4
 *   [28] 0.081    [29] 0.11085  [30] 0.074    [31] 0.239      exp    0x20006/7
 *   [32] 0.074    [33] 0.328    [34] 0.3235   [35] 0.066      exp    0x20008/5
 *   [36] 0.05775  [37] 0.0710769 [38] 0.7     [39] 0.7        exp    scales
 *   [40] 0.295    [41] 0.145    [42] 0.6      [43] 0.5        exp    0x2000a
 *   [44] 0.475    [45] 0.745    [46] 0.95     [47] 1.2        exp    0x20009
 *   [48] 0.13     [49] 0.093    [50] 0.8      [51] 0.78       exp    0x2000b/11
 *   [52] 0.412    [53] 0.552    [54] 0.074    [55] 0.284      exp    0x20011/12
 *   [56] 0.05     [57] 0.005    [58] 0.93     [59] 0.33       exp    0x20012/e
 *   [60] 1.0      [61] 0.8                                    exp    0x2000e/d
 *
 * Rows 4..7 and 16..19 are ALMOST identical between the solo and multi meter
 * layouts -- 0.495 against 0.496 for one Y, everything else equal.  Rows 0..3
 * against 12..15 differ only in 0.123/0.115 and 0.7,0.6 against 0.4,0.4.  These
 * are the near-identical blocks the cluster brief warns about, and they are
 * genuinely different values, not a transcription slip.
 *
 * The same trap appears in the inline constants: the solo and multi layouts
 * finish by positioning 0x2000f at X = 0.9265 (0x3f6d2f1b), and the expanded
 * layout finishes by positioning it at X = 0.929 (0x3f6dd2f2).  Two constants
 * that differ in the fourth significant figure and in two hex nibbles.
 * ---------------------------------------------------------------------------
 *
 * All four sequences were extracted mechanically (tmp/17-ui/layout.py) rather
 * than transcribed, and the extractor was calibrated first against the solo and
 * base layouts read by hand -- it reproduced both exactly before the expanded
 * layout, which is too long to check by eye, was trusted to it.
 *
 * ONE EXTRACTOR ARTEFACT worth recording: vaWidgetSetFrameTextureHandle takes
 * only $f12.  The tool prints a $f13 column for it because $f13 still holds the
 * previous call's Y; that register is not an argument.  Both meter layouts call
 * it with 0.0f and nothing else.
 */
#include "uya_overlay_types.h"

extern void vaWidgetSetPosition_Metropolis(int widgetId, float x, float y);       /* 0x4d4e78 */
extern void vaWidgetSetScale_Metropolis(int widgetId, float x, float y);          /* 0x4d5d40 */
extern void vaWidgetSetFrameTextureHandle_Metropolis(int widgetId, float handle); /* 0x4d53d0 */
extern void uiApplyPlayerStatusSoloMeterLayout_Metropolis(void);                  /* 0x49fcc8 */
extern void uiApplyPlayerStatusMultiMeterLayout_Metropolis(void);                 /* 0x49fdb0 */

extern int *g_uiPlayerCountPtr_Metropolis;              /* 0x2412a0 */
extern const float g_uiPlayerStatusLayout_Metropolis[62]; /* 0x24388c, static, no writers */

#define T g_uiPlayerStatusLayout_Metropolis

/* ==========================================================================
 * uiApplyPlayerStatusBaseLayout_Metropolis  0x49fa20  676 bytes / 169 words
 * proposed: name retained == TSV_symbol 0x49fa20
 * contract: () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * The only one of the four that carries its numbers inline, and the only one
 * that branches.  It scales widget 0x20005 TWICE: once to 1.1 unconditionally,
 * then again to 0.5 only when the player count is not 1.  The second call
 * overwrites the first, so single player keeps 1.1 and every other count gets
 * 0.5 -- a write-then-overwrite that is cheaper than a branch around the first
 * call, and must be preserved because both stores are emitted.
 *
 * It then tail-selects the meter layout on the same test, with the sense
 * inverted: player count 1 takes the solo layout, anything else the multi.
 */
void uiApplyPlayerStatusBaseLayout_Metropolis(void)
{
    vaWidgetSetPosition_Metropolis(0x20006, 0.076f,  0.08885f);
    vaWidgetSetPosition_Metropolis(0x20007, 0.074f,  0.189f);
    vaWidgetSetPosition_Metropolis(0x20008, 0.074f,  0.258f);
    vaWidgetSetScale_Metropolis   (0x20006, 0.05775f, 0.0710769f);
    vaWidgetSetScale_Metropolis   (0x20007, 0.0406f, 0.0499692f);
    vaWidgetSetScale_Metropolis   (0x20008, 0.0406f, 0.0499692f);
    vaWidgetSetPosition_Metropolis(0x20005, 0.3235f, 0.058f);
    vaWidgetSetScale_Metropolis   (0x20005, 1.1f,    1.1f);
    if (*g_uiPlayerCountPtr_Metropolis != 1)
        vaWidgetSetScale_Metropolis(0x20005, 0.5f, 0.5f);   /* overwrites 1.1 */
    vaWidgetSetPosition_Metropolis(0x20011, 0.412f, 0.422f);
    vaWidgetSetPosition_Metropolis(0x20010, 0.412f, 0.422f);
    vaWidgetSetScale_Metropolis   (0x20011, 0.8f,   0.78f);
    vaWidgetSetScale_Metropolis   (0x20010, 0.8f,   0.78f);
    vaWidgetSetPosition_Metropolis(0x20012, 0.074f, 0.224f);
    vaWidgetSetScale_Metropolis   (0x20012, 0.05f,  0.005f);
    vaWidgetSetPosition_Metropolis(0x2000b, 0.124f, 0.073f);
    vaWidgetSetScale_Metropolis   (0x2000b, 0.0f,   0.0f);

    if (*g_uiPlayerCountPtr_Metropolis == 1)
        uiApplyPlayerStatusSoloMeterLayout_Metropolis();
    else
        uiApplyPlayerStatusMultiMeterLayout_Metropolis();
}

/* ==========================================================================
 * uiApplyPlayerStatusSoloMeterLayout_Metropolis  0x49fcc8  232 bytes / 58 words
 * proposed: name retained == TSV_symbol 0x49fcc8
 * contract: () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Ten calls, table rows 0..11.  Widgets 0x2000e and 0x2000d always receive the
 * SAME position and the SAME scale -- two widgets, one geometry, four calls.
 */
void uiApplyPlayerStatusSoloMeterLayout_Metropolis(void)
{
    vaWidgetSetPosition_Metropolis(0x2000a, T[0], T[1]);
    vaWidgetSetScale_Metropolis   (0x2000a, T[2], T[3]);
    vaWidgetSetPosition_Metropolis(0x20009, T[4], T[5]);
    vaWidgetSetScale_Metropolis   (0x20009, T[6], T[7]);
    vaWidgetSetFrameTextureHandle_Metropolis(0x20009, 0.0f);
    vaWidgetSetPosition_Metropolis(0x2000e, T[8],  T[9]);
    vaWidgetSetPosition_Metropolis(0x2000d, T[8],  T[9]);
    vaWidgetSetScale_Metropolis   (0x2000e, T[10], T[11]);
    vaWidgetSetScale_Metropolis   (0x2000d, T[10], T[11]);
    vaWidgetSetPosition_Metropolis(0x2000f, 0.9265f, 0.689f);
}

/* ==========================================================================
 * uiApplyPlayerStatusMultiMeterLayout_Metropolis  0x49fdb0  256 bytes / 64 words
 * proposed: name retained == TSV_symbol 0x49fdb0
 * contract: () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Eleven calls, table rows 12..23.  Structurally the solo layout plus ONE
 * extra leading call -- a 0.5/0.5 scale on widget 0x20005 that duplicates what
 * the base layout has already applied on this path.  The base layout only
 * emits that 0.5 when the count is not 1, and only reaches this function when
 * the count is not 1, so the two always agree and the second write is
 * redundant.  Both are preserved.
 */
void uiApplyPlayerStatusMultiMeterLayout_Metropolis(void)
{
    vaWidgetSetScale_Metropolis   (0x20005, 0.5f,  0.5f);   /* redundant, retail */
    vaWidgetSetPosition_Metropolis(0x2000a, T[12], T[13]);
    vaWidgetSetScale_Metropolis   (0x2000a, T[14], T[15]);
    vaWidgetSetPosition_Metropolis(0x20009, T[16], T[17]);
    vaWidgetSetScale_Metropolis   (0x20009, T[18], T[19]);
    vaWidgetSetFrameTextureHandle_Metropolis(0x20009, 0.0f);
    vaWidgetSetPosition_Metropolis(0x2000e, T[20], T[21]);
    vaWidgetSetPosition_Metropolis(0x2000d, T[20], T[21]);
    vaWidgetSetScale_Metropolis   (0x2000e, T[22], T[23]);
    vaWidgetSetScale_Metropolis   (0x2000d, T[22], T[23]);
    vaWidgetSetPosition_Metropolis(0x2000f, 0.9265f, 0.572f);
}

/* ==========================================================================
 * uiApplyPlayerStatusExpandedLayout_Metropolis  0x49feb0  616 bytes / 154 words
 * proposed: name retained == TSV_symbol 0x49feb0
 * contract: () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Twenty-nine calls, table rows 24..61, and the widest widget set -- it is the
 * only layout that touches 0x20003 and 0x20004.
 *
 * NOTE THE CROSSED PAIR at the top.  It sets the POSITION of 0x20004 and the
 * SCALE of 0x20003 from one pair of table rows, then the POSITION of 0x20003
 * and the SCALE of 0x20004 from the same two pairs.  Both widgets end up with
 * identical geometry, but the four calls are interleaved 4,3,3,4 rather than
 * grouped per widget.  Reordering them to 3,3,4,4 would produce the same
 * observable state and different code.
 *
 * Widgets 0x20006/7/8 share one scale (rows 36..37) across three calls, and
 * 0x20011/0x20010 and 0x2000e/0x2000d are the usual mirrored pairs.
 */
void uiApplyPlayerStatusExpandedLayout_Metropolis(void)
{
    vaWidgetSetPosition_Metropolis(0x20004, T[24], T[25]);
    vaWidgetSetScale_Metropolis   (0x20003, T[26], T[27]);
    vaWidgetSetPosition_Metropolis(0x20003, T[24], T[25]);
    vaWidgetSetScale_Metropolis   (0x20004, T[26], T[27]);
    vaWidgetSetPosition_Metropolis(0x20006, T[28], T[29]);
    vaWidgetSetPosition_Metropolis(0x20007, T[30], T[31]);
    vaWidgetSetPosition_Metropolis(0x20008, T[32], T[33]);
    vaWidgetSetScale_Metropolis   (0x20006, T[36], T[37]);
    vaWidgetSetScale_Metropolis   (0x20007, T[36], T[37]);
    vaWidgetSetScale_Metropolis   (0x20008, T[36], T[37]);
    vaWidgetSetPosition_Metropolis(0x20005, T[34], T[35]);
    vaWidgetSetScale_Metropolis   (0x20005, T[38], T[39]);
    vaWidgetSetPosition_Metropolis(0x2000a, T[40], T[41]);
    vaWidgetSetScale_Metropolis   (0x2000a, T[42], T[43]);
    vaWidgetSetPosition_Metropolis(0x20009, T[44], T[45]);
    vaWidgetSetScale_Metropolis   (0x20009, T[46], T[47]);
    vaWidgetSetPosition_Metropolis(0x2000b, T[48], T[49]);
    vaWidgetSetScale_Metropolis   (0x2000b, 0.0f,  0.0f);
    vaWidgetSetPosition_Metropolis(0x20011, T[52], T[53]);
    vaWidgetSetScale_Metropolis   (0x20011, T[50], T[51]);
    vaWidgetSetPosition_Metropolis(0x20010, T[52], T[53]);
    vaWidgetSetScale_Metropolis   (0x20010, T[50], T[51]);
    vaWidgetSetPosition_Metropolis(0x20012, T[54], T[55]);
    vaWidgetSetScale_Metropolis   (0x20012, T[56], T[57]);
    vaWidgetSetPosition_Metropolis(0x2000e, T[58], T[59]);
    vaWidgetSetPosition_Metropolis(0x2000d, T[58], T[59]);
    vaWidgetSetScale_Metropolis   (0x2000e, T[60], T[61]);
    vaWidgetSetScale_Metropolis   (0x2000d, T[60], T[61]);
    vaWidgetSetPosition_Metropolis(0x2000f, 0.929f, 0.56f);  /* NOT 0.9265f */
}
