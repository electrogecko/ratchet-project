/* Moby pool traversal and class predicates (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* Three pointers describing the moby pool, 4 bytes apart:
 *
 *   0x2485dc   start
 *   0x2485e0   boundary  -- guberMobyEnsureStatic compares a moby against this
 *   0x2485e4   end
 *
 * That connects two clusters. `guberMobyEnsureStatic` partitions mobies by
 * comparing their ADDRESS against 0x2485e0, which read alone said only "static and
 * dynamic mobies live in separate regions". The three pointers show what those
 * regions are: two halves of one contiguous pool, split at the middle pointer.
 *
 * The traversal below confirms the element size independently -- it advances by
 * 0x100, which is exactly sizeof(Moby).
 */
extern Moby *g_mobyPoolStart;      /* 0x2485dc */
extern Moby *g_mobyPoolBoundary;   /* 0x2485e0 */
extern Moby *g_mobyPoolEnd;        /* 0x2485e4 */

extern int mobyIsDynamicClassTag9_Metropolis(Moby *m);

/* mobyGetLastDynamicClassRecord  16 instructions
 * contract : (void) -> void *, the pClass of the last moby in the pool
 * confidence: high on the instructions
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : **the empty case returns the wrong kind of thing.** When start == end
 *            the function returns the END POINTER, because $v0 was loaded with it
 *            for the comparison and never overwritten. Every other path returns a
 *            pClass read from +0x24. A caller that does not special-case an empty
 *            pool receives a Moby* where it expects a class pointer.
 *
 *            Not recorded as a hazard: no caller has been read, and if the pool is
 *            never empty in practice the path is unreachable. It is a
 *            reconstruction-visible oddity rather than an established defect.
 *
 * note     : the loop body loads +0x24 on every iteration and discards all but the
 *            last -- the shape GCC produces from `while (p != end) { x = p->pClass;
 *            p++; }`. It also carries three `nop`s, which like
 *            mobyClearTrackedOverflowTable's two are scheduling padding rather than
 *            a delay.
 */
void *mobyGetLastDynamicClassRecord_Metropolis(void)
{
    Moby *p = g_mobyPoolStart;
    Moby *end = g_mobyPoolEnd;
    void *last;

    if (p == end) {
        return (void *)end;   /* see risks -- not a pClass */
    }

    last = p->pClass;
    while (p != end) {
        p = (Moby *)((char *)p + 0x100);   /* sizeof(Moby) */
        last = p->pClass;
    }
    return last;
}

/* mobyPassesDynamicClass1f6Check  19 instructions
 * contract : (Moby *m) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the polarity is easy to invert. It passes when the moby is NOT a
 *            dynamic class-tag-9 moby, and when it is, only for oClass 0x1f6. So
 *            the tag-9 test is an exclusion with a single exemption, not a
 *            requirement. Written with the `!` explicit for that reason.
 */
int mobyPassesDynamicClass1f6Check_Metropolis(Moby *m)
{
    if (m == 0) {
        return 0;
    }
    if (!mobyIsDynamicClassTag9_Metropolis(m)) {
        return 1;
    }
    return m->oClass == 0x1F6;
}

/* mobyColorPulseMaskAllowsCurrentBit  17 instructions
 * contract : (void *unused, void *record) -> int, 1 when the record's current bit
 *            is set in its mask
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : third function in this cluster to ignore its first parameter, after
 *            mobyResolveAnimSeqIdOrCurrent and mobyHasOClass18ab. At three
 *            instances this is clearly a shared calling convention rather than
 *            three oversights -- most likely a context or `self` pointer these
 *            particular implementations do not need.
 * note     : the shift is `srav`, arithmetic, but the value comes from `lhu` and
 *            is therefore zero-extended, so it behaves logically across the 16 bits
 *            that matter. The shift amount is read with `lh` -- signed -- and only
 *            -1 is filtered out; MIPS masks the amount to 5 bits, so other negative
 *            values would shift by an unintended positive amount rather than fault.
 *            Reproduced as written.
 */
int mobyColorPulseMaskAllowsCurrentBit_Metropolis(void *unused, void *record)
{
    unsigned char *r = (unsigned char *)record;
    unsigned short mask;
    short index;

    (void)unused;

    if (r[0x49] == 0) {
        return 0;
    }
    if (*(unsigned short *)(r + 0x4A) == 0) {
        return 0;
    }
    index = *(short *)(r + 0x3A);
    if (index == -1) {
        return 0;
    }

    mask = *(unsigned short *)(r + 0x4A);
    return (mask >> index) & 1;
}

/* mobyPassesOClass109dOrDynamicClassTag9Check  21 instructions
 * contract : (Moby *m, void *guberObject) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * For oClass 0x109d only, asks the guber object's function table slot +0x1c with
 * an argument of -1; a non-zero answer passes immediately. Everything else -- and
 * oClass 0x109d when that query answers zero -- falls back to the dynamic
 * class-tag-9 test.
 *
 * ## The +0x1c slot is a query, not a predicate
 *
 * attachedMobyTargetIsEligible calls the same slot and **rejects** on a non-zero
 * result. This one **accepts** on a non-zero result. The difference travels with
 * the second argument: a context pointer there, -1 here.
 *
 * So the slot answers a question the caller chooses, and its return value has no
 * fixed polarity. An earlier annotation in semantic/moby/target.c called it an
 * "exclusion test" on the strength of that single caller; that has been corrected
 * in place.
 */
int mobyPassesOClass109dOrDynamicClassTag9Check_Metropolis(Moby *m, void *guberObject)
{
    if (m->oClass == 0x109D) {
        int (*query)(void *, int) =
            (int (*)(void *, int))(*(void ***)((char *)guberObject + 0x14))[0x1c / 4];

        if (query(guberObject, -1) != 0) {
            return 1;
        }
    }
    return mobyIsDynamicClassTag9_Metropolis(m) != 0;
}
