/* shelf-compile-profile: g8_opt_stack */

/* Mine-shot turn, lookup, deferred trace, and velocity helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"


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

extern float mineShotClampTurnAngle_Metropolis( float currentAngle, float targetAngle, float maxTurn);
extern void mineShotDrawDeferredTraceEffect_Metropolis(Moby *mineMoby);
extern Moby *mineShotFindByPlayerAndShortId_Metropolis( int playerIndex, int shortId);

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
