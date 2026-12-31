/* shelf-compile-profile: g8_opt_stack_ps2eeas */

/* Compact chunk/debris update, direction, reflection, and collision-data helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int chunkUpdate_Metropolis(Moby *moby);
                         /* 0x43f408 */
extern int randomIntMod_Metropolis(int modulus);
                       /* 0x474710 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previous);
                              /* 0x475180 */
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);
                   /* 0x46a7b0 */
extern float vecLength_Metropolis(const float *vector);
                /* 0x451ff0 */
extern float vaFastSinf_Metropolis(float angle);
                       /* 0x4524c0 */
extern void vecNormalizeToLengthWrapper_Metropolis(
    float length, float *out, const float *in);
                        /* 0x47bbf0 */
extern void quatMultiply_Metropolis(
    float *out, const float *left, const float *right);
                /* 0x452ad8 */
extern void vecReflectAcrossNormalIfIncoming_Metropolis(
    float *out, const float *in, const float *normal);
                 /* 0x452310 */
extern float vecDot3_Metropolis(const float *lhs, const float *rhs);
   /* 0x451fb0 */
extern float dampFloatTowardTarget_Metropolis(
    float *value, float target, float maxStep);
                        /* 0x477d38 */
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);
                        /* 0x4521a0 */
extern void vecScale_Metropolis(
    float scale, float *out, const float *in);
                         /* 0x451f48 */

extern float g_chunkMobyRandomFadeGate_Metropolis;


/* chunkReflectVector_Metropolis  57 instructions
 * contract : reflect velocity across a surface normal, optionally damp its speed
 *            when a comparison axis aligns with that normal, and report nonzero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra omitted the two leading scalar ABI lanes. Retail passes the
 *            scale/minimum in f12/f13 while velocity/normal/axis occupy a0-a2;
 *            expressing that mixed-lane signature in ordinary C is toolchain ABI
 *            dependent. A NaN speed compares unequal to zero and returns true.
 *
 * ## ALIGNMENT ABOVE 0.7 DRAINS BY MAX(SPEED*SCALE, MINIMUM STEP)
 */
int chunkReflectVector_Metropolis(
    float speedScale, float minimumStep,
    float *velocity, const float *normal, const float *comparisonAxis)
{
    float speed;

    vecReflectAcrossNormalIfIncoming_Metropolis(
        velocity, velocity, normal);
    speed = vecLength_Metropolis(velocity);

    if (0.7f < vecDot3_Metropolis(comparisonAxis, normal)) {
        float maxStep = speed * speedScale;
        if (maxStep < minimumStep)
            maxStep = minimumStep;

        dampFloatTowardTarget_Metropolis(&speed, 0.0f, maxStep);
        vecNormalizeToLength_Metropolis(speed, velocity, velocity);
    }

    return speed != 0.0f;
}