/* shelf-compile-profile: opt_stack */
/* Subsystem: moby | Shelf: mobyRotateStoredEulerFrame */

/* Moby manipulators, clones and euler rotation (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void matrixFromEuler4x4_Metropolis(float *out, const float *euler);
extern void matrixMultiply4x4_Metropolis(float *out, const float *a, const float *b);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *m, float *outEuler);

/* mobyRotateStoredEulerFrame  30 instructions
 * contract : (Moby *m, float x, float y, float z) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Composes a rotation onto the moby's stored euler frame: build a matrix from the
 * argument angles, build one from the moby's current rotation, multiply, and
 * extract euler angles back.
 *
 * Order matters and is preserved -- `matrixMultiply4x4(B, B, A)` puts the moby's
 * existing rotation on the LEFT and the new one on the right. Swapping the two
 * would compile and would rotate in the wrong frame.
 *
 * Corroborates `rotation` at +0xf0 for a second time, after
 * mobyAttitudeCheckAnchorObstruction passed the same offset to a transform. Here it
 * is both read and written as a three-angle euler triple.
 */

/* mobyRotateStoredEulerFrame  30 instructions
 * contract : (Moby *m, float x, float y, float z) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Composes a rotation onto the moby's stored euler frame: build a matrix from the
 * argument angles, build one from the moby's current rotation, multiply, and
 * extract euler angles back.
 *
 * Order matters and is preserved -- `matrixMultiply4x4(B, B, A)` puts the moby's
 * existing rotation on the LEFT and the new one on the right. Swapping the two
 * would compile and would rotate in the wrong frame.
 *
 * Corroborates `rotation` at +0xf0 for a second time, after
 * mobyAttitudeCheckAnchorObstruction passed the same offset to a transform. Here it
 * is both read and written as a three-angle euler triple.
 */
void mobyRotateStoredEulerFrame_Metropolis(Moby *m, float x, float y, float z)
{
    float delta[3];
    float a[16];
    float b[16];

    delta[0] = x;
    delta[1] = y;
    delta[2] = z;

    matrixFromEuler4x4_Metropolis(a, delta);
    matrixFromEuler4x4_Metropolis(b, m->rotation);
    matrixMultiply4x4_Metropolis(b, b, a);
    matrixExtractEulerLikeRotation_Metropolis(b, m->rotation);
}