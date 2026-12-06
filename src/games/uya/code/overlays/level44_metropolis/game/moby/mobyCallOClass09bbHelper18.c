/* shelf-compile-profile: opt_stack */
/* Subsystem: moby | Shelf: mobyCallOClass09bbHelper18 */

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

/* mobyCallOClass09bbHelper18  35 instructions
 * contract : (a0, a1, a2, a3, t0) -> int, 0 when the class has no helper
 * confidence: high on the dispatch; the five forwarded arguments are untyped
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the arguments are moved to saved registers and back untouched, so
 *            nothing here says what they are. Declared as ints to keep the arity
 *            honest rather than inventing types.
 * note     : looks up oClass 0x9bb's helper table, then calls through its FIRST
 *            entry. The constants 0 and 4 passed to the lookup are its selector and
 *            are reproduced bare.
 */
int mobyCallOClass09bbHelper18_Metropolis(int a0, int a1, int a2, int a3, int t0)
{
    void **helper = mobyCallOClassHelper18_Metropolis(0x9BB, 0, 4);
    int (*fn)(int, int, int, int, int);

    if (helper == 0) {
        return 0;
    }
    fn = (int (*)(int, int, int, int, int))helper[0];
    return fn(a0, a1, a2, a3, t0);
}