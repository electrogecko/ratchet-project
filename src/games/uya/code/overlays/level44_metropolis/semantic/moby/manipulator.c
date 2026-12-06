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

extern void vaMobyDeleteFunc_Metropolis(void *moby);

/* Visual clone record: a slot array at +0x120, a live count at +0x148 and an
 * active flag at +0x14c. */
#define CLONE_SLOTS  0x120
#define CLONE_COUNT  0x148
#define CLONE_ACTIVE 0x14C

/* mobyVisualCloneDeleteSlots  27 instructions
 * contract : (void *record) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the count at +0x148 is **re-read from memory on every iteration**, on
 *            both the deleted and the already-empty path. So a delete callback that
 *            shrinks the count shortens this loop. Hoisting it into a local would
 *            be the natural tidy-up and would change behaviour.
 * note     : the active flag is cleared even when the count was zero or negative,
 *            but NOT when it was already clear on entry.
 */
void mobyVisualCloneDeleteSlots_Metropolis(void *record)
{
    unsigned char *r = (unsigned char *)record;
    void **slots = (void **)(r + CLONE_SLOTS);
    int i;

    if (*(int *)(r + CLONE_ACTIVE) == 0) {
        return;
    }

    for (i = 0; i < *(int *)(r + CLONE_COUNT); i++) {
        if (slots[i] != 0) {
            vaMobyDeleteFunc_Metropolis(slots[i]);
            slots[i] = 0;
        }
    }
    *(int *)(r + CLONE_ACTIVE) = 0;
}

extern void **mobyCallOClassHelper18_Metropolis(int oClass, int a, int b);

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

extern void mobyAnimLayerAdvanceAndBuildPose_Metropolis(void *owner, void *layer);

/* mobyAnimLayerStartDirect  33 instructions
 * contract : (void *owner, void *layer, unsigned char a, unsigned char b,
 *             int durationFrames, int buildFirst) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The sibling of mobyAnimLayerStartBlendFromCurrent, and the pair is only legible
 * side by side. Both write the same six fields; they differ in exactly two ways:
 *
 *   - Direct writes 0xFF to +0x20 and +0x22, where the blend variant copies the
 *     source's current animation from +0x41 and +0x43. So 0xFF is "no source",
 *     which is what makes this the direct form.
 *   - Direct builds the pose FIRST, before writing the layer; the blend variant
 *     builds it LAST. Same call, opposite side of the field writes.
 *
 * The reciprocal at +0x2c is unguarded against a zero duration in both, as noted
 * on the blend variant.
 */
void mobyAnimLayerStartDirect_Metropolis(void *owner, void *layer,
                                         unsigned char a, unsigned char b,
                                         int durationFrames, int buildFirst)
{
    unsigned char *l = (unsigned char *)layer;

    if (buildFirst != 0) {
        /* $a0/$a1 pass straight through; the callee reads only the layer. */
        mobyAnimLayerAdvanceAndBuildPose_Metropolis(owner, layer);
    }

    l[0x23] = a;
    l[0x21] = b;
    l[0x20] = 0xFF;
    l[0x22] = 0xFF;

    *(int *)(l + 0x24) = 0;
    *(float *)(l + 0x28) = 1.0f;
    *(float *)(l + 0x2C) = 1.0f / (float)durationFrames;
}

extern void memFill32_Metropolis(void *dst, unsigned int value, int bytes);

/* mobyDetachManipulator  35 instructions
 * contract : (void *owner, void *node) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Unlinks a node from a singly-linked list headed at owner +0x54, chained through
 * +0x08, then zeroes the node's 0x40 bytes.
 *
 * ## The node is zeroed whether or not it was found
 *
 * Every path that reaches the end -- head match, mid-list match, and the
 * not-in-list fall-through -- arrives at the same `memFill32(node, 0, 0x40)`. So
 * detaching a node that belongs to a different owner still wipes it.
 *
 * That is worth stating because it is the sort of thing a reconstruction
 * "improves" by accident: putting the wipe inside the found branch reads more
 * carefully written and is a different function.
 *
 * The traversal itself is a plain singly-linked unlink, written below in the
 * conventional form. Retail's version is unrolled across three entry points with
 * two branch-likely edges, which is scheduling rather than structure.
 */
