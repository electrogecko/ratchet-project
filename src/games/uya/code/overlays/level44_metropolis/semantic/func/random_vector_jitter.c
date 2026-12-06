/* Unnamed symmetric random vector-jitter helper
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float randomFloatRange_Metropolis(float minimum, float maximum); /* 0x474788 */

/* func_0047B998  32 instructions
 * contract : (vector, amplitude) -> void; independently jitter x/y/z
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative or NaN amplitude is passed through as reversed/NaN bounds
 *
 * ## GHIDRA INVENTED A SECOND FLOAT PARAMETER
 *
 * Only f12 enters. Retail negates it once, then makes three sequential random
 * calls with [-amplitude,+amplitude], storing each component before the next
 * call. The vector's w component is untouched.
 */
void func_0047B998(float *vector, float amplitude)
{
    float minimum = -amplitude;
    float maximum = amplitude;

    vector[0] += randomFloatRange_Metropolis(minimum, maximum);
    vector[1] += randomFloatRange_Metropolis(minimum, maximum);
    vector[2] += randomFloatRange_Metropolis(minimum, maximum);
}
