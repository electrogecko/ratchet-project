/* Moby pVar state accessors (Task 13, semantic reconstruction -- not linked).
 *
 * Three near-identical functions that reach a state object through Moby.pVar,
 * gated on the same bit. Reconstructed together because they are only interesting
 * as a set: what one of them omits is visible solely by comparison with the other
 * two.
 *
 * All three require `modeBits & 0x20` before touching pVar, which makes bit 5 the
 * "pVar holds a linked state object" flag. Three independent agreements, and the
 * bit is checked before the pointer is used in every case -- so the flag is the
 * primary guard and the null check, where present, is a second one.
 */
#include "uya_overlay_types.h"

#define MOBY_MODEBITS_HAS_STATE_OBJECT 0x20

/* mobyGetPVarStateObject  11 instructions
 * contract : (Moby *m) -> void *, null unless m and m->pVar are non-null and
 *            modeBits bit 5 is set
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : checks in the order m, pVar, modeBits -- pointer first, flag last.
 *            Its two siblings check the flag before the pointer. Same guards,
 *            different order, which is why the omission in
 *            mobyGetLinkedStateObjectValue is easy to miss when reading them one
 *            at a time.
 */
void *mobyGetPVarStateObject_Metropolis(Moby *m)
{
    if (m == 0) {
        return 0;
    }
    if (m->pVar == 0) {
        return 0;
    }
    if (!(m->modeBits & MOBY_MODEBITS_HAS_STATE_OBJECT)) {
        return 0;
    }
    return *(void **)m->pVar;
}

/* mobyGetLinkedTransformState  13 instructions
 * contract : (Moby *m) -> int, 0 unless m and m->pVar are non-null and modeBits
 *            bit 5 is set
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the fully guarded member of the group -- m, then the flag, then pVar.
 */
int mobyGetLinkedTransformState_Metropolis(Moby *m)
{
    if (m == 0) {
        return 0;
    }
    if (!(m->modeBits & MOBY_MODEBITS_HAS_STATE_OBJECT)) {
        return 0;
    }
    if (m->pVar == 0) {
        return 0;
    }
    return *(int *)((char *)m->pVar + 0x08);
}

/* mobyGetLinkedStateObjectValue  11 instructions
 * contract : (Moby *m) -> int, 0 unless m is non-null and modeBits bit 5 is set
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * hazard   : pVar is dereferenced without a null check. Both sibling accessors --
 *            mobyGetPVarStateObject and mobyGetLinkedTransformState -- test pVar
 *            for null before using it; this one tests only m and the flag, then
 *            loads through pVar + 0x10 unconditionally. Reproduced as written; a
 *            check the original lacks would make the reconstruction wrong.
 * reach    : requires modeBits bit 5 set while pVar is null. Nothing here shows
 *            whether the flag and the pointer can disagree, and no writer of
 *            either has been read yet, so this is UNPROVEN. What raises it above
 *            speculation is that two functions guarding the same field the same
 *            way both considered null reachable -- whoever wrote them expected the
 *            flag alone to be insufficient.
 */
int mobyGetLinkedStateObjectValue_Metropolis(Moby *m)
{
    if (m == 0) {
        return 0;
    }
    if (!(m->modeBits & MOBY_MODEBITS_HAS_STATE_OBJECT)) {
        return 0;
    }
    return *(int *)((char *)m->pVar + 0x10);   /* no null check; see hazard */
}
