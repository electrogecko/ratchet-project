/* Byte-identical cubic vector interpolation pair
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncCubicQword {
    float value[4];
} FuncCubicQword;

static void funcCubicVectorInterpolation(
    float t, float output[4], const float start[4], const float end[4],
    const float startControl[4], const float endControl[4])
{
    int axis;

    if (t == 0.0f) {
        *(FuncCubicQword *)output = *(const FuncCubicQword *)start;
        return;
    }
    if (t == 1.0f) {
        *(FuncCubicQword *)output = *(const FuncCubicQword *)end;
        return;
    }

    for (axis = 0; axis < 3; ++axis) {
        float t2 = t * t;
        float t3 = t2 * t;
        float firstDelta = startControl[axis] - start[axis];
        float secondDelta = (endControl[axis] - end[axis]) - firstDelta;

        output[axis] = secondDelta * t3
            + (firstDelta - secondDelta) * t2
            + (end[axis] - startControl[axis]) * t
            + start[axis];
    }
    output[3] = 0.0f;
}

/* func_00451950  70 instructions
 * contract : (t, output, start, end, start control, hidden-$t0 end control) -> cubic xyz
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all six vector pointers are trusted; exact endpoint tests preserve copied w
 *
 * ## CUBICALLY INTERPOLATES XYZ WHILE SPECIAL-CASING BOTH QWORD ENDPOINTS
 */
void func_00451950(
    float t, float output[4], const float start[4], const float end[4],
    const float startControl[4], const float endControl[4])
{
    funcCubicVectorInterpolation(t, output, start, end, startControl, endControl);
}

/* func_00475240  70 instructions
 * contract : byte-identical duplicate of func_00451950
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all six vector pointers are trusted; exact endpoint tests preserve copied w
 *
 * ## DUPLICATES THE SAME CUBIC XYZ INTERPOLATION AND ENDPOINT COPIES
 */
void func_00475240(
    float t, float output[4], const float start[4], const float end[4],
    const float startControl[4], const float endControl[4])
{
    funcCubicVectorInterpolation(t, output, start, end, startControl, endControl);
}
