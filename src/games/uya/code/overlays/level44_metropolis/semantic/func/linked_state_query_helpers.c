/* Small linked-state lookup and predicate helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *g_globalStateMoby_Metropolis;                   /* 0x25ba18 */
extern unsigned int g_oClass1981StateFieldA_Metropolis;      /* 0x2477d0 */
extern unsigned int g_oClass1981StateFieldB_Metropolis;      /* 0x2477d8 */
extern void *mobyGetPVarStateObject_Metropolis(void *moby);

/* globalStateObjectHasFlag2_Metropolis  16 instructions
 * contract : resolve the global moby's state object and test halfword flag two
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the global moby pointer is forwarded even when null
 *
 * ## TESTS FLAG TWO ONLY AFTER A SUCCESSFUL GLOBAL STATE LOOKUP
 */
int globalStateObjectHasFlag2_Metropolis(void)
{
    unsigned char *state =
        (unsigned char *)mobyGetPVarStateObject_Metropolis(g_globalStateMoby_Metropolis);
    return state != 0 && (*(unsigned short *)(state + 0x1E) & 2u) != 0;
}

/* oClass1981ResolveLinkedStateField_Metropolis  19 instructions
 * contract : resolve either supported field key and publish its four-byte size
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : outSize is written only for recognized keys; oClass is ignored
 *
 * ## MAPS KEYS 0x4027571/72 TO TWO FIXED GLOBAL STATE WORDS
 */
void *oClass1981ResolveLinkedStateField_Metropolis(
    int oClass, unsigned int fieldKey, int *outSize)
{
    void *field;
    (void)oClass;

    if (fieldKey == 0x04027571u)
        field = &g_oClass1981StateFieldA_Metropolis;
    else if (fieldKey == 0x04027572u)
        field = &g_oClass1981StateFieldB_Metropolis;
    else
        return 0;

    *outSize = 4;
    return field;
}

/* pVarStateObjectHasActiveLink_Metropolis  9 instructions
 * contract : return one iff pvar +0x98 and that object's +0x08 link are both non-null
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar pointer is trusted
 *
 * ## TESTS THE TWO-LEVEL ACTIVE-LINK CHAIN
 */
int pVarStateObjectHasActiveLink_Metropolis(const void *pvar)
{
    const unsigned char *state =
        *(const unsigned char *const *)((const unsigned char *)pvar + 0x98);
    return state != 0 && *(void *const *)(state + 0x08) != 0;
}
