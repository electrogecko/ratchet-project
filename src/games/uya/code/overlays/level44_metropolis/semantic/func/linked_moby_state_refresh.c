/* Linked moby/global-state refresh and predicates
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *g_globalStateMoby_Metropolis;
extern unsigned char *D_001DCD4C;
extern unsigned char *D_34F4EC;
extern void *mobyGetPVarStateObject_Metropolis(void *moby);
extern void *family2ObjectFindByUid_Metropolis(int uid);

/* oClass166fRefreshTrackedMoby_Metropolis  32 instructions
 * contract : validate cached moby against source uid/alive byte, then resolve if absent
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a dead cached moby clears both cache and source uid before any lookup
 *
 * ## VALIDATES OR REBUILDS ONE UID-KEYED TRACKED-MOBY CACHE
 */
void oClass166fRefreshTrackedMoby_Metropolis(
    unsigned char **trackedMobySlot, int *sourceUidSlot)
{
    unsigned char *tracked = *trackedMobySlot;

    if (tracked != 0 && *(int *)tracked != *sourceUidSlot) {
        *trackedMobySlot = 0;
        tracked = 0;
    }
    if (tracked != 0 && tracked[0x31] == 0) {
        *trackedMobySlot = 0;
        *sourceUidSlot = 0;
        tracked = 0;
    }
    if (tracked == 0 && *sourceUidSlot != 0)
        *trackedMobySlot =
            (unsigned char *)family2ObjectFindByUid_Metropolis(*sourceUidSlot);
}

/* oClass166fLinkedSourceIsCurrent_Metropolis  23 instructions
 * contract : accept unlinked sentinels or compare source uid to current class-table uid
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all global/table pointers and both derived indices are trusted
 *
 * ## CHECKS WHETHER A LINKED SOURCE UID STILL MATCHES ITS CURRENT MOBY CLASS
 */
int oClass166fLinkedSourceIsCurrent_Metropolis(const void *moby)
{
    const unsigned char *pvar =
        *(const unsigned char *const *)((const unsigned char *)moby + 0x68);
    int sourceIndex = *(const int *)(pvar + 0xB8);
    int sourceUid;
    const unsigned char *sourcePvar;
    int classIndex;

    if (sourceIndex == -1)
        return 1;
    sourceUid = *(const int *)(pvar + 0xA0);
    if (sourceUid == -1)
        return 1;

    sourcePvar = *(const unsigned char *const *)(
        D_001DCD4C + sourceIndex * 0x100 + 0x68);
    classIndex = *(const int *)(sourcePvar + 0x2C);
    return *(const int *)(D_34F4EC + classIndex * 4 + 0xA8) == sourceUid;
}

/* globalStateObjectByte9IsOne_Metropolis  20 instructions
 * contract : resolve the optional global moby's state and test byte nine for exact one
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : unlike the adjacent flag helper, null global moby skips the resolver call
 *
 * ## TESTS THE GLOBAL STATE BYTE ONLY AFTER BOTH OPTIONAL LINKS RESOLVE
 */
int globalStateObjectByte9IsOne_Metropolis(void)
{
    unsigned char *state;

    if (g_globalStateMoby_Metropolis == 0)
        return 0;
    state = (unsigned char *)mobyGetPVarStateObject_Metropolis(
        g_globalStateMoby_Metropolis);
    return state != 0 && state[9] == 1;
}
