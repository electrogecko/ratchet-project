/* Unnamed effect-state initializer and distance-selector helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern float vecDistance_Metropolis(const Vec4 *a, const Vec4 *b);  /* 0x452068 */
extern float vecDistance3_Metropolis(const Vec4 *a, const Vec4 *b); /* 0x4520a0 */

/* func_003C5080  28 instructions
 * contract : (0x88-byte render state) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : field roles are inferred from its lava-gun render caller
 *
 * ## THE INITIALIZER'S STORE ORDER IS DELIBERATELY NONLINEAR
 *
 * Retail constructs three float rows plus packed state at +0x70/+0x80. The
 * assignments below retain instruction order, including +0x2c in the return
 * delay slot, rather than presenting a deceptively linear aggregate literal.
 */
void func_003C5080(unsigned char *state)
{
    *(float *)(state + 0x3C) = 1.0f;
    *(unsigned long long *)(state + 0x80) = 0x0000FF9000000260ull;
    *(float *)(state + 0x38) = 2.0f;
    *(float *)(state + 0x14) = -1.0f;
    *(unsigned long long *)(state + 0x70) = 0;
    *(int *)(state + 0x08) = 0;
    *(float *)(state + 0x18) = 2.0f;
    *(int *)(state + 0x28) = 0;
    *(float *)(state + 0x04) = -1.0f;
    *(float *)(state + 0x24) = 1.0f;
    *(float *)(state + 0x34) = 1.0f;
    *(int *)(state + 0x00) = 0;
    *(int *)(state + 0x10) = 0;
    *(int *)(state + 0x20) = 0;
    *(int *)(state + 0x30) = 0;
    *(float *)(state + 0x0C) = 1.0f;
    *(float *)(state + 0x1C) = 1.0f;
    *(float *)(state + 0x2C) = 1.0f;
}

/* func_0049A348  28 instructions
 * contract : (two vectors, positive z threshold) -> selected distance
 * confidence: high
 * matchable: NO -- retail uses aligned R5900 lq/sq copies for both inputs
 * risks    : input vectors must satisfy the alignment required by `lq`
 *
 * ## GHIDRA DROPPED THE RETURN VALUE ENTIRELY
 *
 * A positive threshold selects the 3D distance only when the absolute z delta
 * is strictly smaller. Zero, negative, NaN, an equal delta, or a NaN delta all
 * select the alternate distance helper. Its `f0` result is returned unchanged.
 */
float func_0049A348(const Vec4 *a, const Vec4 *b, float zThreshold)
{
    Vec4 localA = *a;
    Vec4 localB = *b;

    if (zThreshold > 0.0f) {
        float zDelta = localA.z - localB.z;
        if (zDelta < 0.0f)
            zDelta = -zDelta;
        if (zDelta < zThreshold)
            return vecDistance3_Metropolis(&localA, &localB);
    }
    return vecDistance_Metropolis(&localA, &localB);
}
