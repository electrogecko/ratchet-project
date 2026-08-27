/* Small shared vector, quaternion, matrix, and transform wrappers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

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

/* quatFromMatrix3x3_Metropolis  19 instructions
 * contract : expand matrix, derive its quaternion, then restore its 3x3 portion
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the quaternion conversion helper is retained under its raw label
 *
 * ## CONVERTS THROUGH A TEMPORARY 4X4 MATRIX WITHOUT LEAVING MATRIX MUTATED
 */
void quatFromMatrix3x3_Metropolis(float *quaternion, float *matrix)
{
    float expanded[16];

    matrixCopy3x3To4x4_Metropolis(expanded, matrix);
    func_00479FE0(quaternion, expanded);
    matrixCopy3x3_Metropolis(matrix, expanded);
}

/* vecClampLengthInPlace_Metropolis  19 instructions
 * contract : shorten vector to maximumLength only when its length exceeds it
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative maximum lengths are forwarded to normalization
 *
 * ## CAPS ONE VECTOR LENGTH WITHOUT CHANGING SHORTER VECTORS
 */
void vecClampLengthInPlace_Metropolis(float maximumLength, float *vector)
{
    if (maximumLength < vecLength_Metropolis(vector))
        vecNormalizeToLength_Metropolis(maximumLength, vector, vector);
}

/* vecNormalizeToLengthWrapper_Metropolis  20 instructions
 * contract : normalize xyz to length and set w to sqrt(1-length squared)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : abs(length)>1 deliberately produces a NaN w component
 *
 * ## BUILDS A FOURTH COMPONENT AFTER NORMALIZING THE THREE-VECTOR
 */
void vecNormalizeToLengthWrapper_Metropolis(
    float length, float *out, const float *in)
{
    vecNormalizeToLength_Metropolis(length, out, in);
    out[3] = sqrtf(1.0f - length * length);
}

/* vecPackPacketScaledVector_Metropolis  19 instructions
 * contract : round doubled x/y and z, then pack them as 11/11/10-bit fields
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : conversion obeys live FCSR rounding and overflow behavior
 *
 * ## PACKS ONE SCALED VECTOR WORD FOR THE NETWORK/RENDER PACKET FORMAT
 */
void vecPackPacketScaledVector_Metropolis(
    const float *vector, unsigned int *outPacked)
{
    int x = (int)lrintf(vector[0] + vector[0]);
    int y = (int)lrintf(vector[1] + vector[1]);
    int z = (int)lrintf(vector[2]);

    *outPacked = ((unsigned int)x << 21) |
                 (((unsigned int)y & 0x7FFu) << 10) |
                 ((unsigned int)z & 0x3FFu);
}

/* matrixOrientToNegatedVector_Metropolis  19 instructions
 * contract : orient matrix to the negation of vector with the supplied reference
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## NEGATES THE DIRECTION BEFORE FORWARDING TO THE ORIENTATION HELPER
 */
void matrixOrientToNegatedVector_Metropolis(
    void *matrix, const float *vector, const void *reference)
{
    float negated[4];

    vecScale_Metropolis(-1.0f, negated, vector);
    matrixOrientToVector_Metropolis(matrix, negated, reference);
}

/* transformRotateAboutDefaultVerticalPivot_Metropolis  12 instructions
 * contract : rotate transform about the fixed local pivot (0,0,0.6,0)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail clears the aligned local with one explicit EE qword store
 *
 * ## FORWARDS ROTATION THROUGH THE DEFAULT VERTICAL PIVOT OFFSET
 */
void transformRotateAboutDefaultVerticalPivot_Metropolis(
    void *transform, float angle)
{
    float pivotOffset[4] = {0.0f, 0.0f, 0.6f, 0.0f};

    transformRotateAboutPivotOffset_Metropolis(transform, pivotOffset, angle);
}
