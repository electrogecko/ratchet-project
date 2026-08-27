/* Moby animation and state transitions (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* mobySetStateAndRememberPrevious  15 instructions
 * contract : (Moby *m, int newState, int subState) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Sets Moby.state, saves the outgoing state at +0x94, and clears the state-entry
 * latch so the new state gets one "first tick" again.
 *
 * ## This confirms what mobyConsumeStateEntryLatch is for
 *
 * The latch is bit 0 of the flag byte at +0xbe. `mobyConsumeStateEntryLatch`
 * test-and-sets it, returning 1 exactly once. This function **clears** it on every
 * state change. So the pair is "has this state been entered yet?" — armed by the
 * transition, consumed by the first tick that asks.
 *
 * Neither function alone shows that. The latch reader looked like a one-shot guard
 * of unknown scope; the scope is a state.
 *
 * Bit 1 is cleared as well, but only when subState is not -1. The flag byte is
 * therefore written twice on that path, which is preserved: retail stores the
 * bit-0 clear unconditionally in a delay slot, then stores again after clearing
 * bit 1.
 *
 * +0x94, +0x95 and +0x96 all fall inside horizon's unnamed unk_94[0x14], which this
 * narrows to: previous state, sub-state, and a halfword cleared on every
 * transition.
 */
#define MOBY_FLAGS            0xBE
#define MOBY_FLAG_STATE_ENTERED 0x01
#define MOBY_FLAG_BIT1          0x02
#define MOBY_PREV_STATE       0x94
#define MOBY_SUB_STATE        0x95
#define MOBY_STATE_TIMER      0x96

void mobySetStateAndRememberPrevious_Metropolis(Moby *m, int newState, int subState)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char flags = p[MOBY_FLAGS] & (unsigned char)~MOBY_FLAG_STATE_ENTERED;
    unsigned char previous = p[0x20];

    p[0x20] = (unsigned char)newState;
    p[MOBY_PREV_STATE] = previous;
    *(unsigned short *)(p + MOBY_STATE_TIMER) = 0;
    p[MOBY_FLAGS] = flags;

    if (subState != -1) {
        flags &= (unsigned char)~MOBY_FLAG_BIT1;
        p[MOBY_SUB_STATE] = (unsigned char)subState;
        p[MOBY_FLAGS] = flags;
    }
}

/* Two adjacent 16-entry word tables. 0x248540 + 16*4 == 0x248580 exactly, so they
 * tile -- the same pattern as the guber family arrays. Cleared together in one
 * interleaved loop rather than two, which is how the pairing is visible at all. */
extern unsigned int g_mobyAnimBlendRegistryA[16];   /* 0x248540 */
extern unsigned int g_mobyAnimBlendRegistryB[16];   /* 0x248580 */

/* mobyAnimBlendRegistryClear  14 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : counts 15 down to -1 on a `bgez`, so 16 iterations. Same
 *            off-by-one shape as mobyClearTrackedOverflowTable -- a descending
 *            loop terminating on negative, not on zero.
 */
void mobyAnimBlendRegistryClear_Metropolis(void)
{
    int i;

    for (i = 15; i >= 0; i--) {
        g_mobyAnimBlendRegistryA[i] = 0;
        g_mobyAnimBlendRegistryB[i] = 0;
    }
}

/* mobyAnimGetBlendShapeRange  17 instructions
 * contract : (Moby *m, int *outCount, int *outShift) -> void
 * confidence: high on structure and arithmetic
 *            portable idiom, so the encoding is unreachable however the C is
 *            written. The meaning is fully expressible; only the encoding is not.
 * matchable : no -- plzcw has no C spelling and GCC will not emit it from any
 *            portable idiom, so the encoding is unreachable however the C is
 *            written. The meaning is fully expressible; only the encoding is not.
 * risks    : none -- the reconstruction is faithful. See the matchable tag above
 *            for why it is structurally different from retail by construction.
 *
 * Reads a count from the class data and derives a power-of-two shift for it.
 *
 * `plzcw` counts leading bits matching the sign, minus one; for a positive value
 * that is `clz(x) - 1`. With `x = count << 1`, the result `30 - plzcw(x)` is
 * `31 - clz(count << 1)` -- the bit index of the top set bit of `count * 2`, i.e.
 * the smallest shift with `(1 << shift) >= count`. A bucket-count-to-shift
 * conversion.
 *
 * The class record is indexed as `pClass + (pClass[+0x2c] << 4)`, so +0x2c is both
 * a presence flag and a record index, and the records are 16 bytes. The count is
 * read with `lh` -- signed -- from +0x02 of that record.
 */
extern int mobyPlzcw_Metropolis(int x);   /* no C spelling; see risks */

void mobyAnimGetBlendShapeRange_Metropolis(Moby *m, int *outCount, int *outShift)
{
    unsigned char *cls = (unsigned char *)m->pClass;
    unsigned char index = cls[0x2C];
    short count;

    if (index == 0) {
        *outCount = 0;
        *outShift = 0;
        return;
    }

    count = *(short *)(cls + (index << 4) + 0x02);
    *outCount = count;
    *outShift = 0x1E - mobyPlzcw_Metropolis(count << 1);
}

/* The class index at 0x3bb100.
 *
 * Read out of the ROM rather than inferred: 137 records of 12 bytes, terminated by
 * a record whose first word is -1 at byte offset 0x66c. Every one of the 137 first
 * words is a plausible oClass (0 < x < 0x2000).
 *
 *   +0x00   oClass
 *   +0x04   pointer to this class's function table
 *   +0x08   0x3bb778 in every record examined -- a shared or default table
 *
 * ## This resolves an apparent contradiction, and both halves were right
 *
 * The project's standing note says the level vtable is classes of 9 slots, i.e. a
 * 36-byte stride, while this function walks a 12-byte stride at the same address.
 * They describe DIFFERENT REGIONS:
 *
 *   0x3bb100 .. 0x3bb76c   this index, 137 * 12 bytes
 *   0x3bb778 onward        the function tables themselves, 9 slots * 4 = 36 bytes
 *
 * Confirmed from the data: mobyGetDamagerFromUid90's address occurs at 0x3bb7bc,
 * 0x3bb7e0, 0x3bb804 ... with a gap of exactly 36 bytes between adjacent hits.
 * The index ends where the tables begin.
 *
 * So a reader of this cluster should not "correct" either figure. The lookup is
 * two-stage: find the class in a 12-byte index, follow +0x04 to a 36-byte table.
 */
extern unsigned int g_mobyClassIndex[];   /* 0x3bb100, 12-byte records */

/* mobyHasFunctionMapForOClass  16 instructions
 * contract : (int oClass) -> int, 1 when the class index contains this oClass
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : returns 0 immediately when the FIRST record's oClass is -1, i.e. an
 *            empty index, before entering the loop. Retail checks the terminator
 *            twice for that reason -- once up front, then once per iteration after
 *            advancing. Written below the same way rather than as a single loop,
 *            because a do-while would read the first record before testing it.
 */
int mobyHasFunctionMapForOClass_Metropolis(int oClass)
{
    unsigned int *record = g_mobyClassIndex;

    if (record[0] == 0xFFFFFFFFu) {
        return 0;
    }
    for (;;) {
        if ((int)record[0] == oClass) {
            return 1;
        }
        record += 3;   /* 12-byte records */
        if (record[0] == 0xFFFFFFFFu) {
            return 0;
        }
    }
}
