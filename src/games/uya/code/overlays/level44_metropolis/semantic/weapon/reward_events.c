/* Weapon-reward guber events and the claim predicate (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int a, int b);
extern void guberEventWriteBytes_Metropolis(void *event, const void *src, int bytes);
extern void guberMobyDeleteAndMobyDelete_Metropolis(void *moby);
extern int weaponRewardHasQueuedClaimEvent_Metropolis(void *moby);

extern unsigned char vaPlayerObfuscateAddr_Metropolis[];   /* store A, 0x3b6fe0 */

#define MOBY_STATE      0x0020
#define MOBY_PVAR       0x0068

#define PVAR_WEAPON_MASK  0x0000
#define PVAR_UPGRADE_MASK 0x0002

#define P_MARKER_A      0x19E4   /* primary state   -- store A, step 5 */
#define P_MARKER_B      0x19E6   /* secondary state -- store A, step 5 */
#define P_CLAIM_TIMER   0x0350
#define P_LINK          0x2530
#define LINK_MOUNTED    0x027B

static unsigned int decodeA5(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

/* weaponRewardGetNetworkStateBlock  6 instructions
 * contract : (unsigned char *moby, void **ptrOut, int *sizeOut) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Publishes the pvar block itself, sixteen bytes, and returns 0.
 *
 * The size is written before the pointer -- the same ordering as
 * `weaponPickupGetNetworkStateBlockNoop`, which writes both as zero. Two functions in
 * different files agreeing on a store order that no caller can observe, so it is the
 * source's order, not a scheduling accident.
 */
int weaponRewardGetNetworkStateBlock_Metropolis(unsigned char *moby, void **ptrOut,
                                                int *sizeOut)
{
    void *block = *(void **)(moby + MOBY_PVAR);

    *sizeOut = 0x10;
    *ptrOut = block;
    return 0;
}

/* weaponRewardQueueCleanupEvent  9 instructions
 * contract : (void *moby) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Byte-for-byte the same wrapper as `weaponPickupQueueCleanupEvent`: kind 2, priority 0xfa,
 * no payload. Two identical functions in two families -- the cleanup event carries only its
 * kind, so nothing distinguishes a pickup's from a reward's except the moby it names.
 */
void *weaponRewardQueueCleanupEvent_Metropolis(void *moby)
{
    return guberEventCreateForMoby_Metropolis(moby, 2, 0, 0xFA);
}

/* weaponRewardDeferredDeleteIfDone  11 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Deletes the moby, guber registration and all, but only from state 5. Any other state is
 * left alone, so this is a poll rather than a teardown -- something else has to move the
 * reward into state 5 first.
 */
void weaponRewardDeferredDeleteIfDone_Metropolis(unsigned char *moby)
{
    if (moby[MOBY_STATE] == 5) {
        guberMobyDeleteAndMobyDelete_Metropolis(moby);
    }
}

/* weaponRewardQueueClaimEvent  17 instructions
 * contract : (void *moby, int playerUid) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE KIND IS 0 HERE AND 1 FOR THE EQUIVALENT PICKUP EVENT
 *
 * `weaponPickupQueuePlayerTakeEvent` is the same 17 instructions with the same 4-byte uid
 * payload and kind **1**. This one uses kind **0**. So the kind numbering is per-family, not
 * global -- a reward's "claim" and a pickup's "take" are the same idea with different
 * ordinals, and the two cleanup events above happen to agree on 2 by coincidence rather
 * than by a shared enum.
 */
void weaponRewardQueueClaimEvent_Metropolis(void *moby, int playerUid)
{
    void *event;
    int payload[4];

    event = guberEventCreateForMoby_Metropolis(moby, 0, 0, 0xFA);
    payload[0] = playerUid;
    guberEventWriteBytes_Metropolis(event, payload, 4);
}

/* weaponRewardQueueMaskEvent  30 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## TWO HALFWORDS THROUGH ONE STACK SLOT, TWO SEPARATE WRITER CALLS
 *
 * The two masks are adjacent in the pvar and would fit one four-byte write, but each is
 * copied into `auStack_30[0]` and shipped on its own. The second store reuses the same slot,
 * so the calls cannot be merged or reordered.
 *
 * That is worth preserving as written: it means the wire format is two independent
 * halfwords, and a future field inserted between them would not break the reader.
 */
void weaponRewardQueueMaskEvent_Metropolis(unsigned char *moby)
{
    void *event;
    unsigned char *pvar;
    unsigned short payload[8];

    event = guberEventCreateForMoby_Metropolis(moby, 1, 0, 0xFA);
    pvar = *(unsigned char **)(moby + MOBY_PVAR);

    payload[0] = *(unsigned short *)(pvar + PVAR_WEAPON_MASK);
    guberEventWriteBytes_Metropolis(event, payload, 2);

    payload[0] = *(unsigned short *)(pvar + PVAR_UPGRADE_MASK);
    guberEventWriteBytes_Metropolis(event, payload, 2);
}

/* weaponRewardPlayerCanClaim  98 instructions
 * contract : (unsigned char *p, void *moby, int requireNoQueuedClaim) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE MOUNTED PREDICATE IS SHARED WITH `playerUpdateLocalFrame`
 *
 * `p->+0x2530 != 0 && link[+0x27b] != 0 && decodeA5(+0x19e4) == 0x31` is exactly the pair of
 * conditions that gates the compressed-pose header bit in `playerUpdateLocalFrame` (batch
 * 56), where it appeared as `link[635] == 0 || +0x19e4 != 0x31`.
 *
 * Two functions in two clusters testing the same link byte against the same state constant
 * settles what it means: state 0x31 with the link flag set is a distinct mounted condition,
 * and it both changes what goes on the wire and blocks claiming a reward.
 *
 * ## Two full decodes of two different fields, ~80 of 98 instructions
 *
 * `+0x19e6` against 0x14 first, then `+0x19e4` against 0x31 only if the link checks pass.
 * The second gather is inside the `if`, so the common case pays for one decode, not two.
 *
 * ## The result register is the same one the decode scratch aliases
 *
 * `$16` is zeroed at entry and is the return value on every early exit; the decode writes
 * its eight gathered bytes to `0($29)`..`7($29)` and reads them back as two words. The
 * scratch outlives neither call, so the two stack words are reused by both decodes -- the
 * second overwrites the first.
 *
 * ## The claim timer is `> 30`, spelled `slti 31`
 *
 * `+0x350` must exceed 30 before a reward can be claimed at all, independent of everything
 * else. A quarter-second lockout at 120 Hz, or half a second at 60.
 */
int weaponRewardPlayerCanClaim_Metropolis(unsigned char *p, void *moby,
                                          int requireNoQueuedClaim)
{
    unsigned char *link;
    int mounted;

    if (decodeA5(p + P_MARKER_B) == 0x14) {
        return 0;
    }

    mounted = 0;
    link = *(unsigned char **)(p + P_LINK);
    if (link != 0 && link[LINK_MOUNTED] != 0) {
        mounted = (decodeA5(p + P_MARKER_A) == 0x31);
    }
    if (mounted) {
        return 0;
    }

    if (*(int *)(p + P_CLAIM_TIMER) < 31) {
        return 0;
    }
    if (requireNoQueuedClaim != 0
        && weaponRewardHasQueuedClaimEvent_Metropolis(moby)) {
        return 0;
    }
    return 1;
}
