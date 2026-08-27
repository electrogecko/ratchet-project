/* Raised-point collision line samplers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float D_25BA28;
extern int vaCollLineFix_Metropolis(
    const float *from, const float *to, unsigned int flags,
    const void *ignoreMoby, int mode);

/* collSampleRaisedPointLineHit_Metropolis  27 instructions
 * contract : trace from point+zRaise to a copy whose z is 0.01 and return hit scalar
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : lower endpoint z is replaced, not offset; retail uses three qword transfers
 *
 * ## SAMPLES THE GLOBAL COLLISION RESULT ALONG A RAISED VERTICAL LINE
 */
float collSampleRaisedPointLineHit_Metropolis(
    float zRaise, const float *point, unsigned int flags,
    const void *ignoreMoby)
{
    float lower[4];
    float upper[4];

    lower[0] = point[0];
    lower[1] = point[1];
    lower[2] = 0.01f;
    lower[3] = point[3];
    upper[0] = point[0];
    upper[1] = point[1];
    upper[2] = point[2] + zRaise;
    upper[3] = point[3];

    if (vaCollLineFix_Metropolis(
            upper, lower, flags | 2u, ignoreMoby, 0) == 0)
        return 0.0f;
    return D_25BA28;
}

/* collSampleRaisedPointLineHitDefault_Metropolis  10 instructions
 * contract : sample with z raise 0.5, flags 0x20, and no ignored moby
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## APPLIES THE STANDARD RAISED-POINT COLLISION PARAMETERS
 */
float collSampleRaisedPointLineHitDefault_Metropolis(const float *point)
{
    return collSampleRaisedPointLineHit_Metropolis(
        0.5f, point, 0x20u, 0);
}
