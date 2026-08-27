/* Moby slot tracking, manipulators and range drawing (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern Moby *g_mobyPoolBoundary;   /* 0x2485e0 */
extern Moby *g_mobyPoolEnd;        /* 0x2485e4 */
extern Moby *g_mobyTrackedSlots[256];   /* 0x261028 */

/* mobyRegisterTrackedMoby  30 instructions
 * contract : (Moby *m, int slot) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The counterpart to mobyUnregisterTrackedSlotMoby, and the two scan in **opposite
 * directions**: register searches downward from index 255, unregister upward from
 * 0. Deliberate or not, it means a freed low slot is not immediately reused, which
 * spreads reuse across the table.
 *
 * An explicit slot is written directly. Slot -1 means "find one", and the search
 * takes the first entry that is empty **or already holds this moby** -- idempotent,
 * the same property mobyAnimBlendRegistryAcquireSlot has.
 *
 * The early-out is easy to misread: a moby ABOVE the pool boundary with slot -1
 * returns immediately without registering. Mobies below the boundary always
 * register. So the boundary that guberMobyEnsureStatic uses to partition static
 * from dynamic also decides who is allowed an automatic tracking slot.
 *
 * If the table is full the function silently does nothing -- the downward scan
 * runs off index 0 and returns.
 */
void mobyRegisterTrackedMoby_Metropolis(Moby *m, int slot)
{
    int i;

    if (m > g_mobyPoolBoundary && slot == -1) {
        return;
    }
    if (slot != -1) {
        g_mobyTrackedSlots[slot] = m;
        return;
    }
    for (i = 255; i >= 0; i--) {
        if (g_mobyTrackedSlots[i] == 0 || g_mobyTrackedSlots[i] == m) {
            g_mobyTrackedSlots[i] = m;
            return;
        }
    }
}

extern float vaFastArcTan_Metropolis(float dx, float dy);
extern float angleSubWrapPi_Metropolis(float a, float b);

/* mobyTestHeadingSideOfTarget  33 instructions
 * contract : (void *record, float sign) -> int, 1 when the signed heading error is
 *            positive
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : **the first argument is not a Moby**, despite the name. It reads
 *            floats at +0x30, +0x34 and +0x40, which on a Moby are `updateDist`,
 *            `drawn`, `drawDist` and `modeBits` -- byte and halfword fields.
 *            Reading them as floats would be nonsense, so this is a different
 *            record type, most likely an attitude controller. Typed as void* here
 *            rather than guessing.
 *
 * Computes the heading to a target held at +0x8c, subtracts the record's own
 * heading at +0x40 with wrapping, multiplies by the caller's sign, and reports
 * whether the result is positive. "Which side am I turning toward" with the
 * caller choosing the sense.
 *
 * A useful reminder that the `moby` prefix is a naming-pass artifact, not a type
 * signature -- the same lesson the VuScratch functions taught about names, in a
 * different register.
 */
int mobyTestHeadingSideOfTarget_Metropolis(void *record, float sign)
{
    unsigned char *r = (unsigned char *)record;
    float *target = *(float **)(r + 0x8C);
    float angle, delta;

    if (target == 0) {
        return 0;
    }
    angle = vaFastArcTan_Metropolis(target[4] - *(float *)(r + 0x30),
                                    target[5] - *(float *)(r + 0x34));
    delta = angleSubWrapPi_Metropolis(angle, *(float *)(r + 0x40));

    return 0.0f < sign * delta;
}

extern void vaVU0_addGSRegister_Metropolis(int reg, int value);
extern void func_1264E0(int arg);
extern void mobyRenderRestoreVuScratchPoseBuffer_Metropolis(void);
extern void mobyRenderSaveVuScratchPoseBuffer_Metropolis(void);
extern int mobyRenderDrawRangeCore_Metropolis(void *start, int carry, int limit, int mode);
extern int g_mobyRenderDrawCarry;    /* %gp_rel 0x1dcd48 */
extern int g_mobyRenderPassDepth;    /* 0x2485d8 */

/* mobyRenderDrawRange  32 instructions
 * contract : (void *start, int limit) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : brackets the draw with restore-then-save of the scratchpad pose
 *            buffer, which is the inverse order of mobyRenderDrawAll -- that one
 *            CLEARS the buffer before drawing. So this is the nested case: a range
 *            draw preserves whatever the outer pass had staged.
 * note     : decrements 0x2485d8 by 0x10 afterwards without a matching increment
 *            here. mobyRenderBeginPass adds 0x10 to the same global, so the pair
 *            balances across the two functions rather than within either.
 */
void mobyRenderDrawRange_Metropolis(void *start, int limit)
{
    vaVU0_addGSRegister_Metropolis(0x47, 0x5360B);
    func_1264E0(0);
    mobyRenderRestoreVuScratchPoseBuffer_Metropolis();

    g_mobyRenderDrawCarry = mobyRenderDrawRangeCore_Metropolis(
        start, g_mobyRenderPassDepth, limit, 0);

    mobyRenderSaveVuScratchPoseBuffer_Metropolis();
    g_mobyRenderPassDepth -= 0x10;
}

