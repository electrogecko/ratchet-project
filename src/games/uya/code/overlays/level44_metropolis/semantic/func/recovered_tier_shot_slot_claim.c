/* Recovered direct-call shot-slot claim (Task 16, unnamed recovered-call tier -- not linked).
 * Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

extern void effectMotionGetMovementAxisVector_Metropolis(const void *src, void *slot, int mode);
                                                       /* 0x47ecc0 */

extern unsigned char g_shotSlots[];   /* 0x2c0ba0, 128 slots of 32 bytes */

#define SLOT_STRIDE   32
#define SLOT_COUNT    128
#define SLOT_FLOAT_A  0x0010
#define SLOT_FLOAT_B  0x0014
#define SLOT_FLOAT_C  0x0018
#define SLOT_OWNER    0x001C

#define MOBY_POSITION 0x0010

/* metropolisRecoveredDirectCall_004c3a10  124 bytes / 31 instructions
 * proposed : shotSlotClaim  == metropolisRecoveredDirectCall_004c3a10 0x4c3a10
 * evidence : both callers are `gravityBombShot1Create` and `gravityBombShot3Create`; it finds a
 *            free slot in a 128-entry table, claims it for the caller's moby, and returns the
 *            index or `-1`.
 * contract : (void *owner, const float *source, float a, float b, float c) -> int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the three floats are stored adjacently and never read here; `0x2c0ba0` is unnamed
 *            elsewhere
 *
 * ## THE SECOND ARGUMENT IS OPTIONAL, AND ITS FALLBACK IS THE OWNER'S POSITION
 *
 *     beqzl $5,0x4c3a40
 *       lq $2,16($4)          ; source == NULL  ->  take owner->position (+0x10)
 *     lq $2,0($5)             ; otherwise take *source
 *
 * A branch-likely whose annulled slot supplies the default. So passing `NULL` is not an error --
 * it means "use the owner's own position". A reconstruction that treats `source` as mandatory
 * loses a documented calling mode, and one that null-checks and returns early breaks both
 * callers.
 *
 * ## `-1` IS "TABLE FULL", AND `0` IS A VALID SLOT
 *
 * The scan runs 128 slots and falls out to `addiu $2,$0,-1`. As with
 * `activeRecordFindHandleByKey` (batch 12), a caller testing `if (claim(...))` misreads slot 0 as
 * failure and a full table as success. Only `>= 0` is correct.
 *
 * ## THE CLAIM IS NOT ATOMIC WITH THE SEARCH, AND THE OWNER STORE COMES FIRST
 *
 *     sw   $4,28($3)          ; slot->owner = owner   -- the claim
 *     swc1 $f12,16($3)
 *     swc1 $f13,20($3)
 *     jal  effectMotionGetMovementAxisVector
 *       swc1 $f14,24($3)      ; the third float, in the delay slot
 *
 * The occupancy flag *is* the owner pointer at `+0x1c`, and it is written before the slot's other
 * fields and before the callee runs. Anything that inspects the table during
 * `effectMotionGetMovementAxisVector` sees a claimed slot with two of its three floats set and a
 * stale quadword. Not a defect on a single-threaded frame loop, but it is the observable order.
 *
 * ## The quadword goes to the stack, not to the slot
 *
 * `sq $2,0($29)` puts the chosen source vector in a stack buffer, which is then passed as the
 * callee's **first** argument with the slot as the second. So the slot's vector content is
 * written by the callee, not here -- this function only sets `+0x10`..`+0x18` and `+0x1c`.
 *
 * ## The index advance is duplicated across the two exits
 *
 * `addiu $16,$16,1` sits in the occupied-slot `bnezl` annulled slot, while the pointer advance
 * `addiu $3,$3,32` sits in the loop-test `bnez` delay slot. Index and pointer are stepped by two
 * different instructions in two different basic blocks -- the same split as the search idiom in
 * batches 12, 19 and 20.
 */
int shotSlotClaim_Metropolis(void *owner, const float *source, float a, float b, float c)
{
    unsigned char *slot = g_shotSlots;
    int index = 0;

    do {
        if (*(void **)(slot + SLOT_OWNER) == 0) {
            Task16QuadWord staged;

            if (source == 0) {
                staged = *(const Task16QuadWord *)((unsigned char *)owner + MOBY_POSITION);
            } else {
                staged = *(const Task16QuadWord *)source;
            }

            *(void **)(slot + SLOT_OWNER) = owner;
            *(float *)(slot + SLOT_FLOAT_A) = a;
            *(float *)(slot + SLOT_FLOAT_B) = b;
            *(float *)(slot + SLOT_FLOAT_C) = c;

            effectMotionGetMovementAxisVector_Metropolis(&staged, slot, 1);
            return index;
        }
        index++;
        slot += SLOT_STRIDE;
    } while (index < SLOT_COUNT);

    return -1;
}
