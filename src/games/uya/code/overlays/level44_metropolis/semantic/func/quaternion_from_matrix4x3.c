/* Matrix-to-quaternion conversion core
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern int g_funcQuaternionNextAxis_Metropolis[3]; /* 0x2433a8: 1,2,0 */

/* func_00479FE0  145 instructions
 * contract : (quaternion output, 4x3 matrix) -> quaternion
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pointers are unchecked; malformed matrices can produce NaN or a zero-scale fallback
 *
 * ## USES TRACE WHEN POSITIVE, OTHERWISE THE LARGEST DIAGONAL COMPONENT
 *
 * The matrix is sampled at 0,1,2 / 4,5,6 / 8,9,10. Positive trace uses the
 * standard scalar-first square-root construction. Nonpositive trace chooses the
 * largest diagonal (ties favor the lower axis), follows the fixed 1,2,0 axis
 * cycle, and avoids division only when its square root is exactly zero.
 */
void func_00479FE0(void *outputPtr, const void *matrixPtr)
{
    float *output = (float *)outputPtr;
    const float *matrix = (const float *)matrixPtr;
    float m[3][3] = {
        {matrix[0], matrix[1], matrix[2]},
        {matrix[4], matrix[5], matrix[6]},
        {matrix[8], matrix[9], matrix[10]}
    };
    float trace = m[0][0] + m[1][1] + m[2][2];

    if (trace > 0.0f) {
        float root = sqrtf(trace + 1.0f);
        float scale = 0.5f / root;

        output[3] = root * 0.5f;
        output[0] = (m[2][1] - m[1][2]) * scale;
        output[1] = (m[0][2] - m[2][0]) * scale;
        output[2] = (m[1][0] - m[0][1]) * scale;
    } else {
        int i = m[0][0] < m[1][1] ? 1 : 0;
        int j;
        int k;
        float root;
        float scale;

        if (m[i][i] < m[2][2])
            i = 2;
        j = g_funcQuaternionNextAxis_Metropolis[i];
        k = g_funcQuaternionNextAxis_Metropolis[j];

        root = sqrtf((m[i][i] - (m[j][j] + m[k][k])) + 1.0f);
        output[i] = root * 0.5f;
        scale = root;
        if (root != 0.0f)
            scale = 0.5f / root;

        output[3] = (m[k][j] - m[j][k]) * scale;
        output[j] = (m[j][i] + m[i][j]) * scale;
        output[k] = (m[k][i] + m[i][k]) * scale;
    }
}
