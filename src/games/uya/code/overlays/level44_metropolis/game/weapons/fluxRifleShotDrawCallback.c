/* shelf-compile-profile: opt_stack */
/* Subsystem: weapons | Shelf: fluxRifleShotDrawCallback */

/* Flux-rifle shot basis, proximity, trail, and draw helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int D_241298;                                      /* 0x241298 */
extern int *g_playerCount_Metropolis;                     /* 0x2412a0 */
extern unsigned char D_389EE0[];                          /* 0x389ee0 */

extern void fluxRifleShotDrawTrailSegments_Metropolis(Moby *moby);
extern void fluxRifleShotDrawCoreVisual_Metropolis(Moby *moby);
extern int fluxRifleShotUpdateImpactSlot_Metropolis(Moby *moby);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void vaRegisterDrawFunction_Metropolis(
    void (*callback)(Moby *), Moby *moby);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);
extern void vecCross_Metropolis(
    float *out, const float *a, const float *b);
extern void mobyGetJointWorldPosition_Metropolis(
    Moby *moby, int joint, float *out);
extern void fluxRifleDrawSetupEffectTex_Metropolis(
    const float *position, int textureId, float scale,
    float arg1, float arg2, float alpha);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(
    float radius, const float *position, void *result);
extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex);
extern float vecDistanceSquared_Metropolis(
    const float *a, const float *b);
extern float angleWrapPiRange_Metropolis(float angle);
extern float angleAddWrapPi_Metropolis(float angle, float add);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern float randomSignedFloatRange_Metropolis(
    float minimumMagnitude, float maximumMagnitude);
extern void fluxRifleShotUpdateTrailSegment_Metropolis(
    unsigned char *bankBase, int segmentIndex);
extern int vaFastDecTimeShort_Metropolis(short *timer);

/* fluxRifleShotDrawCallback_Metropolis  19 instructions
 * contract : draw live shot trail first, then its core visual
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : null, state 0xfe, and state 0xfd are the only suppressed cases
 *
 * ## TRAIL DRAW PRECEDES CORE DRAW FOR EVERY LIVE SHOT
 */

/* fluxRifleShotDrawCallback_Metropolis  19 instructions
 * contract : draw live shot trail first, then its core visual
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : null, state 0xfe, and state 0xfd are the only suppressed cases
 *
 * ## TRAIL DRAW PRECEDES CORE DRAW FOR EVERY LIVE SHOT
 */
void fluxRifleShotDrawCallback_Metropolis(Moby *moby)
{
    if (moby != 0 && (unsigned char)moby->state != 0xFEu &&
        (unsigned char)moby->state != 0xFDu) {
        fluxRifleShotDrawTrailSegments_Metropolis(moby);
        fluxRifleShotDrawCoreVisual_Metropolis(moby);
    }
}