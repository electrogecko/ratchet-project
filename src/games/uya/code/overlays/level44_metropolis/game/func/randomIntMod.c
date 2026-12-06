/* shelf-compile-profile: g8_opt_stack */

/* Shared random, angle, clamp, and damping helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"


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

extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern float randomAngleRadians_Metropolis(void);
extern float angleAddWrapPi_Metropolis(float lhs, float rhs);
extern float angleSubWrapPi_Metropolis(float lhs, float rhs);
extern float angleAbsDelta_Metropolis(float lhs, float rhs);
extern float angleWrapPiRange_Metropolis(float angle);
extern void clampValueFloat_Metropolis(float *value, float minimum, float maximum);
extern float dampFloatTowardTarget_Metropolis( float *value, float target, float maxStep);

int randomIntMod_Metropolis(int divisor)
{
    return func_19D650() % divisor;
}
