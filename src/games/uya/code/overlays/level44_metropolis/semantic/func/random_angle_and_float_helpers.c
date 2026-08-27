/* Shared random, angle, clamp, and damping helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern int func_19D650(void);

#define FUNC_PI 3.14159274f
#define FUNC_TWO_PI 6.28318548f

/* randomIntMod_Metropolis  11 instructions
 * contract : return the engine RNG result modulo divisor
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero divisor traps; signed remainder is retained for negative RNG values
 *
 * ## REDUCES ONE RAW RNG WORD WITH SIGNED REMAINDER
 */
int randomIntMod_Metropolis(int divisor)
{
    return func_19D650() % divisor;
}

/* randomIntRangeInclusive_Metropolis  17 instructions
 * contract : return low + rng % (high-low+1)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : reversed/overflowing bounds can create a zero or negative divisor
 *
 * ## MAPS ONE RAW RNG WORD INTO AN INCLUSIVE INTEGER RANGE
 */
int randomIntRangeInclusive_Metropolis(int low, int high)
{
    return low + func_19D650() % (high - low + 1);
}

/* randomAngleRadians_Metropolis  18 instructions
 * contract : scale rng-0x4000 by pi/65536
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## CONVERTS THE CENTERED RAW RNG WORD TO RADIANS
 */
float randomAngleRadians_Metropolis(void)
{
    return (float)(func_19D650() - 0x4000) * FUNC_PI * (1.0f / 65536.0f);
}

static float funcWrapSingleTurn(float angle)
{
    if (!(angle < FUNC_PI))
        angle -= FUNC_TWO_PI;
    if (angle < -FUNC_PI)
        angle += FUNC_TWO_PI;
    return angle;
}

/* angleAddWrapPi_Metropolis  18 instructions
 * contract : add two angles and wrap by at most one full turn into [-pi,pi)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : inputs more than one turn out of range remain out of range
 *
 * ## ADDS THEN APPLIES ONE POSITIVE/NEGATIVE TWO-PI CORRECTION
 */
float angleAddWrapPi_Metropolis(float lhs, float rhs)
{
    return funcWrapSingleTurn(lhs + rhs);
}

/* angleSubWrapPi_Metropolis  18 instructions
 * contract : subtract two angles and wrap by at most one full turn into [-pi,pi)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : inputs more than one turn out of range remain out of range
 *
 * ## SUBTRACTS THEN APPLIES ONE POSITIVE/NEGATIVE TWO-PI CORRECTION
 */
float angleSubWrapPi_Metropolis(float lhs, float rhs)
{
    return funcWrapSingleTurn(lhs - rhs);
}

/* angleAbsDelta_Metropolis  14 instructions
 * contract : abs(lhs-rhs), reflected once across two pi when at least pi
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : differences above two pi can produce a negative result
 *
 * ## COMPUTES THE SHORTEST DELTA ONLY FOR SINGLE-TURN INPUTS
 */
float angleAbsDelta_Metropolis(float lhs, float rhs)
{
    float delta = fabsf(lhs - rhs);
    return delta < FUNC_PI ? delta : FUNC_TWO_PI - delta;
}

/* angleWrapPiRange_Metropolis  16 instructions
 * contract : wrap using the EE current-rounding conversion of (angle+pi)/two-pi
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : result depends on live FCSR rounding mode at half-turn boundaries
 *
 * ## REMOVES THE NEAREST WHOLE TURN THEN SUBTRACTS PI
 */
float angleWrapPiRange_Metropolis(float angle)
{
    float turns = (angle + FUNC_PI) / FUNC_TWO_PI;
    turns -= (float)lrintf(turns);
    return turns * FUNC_TWO_PI - FUNC_PI;
}

/* clampValueFloat_Metropolis  13 instructions
 * contract : clamp *value first upward to minimum, then downward to maximum
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : reversed bounds resolve to maximum because it is applied last
 *
 * ## CLAMPS ONE FLOAT IN PLACE WITH MAXIMUM PRECEDENCE
 */
void clampValueFloat_Metropolis(float *value, float minimum, float maximum)
{
    float result = *value;
    if (result < minimum)
        result = minimum;
    if (maximum < result)
        result = maximum;
    *value = result;
}

/* dampFloatTowardTarget_Metropolis  19 instructions
 * contract : move *value toward target by at most maxStep; return remaining distance
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative maxStep reverses the intended clamp interval
 *
 * ## CLAMPS THE SIGNED TARGET DELTA THEN REPORTS ABSOLUTE RESIDUAL
 */
float dampFloatTowardTarget_Metropolis(
    float *value, float target, float maxStep)
{
    float delta = target - *value;
    if (maxStep < delta)
        delta = maxStep;
    else if (delta < -maxStep)
        delta = -maxStep;
    *value += delta;
    return fabsf(target - *value);
}
