/* Player control-assist eligibility and local moby pose sync (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void playerUpdateSineMotionScalarForAnim7e90_Metropolis(unsigned char *p);
extern void playerUpdateSineMotionVector2ForAnim7e90_Metropolis(unsigned char *p);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);
extern void playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(
    unsigned char *p, float *dst, const float *src, float offset);
extern void metropolisRecoveredDirectCall_0046ab78(void *moby, int arg,
                                                   const float *v, float a,
                                                   float b);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern unsigned char g_netSession[];  /* 0x1a5e50 */
extern int g_matchMode;               /* 0x2412a8 */

#define SESSION_VARIANT_BASE 0x5990

#define P_MARKER_A       0x19E4
#define P_MARKER_B       0x19E6
#define P_RESPAWN_MARKER 0x0313
#define P_IS_LOCAL       0x1A14
#define P_ASSIST_BLOCK   0x035C
#define P_POSITION       0x00A0
#define P_ROTATION       0x00B0
#define P_MATRIX_A       0x0020
#define P_TUNE_LO        0x01E0
#define P_TUNE_HI        0x01E4
#define P_TUNE_STEP      0x01F4
#define P_LINK           0x2530
#define P_MOBY           0x2524
#define P_SESSION_BLOCK  0x2544

/* State ids this file adds to the enumeration. */
#define STATE_ASSIST_71 0x71
#define STATE_VEHICLE   0x31
#define STATE_ASSIST_1C 0x1C
#define STATE_ASSIST_8E 0x8E
#define STATE_SEC_4     0x04

