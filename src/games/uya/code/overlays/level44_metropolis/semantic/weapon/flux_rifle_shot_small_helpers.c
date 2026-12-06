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
void fluxRifleShotDrawCallback_Metropolis(Moby *moby)
{
    if (moby != 0 && (unsigned char)moby->state != 0xFEu &&
        (unsigned char)moby->state != 0xFDu) {
        fluxRifleShotDrawTrailSegments_Metropolis(moby);
        fluxRifleShotDrawCoreVisual_Metropolis(moby);
    }
}

/* fluxRifleShotUpdateDrawOrDelete_Metropolis  29 instructions
 * contract : update trail/impact, draw while either lives, delete dead state two
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : non-state-two shots with no surviving visual are left allocated
 *
 * ## DRAW REGISTRATION USES OR: EITHER VISUAL SUBSYSTEM KEEPS THE SHOT VISIBLE
 */
void fluxRifleShotUpdateDrawOrDelete_Metropolis(Moby *moby)
{
    int trailAlive = fluxRifleShotUpdateTrailSegments_Metropolis(moby);
    int impactAlive = fluxRifleShotUpdateImpactSlot_Metropolis(moby);

    if (trailAlive == 0 && impactAlive == 0) {
        if (moby->state == 2)
            vaMobyDeleteFunc_Metropolis(moby);
    } else {
        vaRegisterDrawFunction_Metropolis(
            fluxRifleShotDrawCallback_Metropolis, moby);
    }
}

/* fluxRifleShotBuildBasisVectors_Metropolis  37 instructions
 * contract : normalize pvar direction and build two cross-product basis vectors
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero/parallel inputs delegate their behavior to vector helpers
 *
 * ## PVAR DIRECTION BECOMES +0XC0; REFERENCE CROSS BECOMES +0XD0
 */
void fluxRifleShotBuildBasisVectors_Metropolis(
    Moby *moby, const float *reference)
{
    float *forward = (float *)((unsigned char *)moby + 0xC0);
    float *side = (float *)((unsigned char *)moby + 0xD0);
    float *up = (float *)((unsigned char *)moby + 0xE0);

    vecNormalizeToLength_Metropolis(
        1.0f, forward, (const float *)moby->pVar);
    vecCross_Metropolis(side, forward, reference);
    vecNormalizeToLength_Metropolis(1.0f, side, side);
    vecCross_Metropolis(up, side, forward);
}

/* fluxRifleGetMuzzlePositionIfActive_Metropolis  37 instructions
 * contract : draw the local active 0x1096 muzzle joint with texture 0x78
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar +0x3c player pointer is trusted after pvar itself is non-null
 *
 * ## EFFECT SETUP RECEIVES FOUR FLOAT LANES: 1, 0, 0, AND 0.9
 */
void fluxRifleGetMuzzlePositionIfActive_Metropolis(Moby *moby)
{
    float position[4];
    unsigned char *pvars;
    unsigned char *player;

    if (moby == 0 || moby->oClass != 0x1096 ||
        (unsigned char)moby->state == 0xFEu ||
        (unsigned char)moby->state == 0xFDu || moby->pVar == 0)
        return;
    pvars = (unsigned char *)moby->pVar;
    player = *(unsigned char **)(pvars + 0x3C);
    if (player[0x24C9] != D_241298)
        return;

    mobyGetJointWorldPosition_Metropolis(moby, 0, position);
    fluxRifleDrawSetupEffectTex_Metropolis(
        position, 0x78, 1.0f, 0.0f, 0.0f, 0.9f);
}

/* fluxRifleCandidateNearLocalPlayer_Metropolis  49 instructions
 * contract : require drawn candidate, collision probe, and player distance under 36
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail qword-copies the probe point, then mutates only the caller's
 *            candidate w lane to 0.5 before later player-distance checks
 *
 * ## THE COLLISION PROBE SEES THE ORIGINAL W; DISTANCE CHECKS SEE W EQUAL 0.5
 */
