/* Recovered direct-call effect ring-slot claim (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

extern unsigned char g_effectRingSlots[];   /* 0x25fc80, 64 slots of 64 bytes */
extern unsigned char g_effectStateBlock[];  /* 0x25ba00 -- cursor at +0x14 */

#define RING_STRIDE   64
#define RING_MASK     0x3F
#define RING_CURSOR   0x0014

#define SL_VECTOR     0x0010
#define SL_WORD_20    0x0020
#define SL_FLAGS      0x0024
#define SL_BYTE_28    0x0028
#define SL_BYTE_29    0x0029
#define SL_HALF_2A    0x002A
#define SL_PRIORITY   0x002C
#define SL_WORD_30    0x0030
#define SL_WORD_34    0x0034
#define SL_OWNER      0x0038
#define SL_WORD_3C    0x003C

#define SRC_WORD_10   0x0010
#define SRC_FLAGS     0x0014
#define SRC_BYTE_18   0x0018
#define SRC_BYTE_19   0x0019
#define SRC_HALF_1A   0x001A
#define SRC_PRIORITY  0x001C
#define SRC_WORD_20   0x0020
#define SRC_WORD_24   0x0024
#define SRC_WORD_28   0x0028

#define MOBY_RING_IDX 0x00A8   /* byte, 0xff = none */

/* metropolisRecoveredDirectCall_00476590  248 bytes / 62 instructions
 * proposed : effectRingClaimSlot  == metropolisRecoveredDirectCall_00476590 0x476590
 * evidence : callers `blitzCannonBuildAimVector` and `blitzCannonUpdate`; it either merges into
 *            the moby's existing ring slot or claims the next one and copies a record in.
 * contract : (Moby *moby, const unsigned char *record) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the slot field names below are structural; only `+0x2c` (compared) and `+0x38`
 *            (matched against the moby) have behaviour attached
 *
 * ## A HIGHER EXISTING PRIORITY KEEPS THE SLOT AND ONLY MERGES FLAGS
 *
 *     if (moby->ringIndex != 0xff
 *         && slot->owner == moby
 *         && record->priority < slot->priority) {
 *             slot->flags |= record->flags;
 *             return;                          /- keep the stronger entry -/
 *     }
 *     ... otherwise claim the next ring slot ...
 *
 * Three conditions must all hold to merge. Any one failing falls through to a fresh allocation --
 * including `slot->owner != moby`, which means a slot recycled out from under this moby is
 * detected by ownership rather than by the index being stale.
 *
 * ## THE OLD SLOT'S FLAGS ARE CARRIED FORWARD, BUT ONLY FROM ONE PATH
 *
 *     bc1fl 0x476608
 *       lw $11,36($4)        ; annulled slot: $11 = old slot->flags
 *
 * `$11` starts at zero and is loaded **only** on the branch-likely path -- the one where the moby
 * owned a slot but the new record outranks it. On the "no slot" and "not the owner" paths `$11`
 * stays 0, so nothing is inherited. The new slot then does `flags = record->flags | $11`.
 *
 * So a *promotion* inherits the previous flags and a *fresh claim* does not. That distinction
 * lives entirely in whether an annulled delay slot executed.
 *
 * ## The ring wraps with a mask, and the cursor is published in the `jr` delay slot
 *
 *     $6 = cursor + 1;
 *     $6 = $6 & 0x3f;                    /- 64 entries -/
 *     ...
 *     jr $31
 *       sw $6,20($7)                     /- 0x25ba14 -/
 *
 * The wrap is `& 0x3f`, not a compare-and-reset, so the ring is exactly 64 and slots are reused
 * without any liveness check -- claiming is unconditional once the merge test fails. The
 * moby's own index byte is written just before, so a moby whose slot is later recycled still
 * points at it until the owner check catches up.
 *
 * ## ONLY THE FIRST QUAD IS ZEROED
 *
 *     sq $0,0($4)            ; slot[0x00..0x0f] = 0
 *     sq $3,16($5)           ; slot[0x10..0x1f] = *record
 *
 * Everything from `+0x20` up is written field by field, so no stale bytes survive there -- but the
 * zeroing covers only the first sixteen bytes, and `+0x00..+0x0f` is the one region never written
 * from the record.
 *
 * ## THIRD READING OF `0x25ba00` -- THE BATCH-3 NAMING IS NOW THE OUTLIER
 *
 * Batch 3 named `0x25ba00` `g_packageSection0Base`, from `levelRelocateRuntimePackageTables`
 * publishing a resolved pointer there. Batch 8 read it as a struct base with a status word at
 * `+0x1c` and flagged the conflict. This function reads `+0x14` as a **ring cursor**, incremented
 * and masked.
 *
 * Two independent functions now treat `0x25ba00` as a state block with scalar fields at small
 * offsets, against one that treats the whole word as a published pointer. **The weight has shifted
 * against the batch-3 naming** -- but a pointer stored at `+0x00` and scalars at `+0x14`/`+0x1c`
 * are not actually incompatible, so I am still not renaming it. Recorded as a third sighting.
 */
void effectRingClaimSlot_Metropolis(void *moby, const unsigned char *record)
{
    unsigned char *m = (unsigned char *)moby;
    int cursor = *(int *)(g_effectStateBlock + RING_CURSOR);
    unsigned int carried = 0;
    unsigned char *slot;

    if (m[MOBY_RING_IDX] != 0xFF) {
        unsigned char *owned = g_effectRingSlots + m[MOBY_RING_IDX] * RING_STRIDE;

        if (*(void **)(owned + SL_OWNER) == moby) {
            if (*(float *)(record + SRC_PRIORITY) < *(float *)(owned + SL_PRIORITY)) {
                *(unsigned int *)(owned + SL_FLAGS) |= *(unsigned int *)(record + SRC_FLAGS);
                return;
            }
            carried = *(unsigned int *)(owned + SL_FLAGS);
        }
    }

    slot = g_effectRingSlots + cursor * RING_STRIDE;
    *(Task16QuadWord *)(slot + 0x00) = *(const Task16QuadWord *)"\0";
    *(Task16QuadWord *)(slot + SL_VECTOR) = *(const Task16QuadWord *)record;

    *(unsigned int *)(slot + SL_FLAGS) = *(unsigned int *)(record + SRC_FLAGS) | carried;
    *(int *)(slot + SL_WORD_20) = *(int *)(record + SRC_WORD_10);
    slot[SL_BYTE_28] = record[SRC_BYTE_18];
    slot[SL_BYTE_29] = record[SRC_BYTE_19];
    *(unsigned short *)(slot + SL_HALF_2A) = *(const unsigned short *)(record + SRC_HALF_1A);
    *(float *)(slot + SL_PRIORITY) = *(const float *)(record + SRC_PRIORITY);
    *(float *)(slot + SL_WORD_34) = *(const float *)(record + SRC_WORD_24);
    *(void **)(slot + SL_OWNER) = moby;
    *(int *)(slot + SL_WORD_30) = *(int *)(record + SRC_WORD_20);
    *(int *)(slot + SL_WORD_3C) = *(int *)(record + SRC_WORD_28);

    m[MOBY_RING_IDX] = (unsigned char)cursor;
    *(int *)(g_effectStateBlock + RING_CURSOR) = (cursor + 1) & RING_MASK;
}
