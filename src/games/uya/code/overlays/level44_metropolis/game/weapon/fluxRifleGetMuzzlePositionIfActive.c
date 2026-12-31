/* shelf-compile-profile: g8_ps2eeas */

/* Flux-rifle shot basis, proximity, trail, and draw helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int D_001D5A08;
                                      /* 0x241298 */
extern int *g_playerCount_Metropolis;
                     /* 0x2412a0 */
extern unsigned char D_389EE0[];
                          /* 0x389ee0 */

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
    if (player[0x24C9] != D_001D5A08)
        return;

    mobyGetJointWorldPosition_Metropolis(moby, 0, position);
    fluxRifleDrawSetupEffectTex_Metropolis(
        position, 0x78, 1.0f, 0.0f, 0.0f, 0.9f);
}