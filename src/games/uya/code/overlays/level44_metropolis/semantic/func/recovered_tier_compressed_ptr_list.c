/* Recovered direct-call compressed-pointer list insert/remove (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char *g_compressedPtrBase;   /* 0x2485dc */

/* The list is a halfword count at +0x00 followed by halfword tokens from +0x02. */
#define LIST_COUNT   0x0000
#define LIST_FIRST   0x0002

/* ## THE LIST STORES 16-BIT COMPRESSED POINTERS, NOT INDICES
 *
 *     insert:  token = (short)((pointer - g_compressedPtrBase) >> 8)
 *     lookup:  pointer = g_compressedPtrBase + (token << 8)
 *
 * The two functions below are an exact insert/lookup pair over that encoding, and neither makes
 * sense without it. Three consequences that a reconstruction must not smooth over:
 *
 * 1. **Pointers are quantised to 256 bytes.** The low eight bits are discarded on insert and
 *    restored as zero on lookup, so only 256-byte-aligned pointers survive the round trip. A
 *    misaligned pointer inserted here can never be found again by the remover.
 * 2. **The addressable window is +-8 MB** around `g_compressedPtrBase` -- a signed 16-bit token
 *    times 256. Anything outside aliases silently.
 * 3. The shift pair is written `sll $4,$4,0x8` then `sra $4,$4,0x10`, i.e. an arithmetic shift of
 *    the low 24 bits, **sign-extending from bit 23**. Writing `(short)(offset >> 8)` is the same
 *    value but a different instruction pair.
 *
 * The base is re-loaded from `0x2485dc` **inside** the remover's loop, once per element, rather
 * than hoisted -- so a callee that moved the base mid-scan would change the decoding. Reproduce
 * the reload.
 */

/* metropolisRecoveredDirectCall_0047b8a0  120 bytes / 30 instructions
 * proposed : compressedPtrListInsert  == metropolisRecoveredDirectCall_0047b8a0 0x47b8a0
 * evidence : callers `mineWeaponUpdate` and `miniRocketTubeShotCreate`; it encodes a pointer,
 *            refuses duplicates, honours a capacity, and appends.
 * contract : (unsigned char *pointer, unsigned char *list, int capacity) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x2485dc` is unnamed elsewhere
 *
 * ## SET SEMANTICS -- A DUPLICATE IS SILENTLY IGNORED
 *
 * The scan runs before the capacity check and returns outright on a match, so inserting the same
 * pointer twice is a no-op rather than an error. There is no return value distinguishing
 * "already present", "inserted" and "full": **all three paths converge on the same bare `jr`**.
 * A caller cannot tell whether the list changed.
 *
 * ## THE CAPACITY ARGUMENT IS SIGN-EXTENDED FROM 16 BITS
 *
 *     sll $6,$6,0x10
 *     sra $6,$6,0x10
 *
 * `capacity` is narrowed to a signed short on entry, so a caller passing a value above 32767 gets
 * a negative bound and the `count < capacity` test fails permanently -- the list silently stops
 * accepting entries. The count itself is a `short` too.
 *
 * ## The append index is computed by shifting the NEW count
 *
 *     $3 = count + 1;
 *     *(short *)list = $3;                  /- stored first -/
 *     slot = list + ((short)$3 * 2);        /- sll 16 / sra 15 = signed *2 -/
 *     *(short *)slot = token;
 *
 * The count is written **before** the element, and the element address is derived from the
 * incremented count -- which lands on `list + (count+1)*2`, i.e. exactly the slot after the last
 * existing element given that element 0 lives at `+0x02`. An off-by-one here is invisible without
 * tracing that the array starts after the header.
 */
void compressedPtrListInsert_Metropolis(unsigned char *pointer, unsigned char *list, int capacity)
{
    short token = (short)(((int)(pointer - g_compressedPtrBase) << 8) >> 16);
    short cap = (short)capacity;
    short count = *(short *)(list + LIST_COUNT);
    short newCount;

    if (count > 0) {
        short *p = (short *)(list + LIST_FIRST);
        int i = 1;

        do {
            if (*p == token) {
                return;   /* already present */
            }
            i++;
            p++;
        } while (count >= i);
    }

    if (*(short *)(list + LIST_COUNT) >= cap) {
        return;   /* full */
    }
    newCount = (short)(*(unsigned short *)(list + LIST_COUNT) + 1);
    *(short *)(list + LIST_COUNT) = newCount;
    *(short *)(list + newCount * 2) = token;
}

/* metropolisRecoveredDirectCall_0047b918  116 bytes / 29 instructions
 * proposed : compressedPtrListRemove  == metropolisRecoveredDirectCall_0047b918 0x47b918
 * evidence : callers `mineShotUpdateActiveTargeting` and `mineShotUpdate`; it decodes each token
 *            back to a pointer, matches, and compacts.
 * contract : (unsigned char *pointer, unsigned char *list) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none beyond the encoding note above
 *
 * ## SWAP-WITH-LAST, SO ORDER IS NOT PRESERVED
 *
 *     list[i] = list[count];      /- the last live element -/
 *     count--;
 *
 * Not a memmove -- the hole is filled from the end. Any caller iterating the list while removing
 * from it will skip the element that was moved down, the same hazard as
 * `effect109dPruneInactiveQueuedChildren` in Task 13, except there the bug was in the iteration
 * and here it is inherent to the container.
 *
 * The last element is read at `list + count * 2`, which with element 0 at `+0x02` is index
 * `count - 1` -- correct, and only correct because of the header offset.
 *
 * ## IT DECODES RATHER THAN ENCODES, WHICH IS WHY IT RELOADS THE BASE
 *
 * The remover could have encoded its argument once and compared tokens, as the inserter does.
 * Instead it decodes **every** stored token back to a pointer and compares pointers -- reloading
 * `g_compressedPtrBase` from memory on each iteration. That is more work per element and it is
 * what the assembly does.
 *
 * The comparison is therefore exact on the *decoded* value, so a pointer whose low eight bits were
 * non-zero at insert time is compared against its quantised form and never matches.
 *
 * ## A miss falls out of the loop into the same `jr` as an empty list
 *
 * No return value, no signal. As with the inserter, the caller cannot tell whether anything
 * happened.
 */
void compressedPtrListRemove_Metropolis(unsigned char *pointer, unsigned char *list)
{
    short count = *(short *)(list + LIST_COUNT);
    short *p;
    int i = 1;

    if (count <= 0) {
        return;
    }
    p = (short *)(list + LIST_FIRST);
    do {
        if (g_compressedPtrBase + (*p << 8) == pointer) {
            unsigned short live = *(unsigned short *)(list + LIST_COUNT);

            *p = *(short *)(list + live * 2);
            *(short *)(list + LIST_COUNT) = (short)(live - 1);
            return;
        }
        i++;
        p++;
    } while (*(short *)(list + LIST_COUNT) >= i);
}
