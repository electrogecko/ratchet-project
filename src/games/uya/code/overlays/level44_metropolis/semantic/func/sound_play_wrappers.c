/* Shared sound-definition play wrappers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_soundHandleRecords_Metropolis[];      /* 0x1fe1a0 */
extern unsigned char *D_2481EC;
extern unsigned char *D_001DC95C;
extern int D_242A98;
extern int D_2481E8;
extern int vaSoundPlayFunc_Metropolis(
    const void *definition, int flags, void *owner,
    const void *position, int playOptions);

static unsigned char *soundPlayRecord(int handle)
{
    return g_soundHandleRecords_Metropolis + handle * 0x80;
}

/* soundPlayGlobalDefinition_Metropolis  36 instructions
 * contract : play one base-table definition and publish index/owner on success
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : only index<count is tested, so negative indices address before the table
 *
 * ## PLAYS ONE BASE GLOBAL DEFINITION WITH FIXED OPTION 0X400
 */
int soundPlayGlobalDefinition_Metropolis(
    int soundIndex, int flags, void *owner)
{
    int handle;
    unsigned char *record;

    if (D_2481EC == 0 || soundIndex >= D_242A98)
        return -1;
    handle = vaSoundPlayFunc_Metropolis(
        D_2481EC + soundIndex * 0x20, flags, owner, 0, 0x400);
    if (handle >= 0) {
        record = soundPlayRecord(handle);
        *(short *)(record + 0xCA) = (short)soundIndex;
        *(void **)(record + 0xDC) = owner;
    }
    return handle;
}

/* soundPlayExtraGlobalDefinition_Metropolis  42 instructions
 * contract : offset by base-count, play from the combined table, and attach user data
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the summed index receives only a signed upper-bound check
 *
 * ## PLAYS ONE EXTRA GLOBAL DEFINITION AND RECORDS ITS USER PAYLOAD
 */
int soundPlayExtraGlobalDefinition_Metropolis(
    int extraSoundIndex, int flags, void *owner, int userData)
{
    int soundIndex;
    int handle;
    unsigned char *record;

    if (D_2481EC == 0)
        return -1;
    soundIndex = extraSoundIndex + D_242A98;
    if (soundIndex >= D_2481E8)
        return -1;
    handle = vaSoundPlayFunc_Metropolis(
        D_2481EC + soundIndex * 0x20, flags, owner, 0, 0x400);
    if (handle >= 0) {
        record = soundPlayRecord(handle);
        *(int *)(record + 0x114) = userData;
        *(void **)(record + 0xDC) = owner;
        *(short *)(record + 0xCA) = (short)soundIndex;
    }
    return handle;
}

/* soundPlayAttachedToMoby_Metropolis  36 instructions
 * contract : play from the level table at moby position and attach the moby to handle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : -1 is rejected explicitly, but other negative ids pass the upper bound
 *
 * ## PLAYS ONE DEFINITION AT MOBY +0X40 AND RECORDS THE MOBY LINK
 */
int soundPlayAttachedToMoby_Metropolis(
    int soundId, int flags, unsigned char *ownerMoby, int playOptions)
{
    int handle;
    unsigned char *record;

    if (soundId >= D_2481E8 || soundId == -1)
        return -1;
    handle = vaSoundPlayFunc_Metropolis(
        D_001DC95C + soundId * 0x20, flags, 0,
        ownerMoby + 0x40, playOptions);
    if (handle >= 0) {
        record = soundPlayRecord(handle);
        *(short *)(record + 0xCA) = (short)soundId;
        *(unsigned char **)(record + 0x100) = ownerMoby;
    }
    return handle;
}

/* soundPlayIndexedGlobalVariant_Metropolis  43 instructions
 * contract : map group/variant pair to combined index and play with owner/options lanes
 * confidence: high -- the fifth and sixth integer lanes are proven by objdump
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : only group -1 and the computed upper bound are rejected
 *
 * ## PLAYS INDEX BASE + GROUP*4 + VARIANT_A*2 + VARIANT_B
 */
int soundPlayIndexedGlobalVariant_Metropolis(
    int groupIndex, int variantA, int variantB, int flags,
    void *owner, int playOptions)
{
    int soundIndex;
    int handle;
    unsigned char *record;

    if (groupIndex == -1)
        return -1;
    soundIndex = D_242A98 + groupIndex * 4 + variantA * 2 + variantB;
    if (soundIndex >= D_2481E8)
        return -1;
    handle = vaSoundPlayFunc_Metropolis(
        D_001DC95C + soundIndex * 0x20,
        flags, owner, 0, playOptions);
    if (handle >= 0) {
        record = soundPlayRecord(handle);
        *(short *)(record + 0xCA) = (short)soundIndex;
        *(void **)(record + 0xDC) = owner;
    }
    return handle;
}
