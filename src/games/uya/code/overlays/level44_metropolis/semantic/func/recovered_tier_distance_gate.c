/* Recovered direct-call distance selection with a height gate (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

extern float vecDistance_Metropolis(const float *a, const float *b);   /* 0x452068, 56 bytes */
extern float vecDistance3_Metropolis(const float *a, const float *b);  /* 0x4520a0, 48 bytes */

/* metropolisRecoveredDirectCall_0049a348  112 bytes / 28 instructions
 * proposed : distanceWithHeightGate  == metropolisRecoveredDirectCall_0049a348 0x49a348
 * evidence : it chooses between the overlay's two distance routines based on whether the two
 *            points' z components are within a caller-supplied tolerance. Sole caller is
 *            `metropolisRecoveredDirectCall_0049a588`, itself a tier entry.
 * contract : (const float *a, const float *b, float heightTolerance) -> float
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the caller is unreconstructed, so what the two distances mean to it is unknown; the
 *            component at `+0x08` is called z by convention
 *
 * ## IT ANSWERS A QUESTION TASK 13 LEFT OPEN: WHEN IS `vecDistance3` USED INSTEAD OF `vecDistance`?
 *
 * Task 13 batch 113 noted that `vecDistance` (`0x452068`, 56 bytes) and `vecDistance3`
 * (`0x4520a0`, 48 bytes) are two different routines and that they are "not interchangeable", but
 * had no call site that chose between them. This function is that call site:
 *
 *     if (tolerance > 0.0f && fabsf(a.z - b.z) < tolerance)
 *         return vecDistance3(a, b);      /- the shorter routine -/
 *     return vecDistance(a, b);           /- the longer one -/
 *
 * So `vecDistance3` is selected when the two points are at **similar heights**, and `vecDistance`
 * otherwise. That is consistent with `vecDistance3` being the cheaper planar or three-component
 * form and `vecDistance` the full one -- but note this function does *not* prove which is which;
 * it proves only that the choice is height-gated. Recorded as evidence, not as a renaming.
 *
 * ## A ZERO OR NEGATIVE TOLERANCE DISABLES THE GATE ENTIRELY
 *
 *     mtc1   $0,$f0
 *     c.lt.s $f0,$f12        ; 0.0 < tolerance
 *     bc1f   <fallback>
 *
 * The first test is on the tolerance itself, before the points are even compared. Passing `0.0f`
 * therefore forces the `vecDistance` path unconditionally -- a caller can select the routine by
 * passing a zero tolerance rather than by any property of the geometry.
 *
 * ## BOTH VECTORS ARE COPIED TO THE STACK BEFORE EITHER IS USED
 *
 *     lq $2,0($4)  /  sq $2,0($29)        ; a  -> stack + 0
 *     lq $2,0($5)  /  sq $2,16($29)       ; b  -> stack + 16
 *
 * The second copy sits in the `bc1f` delay slot -- a **non-likely** branch, so it lands on both
 * paths. The callees are then handed the stack copies, never the caller's pointers. That is a
 * real 32 bytes of copying on every call, and it means the callees cannot observe any aliasing
 * between `a` and `b`.
 *
 * The comparison itself reads `+0x08` from the stack copies rather than from the originals, which
 * is why `$3` is set up as `$29 + 16` early and kept live across the whole function.
 *
 * ## The return value is the callee's, untouched
 *
 * Both arms `jal` and then return without writing `$f0`. The `ld $31` restore appears **twice** --
 * once in the `beqz $0` delay slot on the gated path and once inline on the fallback -- the same
 * two-doors epilogue as `effect109dQueueDetachChildEvent` in Task 13.
 */
float distanceWithHeightGate_Metropolis(const float *a, const float *b, float heightTolerance)
{
    Task16QuadWord pa;
    Task16QuadWord pb;

    pa = *(const Task16QuadWord *)a;
    pb = *(const Task16QuadWord *)b;

    if (0.0f < heightTolerance) {
        float dz = ((const float *)&pa)[2] - ((const float *)&pb)[2];

        if (dz < 0.0f) {
            dz = -dz;
        }
        if (dz < heightTolerance) {
            return vecDistance3_Metropolis((const float *)&pa, (const float *)&pb);
        }
    }
    return vecDistance_Metropolis((const float *)&pa, (const float *)&pb);
}
