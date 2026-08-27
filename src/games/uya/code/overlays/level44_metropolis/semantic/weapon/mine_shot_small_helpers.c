/* Mine-shot turn, lookup, deferred trace, and velocity helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern int D_241298;                                  /* 0x241298 */
extern void *g_vaPlayerStructArray_Metropolis[8];      /* 0x2594a0 */
extern Moby *vaBEGIN_MOBY_PTR_Metropolis;              /* 0x2485dc */
extern unsigned char g_mineShotPlayerIndexTable_Metropolis[]; /* 0x2901f8 */

extern float angleSubWrapPi_Metropolis(float lhs, float rhs);
extern float angleAddWrapPi_Metropolis(float lhs, float rhs);
extern void gfxDrawWorldSpaceLineEffect_Metropolis(
    float scale, const float *start, const float *direction,
    const unsigned int *colors, int flags);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);
extern float vecDot3_Metropolis(
    const float *first, const float *second);
extern void mineShotOffsetPointAlongVelocity_Metropolis(
    float distance, Moby *mineMoby, void *pvars);

/* mineShotClampTurnAngle_Metropolis  34 instructions
 * contract : clamp the wrapped target-current delta to a signed turn limit and
 *            add/wrap it onto the current angle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : maxTurn is not absolutized; negative/NaN limits retain the retail
 *            ordered-comparison selection rather than conventional clamp behavior
 *
 * ## GHIDRA LOST BOTH THE THIRD FLOAT LANE AND THE FLOAT RETURN
 */
float mineShotClampTurnAngle_Metropolis(
    float currentAngle, float targetAngle, float maxTurn)
{
    float delta = angleSubWrapPi_Metropolis(targetAngle, currentAngle);
    float selected = delta > 0.0f ? maxTurn : -maxTurn;
    float magnitude = fabsf(delta);

    if (magnitude < selected) {
        selected = magnitude;
    } else {
        float negativeMagnitude = -magnitude;

        if (selected < negativeMagnitude)
            selected = negativeMagnitude;
    }
    return angleAddWrapPi_Metropolis(currentAngle, selected);
}

/* mineShotDrawDeferredTraceEffect_Metropolis  39 instructions
 * contract : draw the local owner's unsuppressed live mine trace as a unit line
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : owner indices outside unsigned 0..7 simply fail lookup; valid player
 *            and pvar pointers are trusted after their explicit checks
 *
 * ## OWNER INDEX IS AN UNSIGNED HALFWORD; TRACE SUPPRESSION IS SIGNED HALFWORD +36
 */
void mineShotDrawDeferredTraceEffect_Metropolis(Moby *mineMoby)
{
    unsigned char *pvars;
    void *ownerPlayer = 0;
    unsigned int ownerIndex;

    if (mineMoby == 0 || (unsigned char)mineMoby->state == 0xFEu ||
        (unsigned char)mineMoby->state == 0xFDu || mineMoby->pVar == 0)
        return;
    pvars = (unsigned char *)mineMoby->pVar;
    ownerIndex = *(unsigned short *)(pvars + 0x7C);
    if (ownerIndex < 8u)
        ownerPlayer = g_vaPlayerStructArray_Metropolis[ownerIndex];
    if (ownerPlayer == 0 ||
        *((unsigned char *)ownerPlayer + 0x24C9) != (unsigned char)D_241298 ||
        *(short *)(pvars + 0x36) != 0)
        return;

    gfxDrawWorldSpaceLineEffect_Metropolis(
        1.0f, (const float *)(pvars + 0x10),
        (const float *)(pvars + 0x20), 0, 1);
}

/* mineShotFindByPlayerAndShortId_Metropolis  31 instructions
 * contract : scan one player's live signed slot-index list for a mine pvar id
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player index/count/slot indices have no bounds checks; the live count
 *            is reread each iteration while the moby-array base is snapshotted once
 *
 * ## TABLE STRIDE IS 0X80; COUNT IS ENTRY ZERO AND SIGNED SLOT IDS BEGIN AT +2
 */
Moby *mineShotFindByPlayerAndShortId_Metropolis(
    int playerIndex, int shortId)
{
    unsigned char *table =
        g_mineShotPlayerIndexTable_Metropolis + playerIndex * 0x80;
    Moby *mobyBase = vaBEGIN_MOBY_PTR_Metropolis;
    int listIndex;

    if (*(short *)(table + 0) <= 0)
        return 0;
    for (listIndex = 1;
         listIndex <= *(short *)(table + 0);
         ++listIndex) {
        int slotIndex = *(short *)(table + listIndex * 2);
        Moby *candidate = (Moby *)((unsigned char *)mobyBase +
            slotIndex * 0x100);

        if (candidate->pVar != 0 &&
            *(short *)((unsigned char *)candidate->pVar + 0x7E) == shortId)
            return candidate;
    }
    return 0;
}

/* mineShotCancelForwardVelocity_Metropolis  23 instructions
 * contract : project pvar velocity onto normalized +0x20 direction and apply the
 *            negated scalar through the shared mine offset helper
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero/NaN direction behavior belongs to vector normalization; pvar is
 *            trusted and vecDot3 reads it starting at offset zero
 *
 * ## DOT INPUT IS PVAR +0, NOT THE +0X20 SOURCE USED TO BUILD THE UNIT VECTOR
 */
void mineShotCancelForwardVelocity_Metropolis(Moby *mineMoby)
{
    unsigned char *pvars = (unsigned char *)mineMoby->pVar;
    float direction[4];
    float forwardVelocity;

    vecNormalizeToLength_Metropolis(
        1.0f, direction, (const float *)(pvars + 0x20));
    forwardVelocity = vecDot3_Metropolis(
        (const float *)pvars, direction);
    mineShotOffsetPointAlongVelocity_Metropolis(
        -forwardVelocity, mineMoby, pvars);
}
