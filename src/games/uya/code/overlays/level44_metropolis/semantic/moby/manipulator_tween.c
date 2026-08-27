/* Moby manipulator tweening (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobyDetachManipulator_Metropolis(Moby *m, void *node);
extern void mobyAttachManipulator_Metropolis(Moby *m, int index, void *node);
extern void springAngleToTarget_Metropolis(float *value, float *velocity, int mode,
                                           float target, float gain, float damping,
                                           float limit);
extern void quatFromEulerXYZ_Metropolis(float *outQuat, const float *euler);

/* Manipulator node layout used here:
 *   +0x01        attached flag        +0x10  quaternion output
 *   +0x20..+0x28 scale triple         +0x40..+0x48 current euler angles
 *   +0x50..+0x58 angular velocities   +0x60..+0x68 target euler angles
 *   +0x70        scale target         +0x78  owning moby
 */
#define NODE_ATTACHED  0x01
#define NODE_QUAT      0x10
#define NODE_SCALE     0x20
#define NODE_ANGLE     0x40
#define NODE_VELOCITY  0x50
#define NODE_TARGET    0x60
#define NODE_SCALE_TGT 0x70
#define NODE_OWNER     0x78

/* 0x3BA3D70A is 0.005 -- the angular rest threshold. */
#define TWEEN_EPSILON 0.005f

/* mobyUpdateManipulatorTween  137 instructions
 * contract : (Moby *m, void *node, int index, float gain, float damping) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Springs a manipulator's three euler angles toward their targets, attaches it once
 * it is doing something, and detaches it once everything has settled.
 *
 * ## Ownership transfer detaches from the previous owner first
 *
 * If the node's owner is a *different* moby, it is detached from that one before
 * being re-owned -- but only when the old owner's state byte is below 0x7f. A dead
 * or terminator-valued owner is skipped, because detaching from it would touch a
 * moby that no longer has a valid list. The attached flag is cleared on every path
 * through that branch, including the ones that skip the detach.
 *
 * ## The rest test is six conditions, and all must hold
 *
 * Three targets exactly zero, the scale target exactly 1.0, and all three current
 * angles within 0.005 of zero. Only then does it detach.
 *
 * The first four are **exact float comparisons**, the last three are epsilon
 * comparisons. That asymmetry is deliberate: targets are values the caller writes,
 * so they land exactly, while current angles are spring output and only ever
 * approach zero. Using an epsilon for the targets would let a nearly-zero target
 * count as rest and stop the tween early.
 *
 * ## Attach happens after the springs, not before
 *
 * The three springs run first, then the node is attached if it was not already. So
 * a node attaches on the frame its angles first move, not the frame its targets are
 * set -- and the attach passes the caller's index, which is what
 * mobySetUniformScaleManipulator's forwarded argument turned out to be.
 *
 * ## Targets are consumed
 *
 * After attaching, all four targets are cleared -- the angle triple with one
 * quadword store and the scale back to 1.0 -- and the scale target is copied into
 * the three scale components. So a target is a one-shot request: set it, and the
 * tween drains it toward rest without further input.
 */
void mobyUpdateManipulatorTween_Metropolis(Moby *m, void *node, int index,
                                           float gain, float damping)
{
    unsigned char *n = (unsigned char *)node;
    Moby *owner = *(Moby **)(n + NODE_OWNER);
    int i;

    if (owner != 0 && owner != m) {
        if (n[NODE_ATTACHED] != 0
            && *((unsigned char *)owner + 0x20) < 0x7F) {
            mobyDetachManipulator_Metropolis(owner, node);
        }
        n[NODE_ATTACHED] = 0;
    }
    *(Moby **)(n + NODE_OWNER) = m;

    if (*(float *)(n + NODE_TARGET + 0) == 0.0f
        && *(float *)(n + NODE_TARGET + 4) == 0.0f
        && *(float *)(n + NODE_TARGET + 8) == 0.0f
        && *(float *)(n + NODE_SCALE_TGT) == 1.0f
        && __builtin_fabsf(*(float *)(n + NODE_ANGLE + 0)) < TWEEN_EPSILON
        && __builtin_fabsf(*(float *)(n + NODE_ANGLE + 4)) < TWEEN_EPSILON
        && __builtin_fabsf(*(float *)(n + NODE_ANGLE + 8)) < TWEEN_EPSILON) {
        if (n[NODE_ATTACHED] != 0) {
            mobyDetachManipulator_Metropolis(m, node);
        }
        return;
    }

    for (i = 0; i < 3; i++) {
        springAngleToTarget_Metropolis((float *)(n + NODE_ANGLE + i * 4),
                                       (float *)(n + NODE_VELOCITY + i * 4),
                                       0,
                                       *(float *)(n + NODE_TARGET + i * 4),
                                       gain, damping, 0.0f);
    }

    if (n[NODE_ATTACHED] == 0) {
        mobyAttachManipulator_Metropolis(m, index, node);
    }

    quatFromEulerXYZ_Metropolis((float *)(n + NODE_QUAT),
                                (float *)(n + NODE_ANGLE));

    {
        float scale = *(float *)(n + NODE_SCALE_TGT);

        for (i = 0; i < 4; i++) {
            *(int *)(n + NODE_TARGET + i * 4) = 0;
        }
        *(float *)(n + NODE_SCALE + 8) = scale;
        *(float *)(n + NODE_SCALE_TGT) = 1.0f;
        *(float *)(n + NODE_SCALE + 0) = scale;
        *(float *)(n + NODE_SCALE + 4) = scale;
    }
}
