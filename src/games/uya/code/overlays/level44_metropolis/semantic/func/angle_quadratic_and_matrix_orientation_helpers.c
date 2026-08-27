/* Compact angle, quadratic, and matrix-orientation helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern float vaFastCosf_Metropolis(float angle);
extern float angleSubWrapPi_Metropolis(float target, float current);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);
extern void vecCross_Metropolis(
    float *out, const float *left, const float *right);
extern void vecScale_Metropolis(
    float scale, float *out, const float *in);
extern float vecLength_Metropolis(const float *vector);
extern void matrixFromEuler4x4_Metropolis(
    float *outMatrix, const float *euler);
extern void matrixTranspose3x3To4x4_Metropolis(
    float *outMatrix, const float *matrix);
extern void matrixMultiply4x4_Metropolis(
    float *outMatrix, const float *left, const float *right);
extern void matrixExtractEulerLikeRotation_Metropolis(
    const float *matrix, float *outRotation);
extern void matrixBuildRotation3x3FromVector_Metropolis(
    const float *vector, float *outMatrix);
extern void matrixMultiply3x3_Metropolis(
    float *outMatrix, const float *left, const float *right);
extern void memCopy_Metropolis(
    void *destination, const void *source, int byteCount);

/* vecBlendAngles3_Metropolis  48 instructions
 * contract : cosine-ease blend three wrapped angles independently using
 *            weight `(1-cos(blend*pi))*0.5`
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : vectors require three readable/writable floats; alias behavior follows
 *            the retail per-component read/call/write sequence
 *
 * ## DELTA IS WRAP-SUBTRACTED RHS MINUS LHS, THEN WRAP-ADDED TO LHS
 */
void vecBlendAngles3_Metropolis(
    float blend, float *out, const float *lhs, const float *rhs)
{
    float weight =
        (1.0f - vaFastCosf_Metropolis(blend * 3.1415927f)) * 0.5f;
    int component;

    for (component = 0; component < 3; ++component) {
        float delta = angleSubWrapPi_Metropolis(
            rhs[component], lhs[component]);
        out[component] = angleAddWrapPi_Metropolis(
            lhs[component], delta * weight);
    }
}

/* solveQuadraticSortRoots_Metropolis  47 instructions
 * contract : compute discriminant b*b-4*a*c; exact zero writes one root and
 *            returns one, otherwise solve using sqrt(abs(discriminant)), sort
 *            descending into root0/root1, and return two only for positive disc
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a may be zero; NaN/unordered discriminant takes the two-root path,
 *            produces NaN roots, skips swapping, and returns zero
 *
 * ## NEGATIVE DISCRIMINANTS STILL WRITE TWO REAL MAGNITUDE-BASED VALUES
 *
 * Retail applies abs.s before sqrt.s, so return zero means “not two real roots,”
 * not “output pointers were left untouched.” Only exact discriminant zero leaves
 * root1 untouched.
 */
int solveQuadraticSortRoots_Metropolis(
    float a, float b, float c, float *root0, float *root1)
{
    float discriminant = b * b - (a * 4.0f) * c;
    float denominator = a + a;

    if (discriminant == 0.0f) {
        *root0 = -b / denominator;
        return 1;
    } else {
        float magnitude = sqrtf(fabsf(discriminant));
        float high = (-b + magnitude) / denominator;
        float low = (-b - magnitude) / denominator;

        *root0 = high;
        *root1 = low;
        if (*root0 < low) {
            *root1 = *root0;
            *root0 = low;
        }
    }
    return 0.0f < discriminant ? 2 : 0;
}

/* normalizeAngleSigned_Metropolis  44 instructions
 * contract : wrap target-current; return it for direction zero or ordered
 *            positive delta*direction, otherwise collapse <=0.1-degree magnitude
 *            to zero and force the long signed route by adding/subtracting 2*pi
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : unordered/NaN product follows the forcing path; NaN magnitude fails
 *            the epsilon gate and takes the non-positive add-2*pi arm
 *
 * ## THREE LIVE ABI INPUTS, NOT GHIDRA'S TWO
 *
 * Target/current occupy f12/f13 independently and direction occupies a0. Earlier
 * two-argument prototypes lose the current-angle lane.
 */
