/* Moby pVar block allocator (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* ## The descriptor format
 *
 * The allocator's whole state is a array of 32-bit descriptors, and every field of
 * this function is bit surgery on them. Recovering the layout is the reusable part;
 * the splice logic is ordinary free-list work once the fields are named.
 *
 *   bits  0..7    size of this block, in 64-byte units
 *   bits  8..19   offset of this block, in 64-byte units
 *   bits 20..31   index of the next descriptor, as a word index; negative ends
 *
 * The size and offset are read with `(at >> 8) & 0xFFF` and `at & 0xFF`, and the
 * link with `sra(at, 20) << 2` -- an **arithmetic** shift, so the terminator is a
 * negative link rather than a sentinel value. That is the same "sign bit is the
 * terminator" convention mobyRelocateClassRecord and mobyRenderPatchClassMaterialRegs
 * both use, now in a third place.
 *
 * Rewrites preserve the low 20 bits with `sll 12; srl 12` and OR a fresh link in,
 * which is why the link field is written without masking anywhere.
 */

extern unsigned int *g_pvarFreeHead;    /* %gp_rel 0x1dcd70 */
extern unsigned int *g_pvarFreeTail;    /* %gp_rel 0x1dcd74 */
extern unsigned int *g_pvarSlotCursor;  /* %gp_rel 0x1dcd78 */
extern unsigned int *g_pvarSlotEnd;     /* %gp_rel 0x1dcd7c */
extern unsigned int *g_pvarDescriptors; /* %gp_rel 0x1dcd6c */
extern unsigned int  g_pvarCapacity;    /* %gp_rel 0x1dcd64, in 64-byte units */
extern unsigned char *g_pvarMemoryBase; /* %gp_rel 0x1dcd60 */

#define PVAR_UNIT 64

/* mobyAllocPVars  ~90 instructions
 * contract : (int bytes) -> void *, null when no block fits
 * confidence: medium-high. The control flow and bit fields are certain; the exact
 *            failure paths at the two `beq ... fail` exits are reproduced from
 *            their targets rather than from reading the shared tail in full.
 * matchable : no -- hand-written assembly. Trapping `add`/`addi`/`sub` appear
 *            throughout where a compiler emits the unsigned forms, and control flow
 *            uses bare `j` into mid-function labels that no C construct produces.
 * risks     : none for the descriptor format; see confidence for the tails.
 *
 * A first-fit free-list allocator over 64-byte units.
 *
 * ## The request is rounded up before anything else
 *
 * `(bytes + 63) >> 6` is the very first instruction, so every size below is in
 * units and the byte count never appears again. A reconstruction that kept bytes
 * and divided later would compare against unit-denominated fields.
 *
 * ## The running offset accumulates across the walk
 *
 * `t5` carries `offset + size` of the previous block, and the fit test is
 * `thisOffset - (running + needed) >= 0` -- i.e. the gap *before* this block is
 * large enough. So the allocator fits into holes between blocks, not into the
 * blocks themselves, and the running total is what makes a single pass sufficient.
 *
 * ## Two very different exits
 *
 * A mid-list fit splices a new descriptor between two existing ones. Running off
 * the end instead checks the remaining capacity and appends. Both then advance the
 * slot cursor past any non-empty slots, which is the shared tail both `j`s reach.
 */
void *mobyAllocPVars_Metropolis(int bytes)
{
    unsigned int needed = (unsigned int)(bytes + (PVAR_UNIT - 1)) >> 6;
    unsigned int *node = g_pvarFreeHead;
    unsigned int *prev = 0;
    unsigned int *slot = g_pvarSlotCursor;
    unsigned int running = 0;
    unsigned int result = 0;

    if (slot == g_pvarSlotEnd) {
        return 0;
    }
    if (node == 0) {
        return 0;   /* the empty-list path, reached by a separate exit */
    }

    for (;;) {
        unsigned int desc = *node;
        unsigned int offset = (desc >> 8) & 0xFFF;
        unsigned int size = desc & 0xFF;
        unsigned int before = running;
        int link;

        running = size + offset;

        if ((int)(offset - (before + needed)) >= 0) {
            /* fits in the gap ahead of this block */
            *slot = needed | (before << 8)
                  | ((unsigned int)((node - g_pvarDescriptors)) << 20);

            if (prev != 0) {
                *prev = (*prev & 0x000FFFFF)
                      | ((unsigned int)(slot - g_pvarDescriptors) << 20);
            } else {
                g_pvarFreeHead = slot;
            }
            result = (unsigned int)(g_pvarMemoryBase + before * PVAR_UNIT);
            break;
        }

        link = ((int)desc >> 20) << 2;
        prev = node;
        if (link < 0) {
            /* end of list -- append if capacity allows */
            if ((int)(g_pvarCapacity - (running + needed)) < 0) {
                return 0;
            }
            *g_pvarFreeTail = (*g_pvarFreeTail & 0x000FFFFF)
                            | ((unsigned int)(slot - g_pvarDescriptors) << 18);
            *slot = needed | (running << 8) | 0xFFF00000;
            g_pvarFreeTail = slot;
            result = (unsigned int)(g_pvarMemoryBase + running * PVAR_UNIT);
            break;
        }
        node = (unsigned int *)((char *)g_pvarDescriptors + link);
    }

    /* advance past occupied slots, stopping at the end of the table */
    do {
        slot++;
        if (slot == g_pvarSlotEnd) {
            break;
        }
    } while (*slot != 0);

    g_pvarSlotCursor = slot;
    return (void *)result;
}

extern void mobyPvarAssertFailed_Metropolis(void);   /* teq: __builtin_trap(), Task 24 */

