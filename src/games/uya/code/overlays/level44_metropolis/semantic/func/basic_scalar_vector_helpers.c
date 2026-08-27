/* Small scalar/vector helpers shared across the Metropolis overlay
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

typedef struct FuncQword {
    float lane[4];
} FuncQword;

/* vecCopy4_Metropolis  3 instructions
 * contract : copy one complete four-float vector
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- retail uses one aligned R5900 lq/sq pair
 * risks    : both pointers must satisfy qword alignment in retail
 *
 * ## COPIES ALL FOUR LANES AS ONE 128-BIT VALUE
 */
void vecCopy4_Metropolis(float *dst, const float *src)
{
    *(FuncQword *)dst = *(const FuncQword *)src;
}

/* lerpFloat_Metropolis  4 instructions
 * contract : (start, end, t) -> start + (end - start) * t
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : extrapolates when t is outside [0,1]
 *
 * ## LINEARLY INTERPOLATES ONE FLOAT WITHOUT CLAMPING
 */
float lerpFloat_Metropolis(float start, float end, float t)
{
    return start + (end - start) * t;
}

/* lerpIntRound_Metropolis  9 instructions
 * contract : (t, start, end) -> start + round((end-start) * t)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : conversion follows the live EE FCSR rounding mode
 *
 * ## INTERPOLATES AN INTEGER DELTA AND ROUNDS IT WITH CVT.W.S
 */
int lerpIntRound_Metropolis(float t, int start, int end)
{
    return start + (int)lrintf((float)(end - start) * t);
}

/* vecDot3_Metropolis  10 instructions
 * contract : dot product of the xyz lanes; ignores w
 * confidence: high
 * matchable: NO -- mechanical retail classes: multiply-accumulate:madd.s; evidence: `madd` / `madd.s` / `adda.s` — NO
 * risks    : both pointers are trusted
 *
 * ## ACCUMULATES THE THREE-LANE DOT PRODUCT THROUGH THE EE MAC
 */
float vecDot3_Metropolis(const float *lhs, const float *rhs)
{
    return lhs[0] * rhs[0] + lhs[1] * rhs[1] + lhs[2] * rhs[2];
}

/* matrixCopy3x3_Metropolis  7 instructions
 * contract : copy the first three qword rows of a matrix
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- retail uses three aligned R5900 lq/sq pairs
 * risks    : both pointers must satisfy qword alignment in retail
 *
 * ## COPIES THREE COMPLETE FOUR-LANE ROWS, INCLUDING THEIR W LANES
 */
void matrixCopy3x3_Metropolis(float *dst, const float *src)
{
    FuncQword row0 = *(const FuncQword *)(src + 0);
    FuncQword row1 = *(const FuncQword *)(src + 4);
    FuncQword row2 = *(const FuncQword *)(src + 8);

    *(FuncQword *)(dst + 0) = row0;
    *(FuncQword *)(dst + 4) = row1;
    *(FuncQword *)(dst + 8) = row2;
}
