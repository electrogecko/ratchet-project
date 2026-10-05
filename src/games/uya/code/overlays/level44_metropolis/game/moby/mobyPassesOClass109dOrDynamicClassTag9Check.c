/* shelf-compile-profile: opt_stack */
/* Subsystem: moby | Shelf: mobyPassesOClass109dOrDynamicClassTag9Check */

#include "uya_overlay_types.h"
extern Moby *g_mobyPoolStart;      /* 0x2485dc */
extern Moby *g_mobyPoolBoundary;   /* 0x2485e0 */
extern Moby *g_mobyPoolEnd;        /* 0x2485e4 */
extern int mobyIsDynamicClassTag9_Metropolis(Moby *m);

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

