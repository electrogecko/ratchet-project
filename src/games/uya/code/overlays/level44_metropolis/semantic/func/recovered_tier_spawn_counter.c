/* Recovered direct-call spawn counter with a dead search (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void *g_attachedSpawnSlots[];   /* 0x248780..0x248784, two entries, scanned downwards */

#define MOBY_COUNTER   0x007F   /* byte */
#define MOBY_FLAG_B1   0x00B1   /* byte, bit 7 */
#define MOBY_GUARD_B2  0x00B2   /* signed halfword */

/* metropolisRecoveredDirectCall_00474d00  104 bytes / 26 instructions
 * proposed : attachedMobyBumpSpawnCounter  == metropolisRecoveredDirectCall_00474d00 0x474d00
 * evidence : both callers are `attachedMobySpawnOClass10aaChild` and
 *            `attachedMobySpawnOClass10aeChild`; the only lasting effect is a byte increment on
 *            the moby, behind two guards.
 * contract : (Moby *moby) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x7f`, `+0xb1` and `+0xb2` are unnamed elsewhere; the two-entry table at
 *            `0x248780` is unnamed and its purpose is unrecoverable from here -- see below
 *
 * ## THE TABLE SEARCH IS DEAD -- BOTH OUTCOMES FALL INTO THE SAME `return`
 *
 *     if (moby == g_attachedSpawnSlots[1]) return;      /- checked before the loop -/
 *     i = 1;
 *     do {
 *         i--;
 *         if (i < 0) return;                            /- not found -/
 *         if (moby == g_attachedSpawnSlots[i]) break;   /- found -> falls to the SAME return -/
 *         i--;
 *     } while (1);
 *
 * The loop's success exit at `0x474d58` and its exhaustion exit at `0x474d48` both land on
 * `0x474d60`, which is `jr $31`. **Nothing is stored, returned, or branched on.** The search
 * consumes seven instructions and produces nothing.
 *
 * This is the second dead construct found in the project after Task 13's
 * `effect109dRefreshOwnerTargetLists` -- a countdown loop with an empty body. The pattern is the
 * same: a body was removed and the surrounding control flow survived. Reproduce it; the
 * instructions are real even though the logic is not.
 *
 * ## The counter is only two entries deep, and the first is tested outside the loop
 *
 * `0x248784` is compared directly by a `beq` before the loop is entered; the loop then walks
 * *downwards* by four and reaches only `0x248780`. So the table is two words and the code checks
 * both -- once inline, once in a loop that was presumably written for more.
 *
 * Another descending walk, the fifth in this tier. The base address `0x248780` never appears; only
 * `0x248784` does, exactly as in the reset loops of batches 2 and 9.
 *
 * ## Two guards, two widths, adjacent fields
 *
 *     lh  $2,178($4)   ; +0xb2, SIGNED halfword -- negative aborts
 *     lbu $2,177($4)   ; +0xb1, byte -- bit 7 set aborts
 *
 * The halfword at `+0xb2` and the byte at `+0xb1` are adjacent but not overlapping, and they are
 * read at different widths and signednesses in consecutive guards. Neither is a boolean: one is a
 * sign test, the other a mask test.
 *
 * The increment itself is an unguarded `lbu`/`addiu`/`sb` on a byte, so it wraps silently at 256.
 */
void attachedMobyBumpSpawnCounter_Metropolis(void *moby)
{
    unsigned char *m = (unsigned char *)moby;
    int i;

    if (*(short *)(m + MOBY_GUARD_B2) < 0) {
        return;
    }
    if (m[MOBY_FLAG_B1] & 0x80) {
        return;
    }
    m[MOBY_COUNTER] = (unsigned char)(m[MOBY_COUNTER] + 1);

    if (moby == g_attachedSpawnSlots[1]) {
        return;
    }
    i = 1;
    for (;;) {
        i--;
        if (i < 0) {
            return;
        }
        if (moby == g_attachedSpawnSlots[i]) {
            return;   /* the search result is never used */
        }
        i--;
    }
}
