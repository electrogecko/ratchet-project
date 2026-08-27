/* Shared random scalar and vector helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int func_19D650(void);
extern float randomAngleRadians_Metropolis(void);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern void vecFromSphericalAngles_Metropolis(
    float radius, float angleA, float angleB, float *out);

/* randomFloatRange_Metropolis  21 instructions
 * contract : map one raw RNG word linearly from zero..32768 into [minimum,maximum]
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the RNG endpoint convention determines whether maximum is reachable
 *
 * ## SCALES ONE RAW RNG WORD BETWEEN TWO FLOAT ENDPOINTS
 */
float randomFloatRange_Metropolis(float minimum, float maximum)
{
    return minimum +
        (float)func_19D650() * (maximum - minimum) * (1.0f / 32768.0f);
}

/* randomSignedFloatRange_Metropolis  24 instructions
 * contract : sample magnitude between endpoints and negate it when rng bit zero is set
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : sign and magnitude deliberately come from the same RNG word
 *
 * ## BUILDS A SIGNED MAGNITUDE FROM ONE SHARED RANDOM SAMPLE
 */
float randomSignedFloatRange_Metropolis(
    float minimumMagnitude, float maximumMagnitude)
{
    int random = func_19D650();
    float magnitude = minimumMagnitude +
        (float)random * (maximumMagnitude - minimumMagnitude) *
        (1.0f / 32768.0f);
    return (random & 1) != 0 ? -magnitude : magnitude;
}

/* randomRadiusFalloff_Metropolis  22 instructions
 * contract : return radius times one minus the square of a 12-bit random fraction
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## BIASES ONE RANDOM RADIUS TOWARD THE OUTER EDGE
 */
float randomRadiusFalloff_Metropolis(float radius)
{
    unsigned int random = (unsigned int)func_19D650();
    float fraction = (float)((random >> 16) & 0xFFFu) * (1.0f / 4096.0f);
    return (1.0f - fraction * fraction) * radius;
}

/* randomDiscOffsetVector_Metropolis  28 instructions
 * contract : emit a zero-w xy disc offset with biased radius and random angle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail zeroes all four output lanes with one explicit EE qword store
 *
 * ## SAMPLES A RANDOM POLAR OFFSET IN THE XY PLANE
 */
void randomDiscOffsetVector_Metropolis(float radius, float *out)
{
    float angle = randomAngleRadians_Metropolis();
    float sampledRadius = randomRadiusFalloff_Metropolis(radius);

    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 0.0f;
    out[0] = vaFastCosf_Metropolis(angle) * sampledRadius;
    out[1] = vaFastSinf_Metropolis(angle) * sampledRadius;
}

/* randomScatterVectorSmall_Metropolis  42 instructions
 * contract : sample radius between endpoints and emit a vector from two random angles
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two angle calls and trig-call order are semantically observable
 *
 * ## BUILDS A THREE-COMPONENT RANDOM SCATTER VECTOR INLINE
 */
void randomScatterVectorSmall_Metropolis(
    float minimumRadius, float maximumRadius, float *out)
{
    float radius = randomFloatRange_Metropolis(minimumRadius, maximumRadius);
    float angleA = randomAngleRadians_Metropolis();
    float angleB = randomAngleRadians_Metropolis();
    float cosA = vaFastCosf_Metropolis(angleA);
    float sinB = vaFastSinf_Metropolis(angleB);
    float sinA;

    out[0] = cosA * sinB * radius;
    sinA = vaFastSinf_Metropolis(angleA);
    sinB = vaFastSinf_Metropolis(angleB);
    out[1] = sinA * sinB * radius;
    out[2] = vaFastCosf_Metropolis(angleB) * radius;
}

/* randomScatterVectorWide_Metropolis  30 instructions
 * contract : sample two angles then a bounded radius and forward spherical conversion
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : RNG call order is angles first, radius last, unlike the small variant
 *
 * ## FORWARDS A RANDOM SPHERICAL VECTOR THROUGH THE SHARED CONVERTER
 */
void randomScatterVectorWide_Metropolis(
    float minimumRadius, float maximumRadius, float *out)
{
    float angleA = randomAngleRadians_Metropolis();
    float angleB = randomAngleRadians_Metropolis();
    float radius = randomFloatRange_Metropolis(minimumRadius, maximumRadius);

    vecFromSphericalAngles_Metropolis(radius, angleA, angleB, out);
}