extern void mobyAttachManipulator_Metropolis(Moby *owner, int index, void *node);
extern void mobyDetachManipulator_Metropolis(void *owner, void *record);
extern unsigned char g_mobyManipulatorsEnabled;   /* 0x241473 */

/* mobySetUniformScaleManipulator  28 instructions
 * contract : (Moby *owner, int index, void *record, float scale) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the attach call sets up NO arguments -- it jumps with $a0..$a2 still
 *            holding this function's own first three. So argument two is not
 *            unused, as an earlier draft of this file had it: it is the manipulator
 *            index, forwarded. Reading a bare `jal` as a zero-argument call is the
 *            mistake; on MIPS an unchanged register file IS the argument list.
 * note     : "uniform" is literal -- the same scalar is written to +0x20, +0x24 and
 *            +0x28, the three components. +0x28 is written on both branches of the
 *            attach test, once in a delay slot, which is why it appears twice in
 *            the disassembly.
 * note     : when the global at 0x241473 is clear the function DETACHES instead,
 *            so it is a combined set-or-teardown rather than a setter with a guard.
 *            A reconstruction that treated the flag as an early-out would leave
 *            manipulators attached after they were disabled.
 */
void mobySetUniformScaleManipulator_Metropolis(Moby *owner, int index,
                                               void *record, float scale)
{
    unsigned char *r = (unsigned char *)record;

    if (g_mobyManipulatorsEnabled == 0) {
        if (r[1] != 0) {
            mobyDetachManipulator_Metropolis(owner, record);
        }
        return;
    }

    if (r[1] == 0) {
        mobyAttachManipulator_Metropolis(owner, index, record);
    }
    *(float *)(r + 0x28) = scale;
    *(float *)(r + 0x20) = scale;
    *(float *)(r + 0x24) = scale;
}

extern int g_mobyReusableSlotScratch;   /* %gp_rel 0x1dcc70 -- read, see risks */
extern int g_mobyReusableSlotCount;     /* 0x248500 -- written */
extern unsigned int g_mobyReusableDistanceRef;   /* 0x2412ac */

/* mobyRefreshReusableDynamicSlotCount  28 instructions
 * contract : (void) -> void
 * confidence: high on the instructions
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : **the counter reads one global and writes a different one.** The loop
 *            body is `lw` from %gp_rel 0x1dcc70, `addiu +1`, `sw` to 0x248500.
 *            0x1dcc70 is zeroed once before the loop and never written again, so
 *            the incremented value is always 0 + 1, and 0x248500 receives 1 no
 *            matter how many mobies qualify.
 *
 *            The two addresses are genuinely distinct -- 0x1dcc70 is inside gp's
 *            reach and 0x248500 is not, so this is not a symbolisation artifact of
 *            the kind gp_relative_globals.md describes.
 *
 *            NOT recorded as a hazard. The rules require a hazard to assert the
 *            reconstruction is right and the original is dangerous; here the more
 *            likely reading is that the two globals are a deliberate pair -- a
 *            scratch input and a published result -- whose purpose is not visible
 *            from this function alone. The name says "Count", which fits neither
 *            reading comfortably. Reproduced exactly and left as a question.
 *
 *            What would settle it: read the other users of 0x248500 and of
 *            %gp_rel 0x1dcc70.
 *
 * Walks the pool from the boundary to the end, so dynamic mobies only, in strides
 * of 0x100. A moby qualifies when its state byte is below 0xFE, or when it is
 * 0xFE/0xFF and its +0xa0 exceeds a reference distance -- and additionally, when a
 * latch set by a previous 0xFF entry is armed. The latch arms via `movz` on
 * `state ^ 0xFF`, i.e. only for state exactly 0xFF, and never clears within the
 * loop.
 */
void mobyRefreshReusableDynamicSlotCount_Metropolis(void)
{
    Moby *m = g_mobyPoolBoundary;
    Moby *end = g_mobyPoolEnd;
    int latch = 0;

    g_mobyReusableSlotScratch = 0;
    if (m >= end) {
        return;
    }

    while (m < end) {
        unsigned char state = *((unsigned char *)m + 0x20);
        int qualifies = 0;

        if (state < 0xFE) {
            qualifies = 1;
        } else if (g_mobyReusableDistanceRef < *(unsigned int *)((char *)m + 0xA0)) {
            qualifies = 1;
        }

        if (qualifies || latch != 0) {
            g_mobyReusableSlotCount = g_mobyReusableSlotScratch + 1;   /* see risks */
            if (*((unsigned char *)m + 0x20) == 0xFF) {
                latch = 1;
            }
        }
        m = (Moby *)((char *)m + 0x100);
    }
}
