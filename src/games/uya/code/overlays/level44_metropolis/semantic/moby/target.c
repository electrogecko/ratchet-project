/* Moby targeting eligibility (Task 13, semantic reconstruction -- not linked).
 *
 * Reconstructed early in the moby cluster despite its size because it is the
 * function that proved guber family 0 is the player: it resolves a moby to its
 * guber object, checks the family, and only then reads player-shaped offsets.
 * Everything the player cluster now assumes about those offsets rests on this
 * check being here.
 */
#include "uya_overlay_types.h"

extern void *vaGuberGetObjectByMoby_Metropolis(void *moby);
extern void *mobyGetPVarStateObject_Metropolis(Moby *m);
extern int playerDecodeStateMarker_Metropolis(unsigned char *marker);

/* Moby.state sentinels. Both mean "not a valid target", and they are distinct
 * values rather than a range, so they are recorded separately. */
#define MOBY_STATE_DEAD_FE 0xFE
#define MOBY_STATE_DEAD_FD 0xFD

/* attachedMobyTargetIsEligible  ~135 instructions with both decoders inlined
 * contract : (Moby *m, void *context) -> int, 1 when m may be targeted
 * confidence: high on control flow; several of the constants are opaque
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the class byte at pClass +0x46 must equal 5, the pVar byte at +0x0e
 *            must not equal 3, and oClass 0x10aa and 0x1080 are rejected by name.
 *            All four are reproduced as bare constants -- nothing here says what
 *            any of them mean, and inventing names would be guessing.
 *
 * A chain of rejections. What makes it worth reading is the ORDER: cheap field
 * tests first, then a guber lookup, then a virtual call, then the player-state
 * decode, and only then the oClass and pVar checks. The expensive obfuscated
 * decode is reached last, and only for players.
 *
 * ## The family check
 *
 * After resolving the guber object it tests `family == 0` before touching
 * +0x19e4, +0x19e6 or +0x2530. Family 0 is the player -- vaGuberGetObjectByUID
 * dispatches it to vaFindPlayerByHandle. Non-players skip straight to the oClass
 * checks. Those offsets would be far past the end of a 0x54-byte GuberMobyObject,
 * so the check is a type discriminator, not an optimisation. Same pattern as
 * guberMobyIsLocallyControlled testing family 7 before reading +0x2c.
 *
 * ## A fourth guber vtable slot
 *
 * Calls the guber object's function table at +0x1c with (object, context) and
 * rejects the moby when it returns NON-zero. That slot joins +0x08 init,
 * +0x0c tick and +0x14 event as the fourth attested entry.
 *
 * CORRECTION. This comment previously concluded from that polarity that slot +0x1c
 * "reads as 'is this excluded?'". Too strong, and wrong.
 * mobyPassesOClass109dOrDynamicClassTag9Check calls the SAME slot and treats a
 * non-zero result as a reason to **pass**, the opposite sense -- while passing -1
 * as the second argument where this caller passes a context pointer.
 *
 * So +0x1c is a parameterised query, not a fixed predicate: the argument selects
 * what is being asked and the caller interprets the answer. Naming its role from
 * one call site was exactly the mistake .agents/rules/hazard_annotations.md warns
 * about, made two days after writing the rule.
 *
 * ## Both null paths agree, by different routes
 *
 * If the guber lookup fails, the moby is rejected when modeBits bit 0 is set and
 * otherwise falls through to the same oClass checks the family-non-zero path
 * reaches. So a moby with no guber object is still targetable on class grounds --
 * the guber object gates only the player-specific reasons to refuse.
 */
int attachedMobyTargetIsEligible_Metropolis(Moby *m, void *context)
{
    void *o;
    void *pClass;
    void *pVarState;

    if (m == 0) {
        return 0;
    }

    {
        unsigned char state = *((unsigned char *)m + 0x20);

        if (state == MOBY_STATE_DEAD_FE || state == MOBY_STATE_DEAD_FD) {
            return 0;
        }
    }

    pClass = m->pClass;
    if (pClass == 0) {
        return 0;
    }
    if (*((unsigned char *)pClass + 0x46) != 5) {
        return 0;
    }

    o = vaGuberGetObjectByMoby_Metropolis(m);
    if (o != 0) {
        int (*excluded)(void *, void *) =
            (int (*)(void *, void *))(*(void ***)((char *)o + 0x14))[0x1c / 4];

        if (excluded(o, context) != 0) {
            return 0;
        }

        if ((*((unsigned char *)o + 0x03) & 0xF) == 0) {
            /* family 0 -- o is a player, so the player offsets are legal */
            unsigned char *p = (unsigned char *)o;
            void *linked;

            if (playerDecodeStateMarker_Metropolis(p + 0x19E6) == 0x14) {
                return 0;
            }

            linked = *(void **)(p + 0x2530);
            if (linked != 0 && *((unsigned char *)linked + 0x27B) != 0) {
                if (playerDecodeStateMarker_Metropolis(p + 0x19E4) == 0x31) {
                    return 0;
                }
            }
        }
    } else {
        if (m->modeBits & 0x1) {
            return 0;
        }
    }

    if (m->oClass == 0x10AA || m->oClass == 0x1080) {
        return 0;
    }

    pVarState = mobyGetPVarStateObject_Metropolis(m);
    if (pVarState == 0) {
        return 0;
    }
    if (*((unsigned char *)pVarState + 0x0E) == 3) {
        return 0;
    }
    return 1;
}
