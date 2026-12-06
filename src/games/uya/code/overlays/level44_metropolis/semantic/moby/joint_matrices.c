/* Moby joint pose matrix assembly (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobyBuildPoseMatricesCore_Metropolis(Moby *m, unsigned char *map);

/* Joint selection scratch, 0x80 bytes of used-flags followed by an order list:
 *   [0x00..0x7e]  one byte per joint slot, 1 = needed by this request
 *   [0x7f]        highest slot index used, plus one
 *   [0x80..]      the requested joints in order, one byte each
 * A 0xFF is planted at the highest used index as a terminator for the core builder.
 */
extern unsigned char g_mobyJointSelect[];   /* 0x26d8c0 */

#define JOINT_ORDER_LIST 0x80
#define JOINT_COUNT_SLOT 0x7F

/* Pose matrices live in EE scratchpad, 64 bytes (four quadwords) each, indexed by
 * joint slot. The fourth distinct use of SPR in this cluster, after the pose
 * buffer, the VU constant block and the manipulator addresses. */
#define SPR_JOINT_MATRICES 0x70000000u
#define JOINT_MATRIX_BYTES 0x40

/* mobyBuildJointPoseMatrices  ~89 instructions
 * contract : (Moby *m, int count, const int *jointIds, void *outMatrices) -> void
 * confidence: high
 *            scalar maximum, and the callee-saved registers are preserved in the
 *            UPPER HALVES of $s4..$ra via pcpyld/pcpyud rather than on the stack.
 *            There is no stack frame at all; GCC has no way to express that.
 * matchable : no -- hand-written. Trapping arithmetic throughout, `pmaxw` used as a
 *            scalar maximum, and the callee-saved registers are preserved in the
 *            UPPER HALVES of $s4..$ra via pcpyld/pcpyud rather than on the stack.
 *            There is no stack frame at all; GCC has no way to express that.
 * risks    : none
 *
 * Resolves a list of requested joints into their parent closures, hands the
 * selection to the VU core builder, then gathers the resulting matrices out of
 * scratchpad in request order.
 *
 * ## Requesting a joint requests its whole ancestor chain
 *
 * Each requested id indexes the class joint table at `pClass->+0x1c`, whose entry
 * `+0x04` points at a chain record: a halfword count followed by that many parent
 * slot bytes. Every byte in the chain is marked used, not just the joint itself --
 * so asking for one joint pulls in every ancestor needed to place it.
 *
 * The **last** byte of the chain is the joint proper, and that is what gets appended
 * to the order list. The loop's `a3` simply retains the final iteration's value,
 * which is easy to misread as a bug: it is how the joint id is recovered without a
 * second lookup.
 *
 * ## The terminator is planted at the highest index, not the count
 *
 * `pmaxw` tracks the largest slot seen; afterwards `map[max] = 0xFF` and
 * `map[0x7f] = max + 1`. So the core builder scans until 0xFF rather than to a
 * count, and slots above the highest used one are never examined. Writing the
 * terminator at the count instead would truncate whenever the ids are sparse.
 *
 * ## The output is gathered in request order, not slot order
 *
 * The final loop walks the order list, and for each byte copies 64 bytes from
 * `scratchpad + slot * 64` to the next output slot. So the caller receives matrices
 * in the order it asked for them, while the core builder produced them indexed by
 * slot. That reordering is this function's real product -- the core does the maths,
 * this decides the layout.
 *
 * The output pointer is pre-decremented by 0x40 and incremented before each store,
 * so the first matrix lands at the caller's pointer exactly.
 */
void mobyBuildJointPoseMatrices_Metropolis(Moby *m, int count, const int *jointIds,
                                           void *outMatrices)
{
    unsigned char *map = g_mobyJointSelect;
    unsigned char *order = map + JOINT_ORDER_LIST;
    unsigned char **jointTable = *(unsigned char ***)((char *)m->pClass + 0x1C);
    unsigned char *out = (unsigned char *)outMatrices;
    int highest = 0;
    int i;

    for (i = 0; i < JOINT_ORDER_LIST; i++) {
        map[i] = 0;
    }

    for (i = 0; i < count; i++) {
        unsigned char *chain = *(unsigned char **)
            ((char *)jointTable + jointIds[i] * 4 + 4);
        int parents = *(unsigned short *)chain;
        unsigned char slot = 0;
        int k;

        for (k = 0; k < parents; k++) {
            slot = chain[4 + k];
            map[slot] = 1;
        }

        order[i] = slot;   /* the chain's last entry is the joint itself */
        if (slot > highest) {
            highest = slot;
        }
    }

    map[JOINT_COUNT_SLOT] = (unsigned char)(highest + 1);
    map[highest] = 0xFF;

    mobyBuildPoseMatricesCore_Metropolis(m, map);

    for (i = 0; i < count; i++) {
        const unsigned char *src =
            (const unsigned char *)(SPR_JOINT_MATRICES
                                    + ((unsigned int)order[i] << 6));
        int q;

        for (q = 0; q < JOINT_MATRIX_BYTES / 4; q++) {
            *(int *)(out + q * 4) = *(const int *)(src + q * 4);
        }
        out += JOINT_MATRIX_BYTES;
    }
}