int fluxRifleCandidateNearLocalPlayer_Metropolis(
    Moby *moby, float *candidatePosition)
{
    float probePosition[4];
    int playerIndex;
    int component;

    if (moby->drawn == 0)
        return 0;
    for (component = 0; component < 4; ++component)
        probePosition[component] = candidatePosition[component];
    candidatePosition[3] = 0.5f;
    if (!playerProbeNearestActiveCollisionVolume_Metropolis(
            36.0f, probePosition, 0))
        return 0;

    for (playerIndex = 0; playerIndex < *g_playerCount_Metropolis;
         ++playerIndex) {
        unsigned char *player = vaGetMissionDef_Metropolis(playerIndex);

        if (vecDistanceSquared_Metropolis(
                (const float *)(player + 0xA0), candidatePosition) < 36.0f)
            return 1;
    }
    return 0;
}

/* fluxRifleShotAddTrailSegment_Metropolis  70 instructions
 * contract : append one banked 0x30-byte trail record and update it immediately
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : signed count has no capacity check; retail qword-copies the position;
 *            random calls retain their full two-float ABIs
 *
 * ## THE FIRST RANDOM RANGE IS DELIBERATELY [3,3], YET STILL CONSUMES RNG
 */
void fluxRifleShotAddTrailSegment_Metropolis(
    Moby *moby, const void *position)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int segmentIndex = *(short *)(pvars + 0x30);
    unsigned int bankIndex = pvars[0x3A];
    unsigned char *bankBase = D_389EE0 + bankIndex * 0x12C0;
    unsigned char *segment = bankBase + segmentIndex * 0x30;
    const unsigned int *source = (const unsigned int *)position;
    int component;

    for (component = 0; component < 4; ++component)
        *(unsigned int *)(segment + 0x10 + component * 4) = source[component];
    *(float *)(segment + 0x20) = angleWrapPiRange_Metropolis(
        (float)segmentIndex * 0.6981317f);
    *(float *)(segment + 0x24) = 0.25f;
    *(float *)(segment + 0x28) =
        randomFloatRange_Metropolis(3.0f, 3.0f) * 0.017453292f;
    *(float *)(segment + 0x2C) =
        randomSignedFloatRange_Metropolis(0.01f, 0.2f) *
        0.016666668f;
    fluxRifleShotUpdateTrailSegment_Metropolis(bankBase, segmentIndex);
    *(short *)(pvars + 0x30) =
        (short)((unsigned short)*(short *)(pvars + 0x30) + 1u);
}

/* fluxRifleShotUpdateTrailSegments_Metropolis  72 instructions
 * contract : advance all segment angles, wrap trail phase, decrement life timer
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : count is signed; phase NaN is preserved by the ordered comparisons
 *
 * ## OUT-OF-RANGE PHASE RESETS TO ZERO BEFORE THE -0.075/PLUS-FOUR WRAP
 */
int fluxRifleShotUpdateTrailSegments_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int segmentCount = *(short *)(pvars + 0x30);
    unsigned char *bankBase = D_389EE0 + pvars[0x3A] * 0x12C0;
    float phase;
    int segmentIndex;

    for (segmentIndex = 0; segmentIndex < segmentCount; ++segmentIndex) {
        unsigned char *segment = bankBase + segmentIndex * 0x30;

        *(float *)(segment + 0x20) = angleAddWrapPi_Metropolis(
            *(float *)(segment + 0x20), *(float *)(segment + 0x28));
        fluxRifleShotUpdateTrailSegment_Metropolis(bankBase, segmentIndex);
    }

    phase = *(float *)(pvars + 0x48);
    if (phase > 7.0f || phase < -7.0f) {
        *(float *)(pvars + 0x48) = 0.0f;
        phase = 0.0f;
    }
    phase -= 0.075f;
    *(float *)(pvars + 0x48) = phase;
    if (phase <= -4.0f)
        *(float *)(pvars + 0x48) = phase + 4.0f;

    return vaFastDecTimeShort_Metropolis(
        (short *)(pvars + 0x32)) == 0;
}