/* mobyFreePVars  ~50 instructions
 * contract : (void *block) -> void
 * confidence: high
 *            spelling, and `pminw` (a SIMD parallel-minimum) used on a scalar.
 * matchable : no -- hand-written. Trapping arithmetic throughout, a `teq` with no C
 *            spelling, and `pminw` (a SIMD parallel-minimum) used on a scalar.
 * hazard   : freeing a pointer that is not in the free list executes
 *            `teq $zero, $zero` -- an unconditional trap. This is the second live
 *            assertion found in this cluster, after mobyGridFreeCellEntryRun's.
 *            Reproduced as an explicit abort; treating the not-found case as a
 *            no-op would make the function strictly more permissive than retail.
 * reach    : requires a caller to free a block the allocator does not know about --
 *            a double free, or a pointer that was never allocated. No caller has
 *            been read, so whether that is possible is UNPROVEN. What is certain is
 *            that the original chose to trap rather than ignore it.
 *
 * The inverse of mobyAllocPVars, walking the same descriptor list by offset.
 *
 * ## Freeing lowers the allocation cursor
 *
 * `pminw` keeps the slot cursor at the **minimum** of its current value and the
 * freed slot, so a free always makes the lowest-numbered free slot the next one
 * tried. Without it the cursor would only ever advance and freed slots below it
 * would never be reused. That single instruction is the whole slot-reuse policy.
 *
 * ## Three distinct unlink cases
 *
 * Emptying the list resets head, tail and cursor together; freeing the head moves
 * the head to the successor; anything else splices and additionally moves the tail
 * when the freed node was it. The head case reads the link with `>> 18` rather than
 * `>> 20 << 2`, which is the same value computed in one shift.
 */
void mobyFreePVars_Metropolis(void *block)
{
    unsigned int offset =
        (unsigned int)((unsigned char *)block - g_pvarMemoryBase) >> 6;
    unsigned int *node = g_pvarFreeHead;
    unsigned int *prev = 0;
    unsigned int desc;

    for (;;) {
        int link;

        desc = *node;
        if (((desc >> 8) & 0xFFF) == offset) {
            break;
        }
        link = ((int)desc >> 20) << 2;
        prev = node;
        if (link < 0) {
            mobyPvarAssertFailed_Metropolis();   /* teq -- not in the list */
            return;
        }
        node = (unsigned int *)((char *)g_pvarDescriptors + link);
    }

    *node = 0;
    if (node < g_pvarSlotCursor) {
        g_pvarSlotCursor = node;   /* pminw -- freeing lowers the cursor */
    }

    if (g_pvarFreeHead == g_pvarFreeTail) {
        g_pvarFreeHead = 0;
        g_pvarFreeTail = 0;
        g_pvarSlotCursor = g_pvarDescriptors;
        return;
    }

    if (g_pvarFreeHead == node) {
        g_pvarFreeHead = (unsigned int *)((char *)g_pvarDescriptors + (desc >> 18));
        return;
    }

    *prev = (*prev & 0x000FFFFF) | ((desc >> 20) << 20);
    if (g_pvarFreeTail == node) {
        g_pvarFreeTail = prev;
    }
}

extern unsigned int g_mobyGridCellWords[];   /* 0x28e9e0, same bitmap as the free half */

/* mobyGridAllocCellEntryRun  ~30 instructions
 * contract : (int runLength) -> int, the bit index of the allocated run
 * confidence: high
 *            plus 64-bit `dsllv`/`dsrlv` on a value that is logically 32-bit.
 * matchable : no -- hand-written. Trapping `addi` where a compiler emits `addiu`,
 *            plus 64-bit `dsllv`/`dsrlv` on a value that is logically 32-bit.
 * risks    : returns whatever the search ended on if the bitmap is entirely full;
 *            there is no failure value and no bound on the word scan. Not recorded
 *            as a hazard because the loop simply walks past the array rather than
 *            doing something specific, and no caller has been read to establish
 *            whether exhaustion is possible.
 *
 * The counterpart to mobyGridFreeCellEntryRun. Allocates `runLength` consecutive
 * bits and returns the starting index.
 *
 * ## Runs are self-aligned
 *
 * The candidate mask slides by `runLength` per step, not by one, so a run of 4 can
 * only start at a multiple of 4. That makes it a buddy-style allocator, and it is
 * why the free half can clear a run without being told where it started -- any
 * valid run's position is implied by its length.
 *
 * ## The 64-bit shift is what makes the loop terminate
 *
 * The mask is shifted with `dsllv`, so once it slides past bit 31 it becomes zero
 * in the low word rather than wrapping. The `a2 == 0x20` test then detects "no room
 * in this word" and moves to the next. A 32-bit shift would leave the mask
 * undefined past 31 and the loop would not reliably end.
 *
 * The word scan uses `lwu`, zero-extending into 64 bits so the full-word comparison
 * against 0xFFFFFFFF is unambiguous.
 */
int mobyGridAllocCellEntryRun_Metropolis(int runLength)
{
    unsigned int *word = g_mobyGridCellWords;
    unsigned long long runMask = (1ULL << runLength) - 1;
    int base = -0x20;

    for (;;) {
        unsigned long long mask;
        unsigned int value;
        int bit;

        do {
            value = *word++;
            base += 0x20;
        } while (value == 0xFFFFFFFFu);

        mask = runMask;
        bit = 0;
        while ((value & (unsigned int)mask) != 0) {
            mask <<= runLength;
            bit += runLength;
        }

        if (bit != 0x20) {
            word[-1] = value | (unsigned int)mask;
            return base + bit;
        }
        /* no room in this word -- the outer loop advances to the next */
    }
}