void mobyDetachManipulator_Metropolis(void *owner, void *node)
{
    unsigned char *o = (unsigned char *)owner;
    void **head = (void **)(o + 0x54);
    void *p;

    if (node == 0) {
        return;
    }

    if (*head == node) {
        *head = *(void **)((char *)node + 0x08);
    } else {
        for (p = *head; p != 0; p = *(void **)((char *)p + 0x08)) {
            void *next = *(void **)((char *)p + 0x08);

            if (next == node) {
                *(void **)((char *)p + 0x08) = *(void **)((char *)node + 0x08);
                break;
            }
            if (next == 0) {
                break;
            }
        }
    }

    memFill32_Metropolis(node, 0, 0x40);   /* runs even when not found */
}

/* mobyAttachManipulator  30 instructions
 * contract : (Moby *owner, int index, void *node) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The counterpart to mobyDetachManipulator. Marks the node attached, seeds four
 * floats to 1.0, records the index, resolves a scratchpad address for it, and
 * pushes it onto the owner's list at +0x54.
 *
 * ## It returns early if already attached
 *
 * The very first test is `node[1] != 0`, and mobySetUniformScaleManipulator relies
 * on that: it calls attach unconditionally when the node is not marked, and never
 * checks again. So the flag at +0x01 is the attach state, and +0x00 is the index.
 *
 * ## A scratchpad address is computed, not looked up
 *
 * `node[+0x04]` receives `0x70000000 + (b << 6)`, where `b` is a byte two
 * indirections deep in the class's joint table. That is EE scratchpad again, in
 * 64-byte units -- the third distinct use of SPR in this cluster after the pose
 * buffer and the VU constant block.
 *
 * The bounds check before it compares the index against the table's own first word,
 * so an out-of-range index leaves the node attached-but-unresolved rather than
 * reading past the table. The four 1.0 floats and the flag are already written by
 * then, which is why the early return still leaves a usable node.
 */
void mobyAttachManipulator_Metropolis(Moby *owner, int index, void *node)
{
    unsigned char *n = (unsigned char *)node;
    unsigned char *o = (unsigned char *)owner;
    unsigned char **table;

    if (n[1] != 0) {
        return;
    }

    n[1] = 1;
    n[0] = (unsigned char)index;
    *(float *)(n + 0x28) = 1.0f;
    *(float *)(n + 0x1C) = 1.0f;
    *(float *)(n + 0x20) = 1.0f;
    *(float *)(n + 0x24) = 1.0f;

    table = *(unsigned char ***)((char *)owner->pClass + 0x1C);
    if (index >= *(int *)table) {
        return;
    }

    {
        unsigned char *joint = ((unsigned char **)table)[(index & 0xFF) + 1];
        unsigned char *sub = joint + joint[0];

        *(void **)(n + 0x04) = (void *)(0x70000000u + ((unsigned int)sub[4] << 6));
    }

    *(void **)(n + 0x08) = *(void **)(o + 0x54);
    *(void **)(o + 0x54) = node;
}

/* mobyDetachAndClearManipulatorSlot  33 instructions
 * contract : (Moby *owner, void **slot) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The same unlink-and-wipe as mobyDetachManipulator over a **different list**:
 * head at owner +0x50, chained through node +0x1c, where the other pair uses +0x54
 * and +0x08.
 *
 * So a moby carries two independent manipulator lists. Nothing here says how they
 * differ; what is certain is that the head and link offsets do not overlap, so they
 * are genuinely separate chains rather than two views of one.
 *
 * This variant additionally clears the caller's slot pointer after wiping the node,
 * which the +0x54 version does not -- it takes the node directly rather than a slot
 * to clear.
 */
void mobyDetachAndClearManipulatorSlot_Metropolis(Moby *owner, void **slot)
{
    unsigned char *o = (unsigned char *)owner;
    void **head = (void **)(o + 0x50);
    void *node = *slot;
    void *p;

    if (node == 0) {
        return;
    }

    if (*head == node) {
        *head = *(void **)((char *)node + 0x1C);
    } else {
        for (p = *head; p != 0; p = *(void **)((char *)p + 0x1C)) {
            void *next = *(void **)((char *)p + 0x1C);

            if (next == node) {
                *(void **)((char *)p + 0x1C) = *(void **)((char *)node + 0x1C);
                break;
            }
            if (next == 0) {
                break;
            }
        }
    }

    memFill32_Metropolis(*slot, 0, 0x40);
    *slot = 0;
}
