/* Compact chunk/debris update, direction, reflection, and collision-data helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int chunkUpdate_Metropolis(Moby *moby);                         /* 0x43f408 */
extern int randomIntMod_Metropolis(int modulus);                       /* 0x474710 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previous);                              /* 0x475180 */
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);                   /* 0x46a7b0 */
extern float vecLength_Metropolis(const float *vector);                /* 0x451ff0 */
extern float vaFastSinf_Metropolis(float angle);                       /* 0x4524c0 */
extern void vecNormalizeToLengthWrapper_Metropolis(
    float length, float *out, const float *in);                        /* 0x47bbf0 */
extern void quatMultiply_Metropolis(
    float *out, const float *left, const float *right);                /* 0x452ad8 */
extern void vecReflectAcrossNormalIfIncoming_Metropolis(
    float *out, const float *in, const float *normal);                 /* 0x452310 */
extern float vecDot3_Metropolis(const float *lhs, const float *rhs);   /* 0x451fb0 */
extern float dampFloatTowardTarget_Metropolis(
    float *value, float target, float maxStep);                        /* 0x477d38 */
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);                        /* 0x4521a0 */
extern void vecScale_Metropolis(
    float scale, float *out, const float *in);                         /* 0x451f48 */

extern float g_chunkMobyRandomFadeGate_Metropolis; /* 0x2481cc */

/* chunkMobyUpdate_Metropolis  52 instructions
 * contract : advance one chunk and transition an expired/randomly selected chunk
 *            into a two-opacity-units-per-tick fade before deleting it
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the global at 0x2481cc is named by behavior; its wider ownership is
 *            unknown. State is loaded unsigned by retail despite Moby.state being
 *            declared `char` in the shared Horizon-derived layout.
 *
 * ## RANDOM FADING IS GATED TWICE
 *
 * A live chunk enters state 1 immediately when chunkUpdate reports completion.
 * Otherwise the random one-in-ten test is not even called unless the global gate
 * is strictly greater than 0.95. State 1 still advances physics before fading.
 */
void chunkMobyUpdate_Metropolis(Moby *moby)
{
    unsigned int state = (unsigned char)moby->state;

    if (state == 0) {
        int finished = chunkUpdate_Metropolis(moby);

        if (finished ||
            (0.95f < g_chunkMobyRandomFadeGate_Metropolis &&
             randomIntMod_Metropolis(10) == 0)) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
            moby->modeBits |= 0x2800;
        }
    } else if (state == 1) {
        chunkUpdate_Metropolis(moby);
        if (moby->opacity < 2)
            vaMobyDeleteFunc_Metropolis(moby);
        else
            moby->opacity = (unsigned char)(moby->opacity - 2);
    }
}

/* chunkClampDirectionVariance_Metropolis  52 instructions
 * contract : compose a capped fraction of `variance` into `direction`, then cap
 *            the resulting quaternion/vector magnitude to sin(1.5 degrees)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `moby` is an ABI-preserved but unused first integer argument. The
 *            two angle constants are retail bit patterns, not rounded literals.
 *
 * ## THE INPUT CAP IS HALF MAGNITUDE OR SIN(0.75 DEGREES), WHICHEVER IS SMALLER
 */
void chunkClampDirectionVariance_Metropolis(
    Moby *moby, float *direction, const float *variance)
{
    float cappedVariance[4] = {
        variance[0], variance[1], variance[2], variance[3]
    };
    float halfMagnitude = vecLength_Metropolis(cappedVariance) * 0.5f;
    float inputCap = vaFastSinf_Metropolis(0.0130899707f); /* 0x3c567751 */
    float outputCap = vaFastSinf_Metropolis(0.0261799414f); /* 0x3cd67751 */
    float resultMagnitude;

    (void)moby;
    if (inputCap < halfMagnitude)
        halfMagnitude = inputCap;

    vecNormalizeToLengthWrapper_Metropolis(
        halfMagnitude, cappedVariance, cappedVariance);
    quatMultiply_Metropolis(direction, direction, cappedVariance);

    resultMagnitude = vecLength_Metropolis(direction);
    if (outputCap < resultMagnitude) {
        vecNormalizeToLengthWrapper_Metropolis(
            outputCap, direction, direction);
    }
}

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

/* chunkUnpackCollisionData_Metropolis  70 instructions
 * contract : unpack up to maxSamples signed xyz collision records into scaled
 *            homogeneous vectors and return the selected sample count
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : collision/class layouts remain raw offsets. Retail scales the entire
 *            output vector before overwriting w with 1.0; therefore an aliased
 *            vecScale transiently reads the caller's old w lane.
 *
 * ## THE HEADER COUNT IS DIVIDED BY EIGHT WITH SIGNED TRUNCATION TOWARD ZERO
 *
 * The record base is `collision + collision[+4] + 0x10`; each record is eight
 * bytes, containing signed short x/y/z followed by an ignored short.
 */
int chunkUnpackCollisionData_Metropolis(
    Moby *moby, float (*outSamples)[4], int maxSamples)
{
    unsigned char *mobyClass = (unsigned char *)moby->pClass;
    unsigned char *collision = *(unsigned char **)(mobyClass + 0x10);
    int sampleCount;
    const short *packed;
    float scale;
    int i;

    if (collision == 0)
        return 0;

    {
        int packedByteCount = *(int *)(collision + 0x0c);
        int rounded = packedByteCount;
        if (packedByteCount < 0)
            rounded += 7;
        sampleCount = rounded >> 3;
    }

    if (maxSamples < sampleCount)
        sampleCount = maxSamples;

    packed = (const short *)(collision + *(int *)(collision + 0x04) + 0x10);
    scale = moby->scale * 0.0009765625f;

    for (i = 0; i < sampleCount; ++i) {
        outSamples[i][0] = (float)packed[0];
        outSamples[i][1] = (float)packed[1];
        outSamples[i][2] = (float)packed[2];
        vecScale_Metropolis(scale, outSamples[i], outSamples[i]);
        outSamples[i][3] = 1.0f;
        packed += 4;
    }

    return sampleCount;
}