static unsigned int decodeA5(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static unsigned int decodeA3Div(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

/* playerCanUseControlAssist  168 instructions
 * contract : (const unsigned char *p) -> int, the session variant byte or 0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Nine gates, **four of which are separate obfuscated decodes of the same field**,
 * and a return value that is not a boolean.
 *
 * ## It returns the variant byte, not 1
 *
 * Every rejecting path returns 0; the accepting path re-reads
 * `session[0x5990 + block].+0xa4` and returns **that**. Callers in this cluster test
 * it against zero and one tests it against 2 -- so the tri-state matters and a
 * boolean reconstruction would break `playerSetAttachedMobyFlagBit0`, which compares
 * the result to 2.
 *
 * ## The same variant byte gates the entry and supplies the answer
 *
 * Read at the top to reject zero, read again at the bottom to return. Two loads of
 * one byte with 160 instructions between them, and nothing in between can change it.
 *
 * ## Four state rejections, each a full decode
 *
 * 0x71, 0x31 (vehicle), 0x1c and 0x8e -- four gathers of `+0x19e4`, forty
 * instructions each, about 160 of the function's 168. The remaining eight
 * instructions are the actual logic.
 *
 * That ratio is worth recording: at this point in the cluster, "size" and "substance"
 * have almost no relationship, and a 672-byte function can be nine comparisons.
 *
 * ## Match mode 2 accepts immediately, mode 6 rejects
 *
 * Checked before any decode. Mode 2 jumps straight to the variant read at the end,
 * skipping every state gate -- so in that mode the assist is available in states that
 * otherwise forbid it.
 *
 * ## The link's `+0x86` of 5 rejects, and only for local players
 *
 * A remote player skips that test entirely. It is the same `record->+0x86` field
 * `playerUpdateTurnTowardIdealThrust` and `playerRecordPackedLookHistory` compare
 * against 33 -- a third value on a field that is clearly an enumeration.
 */
int playerCanUseControlAssist_Metropolis(const unsigned char *p)
{
    const unsigned char *variant =
        g_netSession + SESSION_VARIANT_BASE + *(const int *)(p + P_SESSION_BLOCK);

    if (variant[0xA4] == 0) {
        return 0;
    }
    if (*(const int *)(p + 0x035C) != 0) {
        return 0;
    }
    if (g_matchMode == 6) {
        return 0;
    }
    if (g_matchMode != 2) {
        if (p[P_IS_LOCAL] != 0) {
            const unsigned char *link =
                *(const unsigned char *const *)(p + P_LINK);
            const unsigned char *record =
                *(const unsigned char *const *)(link + 0x50);

            if (record != 0 && *(const short *)(record + 0x86) == 5) {
                return 0;
            }
        }
        if (decodeA5(p + P_MARKER_A) == STATE_ASSIST_71) {
            return 0;
        }
        if (decodeA5(p + P_MARKER_A) == STATE_VEHICLE) {
            return 0;
        }
        if (decodeA5(p + P_MARKER_A) == STATE_ASSIST_1C) {
            return 0;
        }
        if (decodeA5(p + P_MARKER_A) == STATE_ASSIST_8E) {
            return 0;
        }
    }

    variant = g_netSession + SESSION_VARIANT_BASE
              + *(const int *)(p + P_SESSION_BLOCK);
    return variant[0xA4];
}

/* playerSyncLocalMobyPose  165 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Pushes the player's position and rotation onto its moby, runs the two sine-motion
 * wobbles, refreshes the transform, and then -- behind an obfuscated flag -- applies
 * a two-stage vertical offset.
 *
 * ## The moby's +0xa8 is stamped 0xFF before anything is copied
 *
 * Same byte `mobyAnimTickMain` writes 0xFF into at the top of its own work. So both
 * the player and the moby tick set it, and whichever runs second wins -- which is
 * fine because they write the same value, and is the kind of duplicate that looks
 * like a bug in isolation.
 *
 * ## The two sine wobbles run between the position and rotation copies
 *
 * Position quadword, then `...ScalarForAnim7e90`, then the rotation quadword, then
 * `...Vector2ForAnim7e90`. So each wobble sees one field already updated and the
 * other not. Reordering them would change what the gates inside those functions read
 * on the frame a state changes.
 *
 * ## The class-flag fixup writes 16, not a bit
 *
 * When the moby's class exists and its `+0x06` is zero, the moby's `+0x63` is set to
 * **16**. A whole byte, not an OR -- so it clobbers whatever was there, and the
 * condition is a *zero* test on the class rather than on the moby.
 *
 * ## The vertical offset is applied twice, with the second conditional on a state
 *
 * First pass: offset `+0x1e4`, then a step of `+0x1e0 - +0x1e4` clamped **up** to
 * 0.05, handed to the moby helper. Second pass runs only when the secondary marker
 * decodes to 4, adds 0.15 to the accumulated offset, and repeats with the step
 * recomputed as `+0x1e0 - offset` and the helper's second argument **1** rather
 * than 0.
 *
 * So the two passes differ in three ways -- the offset, the step's minuend, and a
 * mode flag -- and the second is not a repeat of the first with a different number.
 *
 * ## The clamp is a floor written as a comparison against a constant
 *
 * `if (step < 0.05) step = 0.05` in both passes, through a branch-likely delay slot.
 * A negative difference therefore becomes 0.05, not zero -- the offset always moves.
 */
void playerSyncLocalMobyPose_Metropolis(unsigned char *p)
{
    unsigned char *moby;
    unsigned char *cls;
    float scratch[4];
    float offset;
    float step;

    moby = *(unsigned char **)(p + P_MOBY);
    moby[0xA8] = 0xFF;

    moby = *(unsigned char **)(p + P_MOBY);
    *(long long *)(moby + 0x10) = *(long long *)(p + P_POSITION);
    *(long long *)(moby + 0x18) = *(long long *)(p + P_POSITION + 8);
    playerUpdateSineMotionScalarForAnim7e90_Metropolis(p);

    moby = *(unsigned char **)(p + P_MOBY);
    *(long long *)(moby + 0xF0) = *(long long *)(p + P_ROTATION);
    *(long long *)(moby + 0xF8) = *(long long *)(p + P_ROTATION + 8);
    playerUpdateSineMotionVector2ForAnim7e90_Metropolis(p);

    memCopy_Metropolis(*(unsigned char **)(p + P_MOBY) + 0xC0,
                       p + P_MATRIX_A, 48);
    mobyRefreshTransformBoundsAndGrid_Metropolis(*(void **)(p + P_MOBY));

    moby = *(unsigned char **)(p + P_MOBY);
    cls = *(unsigned char **)(moby + 0x24);
    if (cls != 0 && cls[0x06] == 0) {
        (*(unsigned char **)(p + P_MOBY))[0x63] = 16;
    }

    if ((unsigned short)decodeA3Div(p + P_RESPAWN_MARKER) != 0) {
        return;
    }

    moby = *(unsigned char **)(p + P_MOBY);
    if (*(int *)(moby + 0x98) == 0) {
        return;
    }

    scratch[0] = *(float *)(p + P_POSITION);
    scratch[1] = *(float *)(p + P_POSITION + 4);
    scratch[2] = *(float *)(p + P_POSITION + 8);
    scratch[3] = *(float *)(p + P_POSITION + 12);
    playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(
        p, scratch, scratch, *(float *)(p + P_TUNE_HI));

    step = *(float *)(p + P_TUNE_LO) - *(float *)(p + P_TUNE_HI);
    if (step < 0.05f) {
        step = 0.05f;
    }
    metropolisRecoveredDirectCall_0046ab78(*(void **)(p + P_MOBY), 0, scratch,
                                           *(float *)(p + P_TUNE_STEP), step);

    offset = *(float *)(p + P_TUNE_STEP) + 0.05f;

    if (decodeA5(p + P_MARKER_B) != STATE_SEC_4) {
        return;
    }
    offset += 0.15f;

    scratch[0] = *(float *)(p + P_POSITION);
    scratch[1] = *(float *)(p + P_POSITION + 4);
    scratch[2] = *(float *)(p + P_POSITION + 8);
    scratch[3] = *(float *)(p + P_POSITION + 12);
    playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(p, scratch, scratch,
                                                           offset);

    step = *(float *)(p + P_TUNE_LO) - offset;
    if (step < 0.05f) {
        step = 0.05f;
    }
    metropolisRecoveredDirectCall_0046ab78(*(void **)(p + P_MOBY), 1, scratch,
                                           *(float *)(p + P_TUNE_STEP), step);
}