float normalizeAngleSigned_Metropolis(
    float target, float current, int direction)
{
    float delta = angleSubWrapPi_Metropolis(target, current);

    if (direction == 0)
        return delta;
    if (0.0f < delta * (float)direction)
        return delta;
    if (fabsf(delta) <= 0.0017453292f)
        return 0.0f;
    if (0.0f < delta)
        return delta - 6.2831855f;
    return delta + 6.2831855f;
}

/* matrixNormalizeColumns3x3_Metropolis  44 instructions
 * contract : gather each of the first three 4x4 columns' XYZ lanes, set local W
 *            zero, normalize to length one, and scatter XYZ back to that column
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero/non-finite column behavior belongs to vecNormalizeToLength;
 *            matrix is trusted writable 4x4 storage
 *
 * ## COLUMN STRIDE IS 16 BYTES; THE FOURTH ROW/COLUMN LANES ARE UNTOUCHED
 */
void matrixNormalizeColumns3x3_Metropolis(float *matrix)
{
    int column;

    for (column = 0; column < 3; ++column) {
        float vector[4];
        int row;

        for (row = 0; row < 3; ++row)
            vector[row] = matrix[column + row * 4];
        vector[3] = 0.0f;
        vecNormalizeToLength_Metropolis(1.0f, vector, vector);
        for (row = 0; row < 3; ++row)
            matrix[column + row * 4] = vector[row];
    }
}

/* rotationDeltaFromEulerFrames_Metropolis  48 instructions
 * contract : build transpose(from)*to, extract rotation into out, copy fallback
 *            vector to out +0x10, and when extracted word +0x3c bit one is set,
 *            also copy fromEuler to out +0x20
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail qword-copies both conditional and unconditional vectors;
 *            out is a 64-byte matrix-like record whose +0x3c word carries flags
 *
 * ## THE SECOND INPUT IS NOT UNUSED
 *
 * Ghidra calls it unused but retail always writes its full qword to out +0x10.
 */
void rotationDeltaFromEulerFrames_Metropolis(
    void *outPointer, const float *fallbackVector,
    const float *fromEuler, const float *toEuler)
{
    unsigned char *out = (unsigned char *)outPointer;
    float fromMatrix[16];
    float inverseFrom[16];
    float toMatrix[16];
    float deltaMatrix[16];

    matrixFromEuler4x4_Metropolis(fromMatrix, fromEuler);
    matrixTranspose3x3To4x4_Metropolis(inverseFrom, fromMatrix);
    matrixFromEuler4x4_Metropolis(toMatrix, toEuler);
    matrixMultiply4x4_Metropolis(deltaMatrix, inverseFrom, toMatrix);
    matrixExtractEulerLikeRotation_Metropolis(deltaMatrix, (float *)out);
    if ((*(unsigned int *)(out + 0x3C) & 2u) != 0) {
        *(unsigned long long *)(out + 0x20) =
            *(const unsigned long long *)(fromEuler + 0);
        *(unsigned long long *)(out + 0x28) =
            *(const unsigned long long *)(fromEuler + 2);
    }
    *(unsigned long long *)(out + 0x10) =
        *(const unsigned long long *)(fallbackVector + 0);
    *(unsigned long long *)(out + 0x18) =
        *(const unsigned long long *)(fallbackVector + 2);
}

/* matrixOrientToVector_Metropolis  54 instructions
 * contract : normalize direction, cross it with matrix +0x20, halve the cross,
 *            set W to `-sqrt(1-length*length)`, build a 3x3 rotation, left-multiply
 *            matrix in place, and optionally copy the 48-byte rotation out
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : matrix aliasing is intentional; length >1 yields NaN through sqrt;
 *            optional copy inherits hand-written memCopy preconditions
 */
void matrixOrientToVector_Metropolis(
    float *matrix, const float *direction, float *outRotation)
{
    float normalized[4];
    float rotationVector[4];
    float rotationMatrix[12];
    float length;

    vecNormalizeToLength_Metropolis(1.0f, normalized, direction);
    vecCross_Metropolis(rotationVector, normalized, matrix + 8);
    vecScale_Metropolis(0.5f, rotationVector, rotationVector);
    length = vecLength_Metropolis(rotationVector);
    rotationVector[3] = -sqrtf(1.0f - length * length);
    matrixBuildRotation3x3FromVector_Metropolis(
        rotationVector, rotationMatrix);
    matrixMultiply3x3_Metropolis(matrix, rotationMatrix, matrix);
    if (outRotation != 0)
        memCopy_Metropolis(outRotation, rotationMatrix, 0x30);
}
