/* shelf-compile-profile: g8_opt_stack */

/* Small shared vector, quaternion, matrix, and transform wrappers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"


extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);
void vecNormalizeToLengthWrapper_Metropolis(
    float length, float *out, const float *in);
extern float vecDot3_Metropolis(const float *lhs, const float *rhs);
extern float vecLength_Metropolis(const float *vector);
extern void matrixCopy3x3To4x4_Metropolis(float *out, const float *in);
extern void func_00479FE0(float *quaternion, float *matrix);
extern void matrixCopy3x3_Metropolis(float *out, const float *in);
extern void vecScale_Metropolis(float scale, float *out, const float *in);
extern void matrixOrientToVector_Metropolis(
    void *matrix, const float *direction, const void *reference);
extern void transformRotateAboutPivotOffset_Metropolis(
    void *transform, const float *pivotOffset, float angle);

/* chunkRemoveRotationAroundAxis_Metropolis  20 instructions
 * contract : replace rotationVelocity by its component along normalized axis
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : moby is unused; zero-axis behavior belongs to the normalize helper
 *
 * ## PROJECTS THE ROTATION VELOCITY ONTO ONE NORMALIZED AXIS
 */

extern void quatFromMatrix3x3_Metropolis(float *quaternion, float *matrix);
extern void vecClampLengthInPlace_Metropolis(float maximumLength, float *vector);
extern void vecNormalizeToLengthWrapper_Metropolis( float length, float *out, const float *in);
extern void vecPackPacketScaledVector_Metropolis( const float *vector, unsigned int *outPacked);
extern void matrixOrientToNegatedVector_Metropolis( void *matrix, const float *vector, const void *reference);
extern void transformRotateAboutDefaultVerticalPivot_Metropolis( void *transform, float angle);

void chunkRemoveRotationAroundAxis_Metropolis(
    void *moby, float *rotationVelocity, const float *axis)
{
    float normalizedAxis[4];
    float projection;

    (void)moby;
    vecNormalizeToLength_Metropolis(1.0f, normalizedAxis, axis);
    projection = vecDot3_Metropolis(normalizedAxis, rotationVelocity);
    vecNormalizeToLengthWrapper_Metropolis(
        projection, rotationVelocity, normalizedAxis);
}
