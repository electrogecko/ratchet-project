/* Weapon-reward proximity/claim driver and the "does this player need it" test
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int prev);
extern int mobyConsumeStateEntryLatch_Metropolis(void *moby);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
extern int weaponRewardHasQueuedCleanupEvent_Metropolis(void *moby);
extern int weaponRewardHasQueuedMaskEvent_Metropolis(void *moby);
extern int weaponRewardHasQueuedClaimEvent_Metropolis(void *moby);
extern void *weaponRewardQueueCleanupEvent_Metropolis(void *moby);
extern void weaponRewardQueueMaskEvent_Metropolis(void *moby);
extern void weaponRewardQueueClaimEvent_Metropolis(void *moby, int playerUid);
extern int weaponRewardPlayerCanClaim_Metropolis(unsigned char *p, void *moby,
                                                 int requireNoQueuedClaim);

extern unsigned char *vaPlayerStructArray_Metropolis[8];
extern unsigned char vaPlayerObfuscateAddr_Metropolis[];        /* store A, 0x3b6fe0, stride 255 */
extern unsigned char vaPlayerObfuscateWeaponAddr_Metropolis[];  /* store B, 0x3a1200, stride 209 */

extern int g_matchClockLimit;      /* 0x1a5f78 */
extern int g_rewardLifetime;       /* 0x24798c */
extern float g_rewardClaimRadiusSq;/* 0x24795c */

#define MOBY_POSITION   0x0010
#define MOBY_STATE      0x0020
#define MOBY_PVAR       0x0068

#define PVAR_WEAPON_MASK  0x0000   /* also written as -1 on master reset */
#define PVAR_UPGRADE_MASK 0x0002
#define PVAR_SPAWN_TIME   0x000C

#define P_UID           0x0000
#define P_POSITION      0x00A0
#define P_MARKER_A      0x19E4   /* store A, step 5 */
#define P_MARKER_B      0x19E6   /* store A, step 5 */
#define P_HELD_WEAPONS  0x1A40   /* store B, step 3, divide */
#define P_HELD_UPGRADES 0x1A41   /* store B, step 3, divide */
#define P_LINK          0x2530
#define LINK_MOUNTED    0x027B

#define PLAYER_SLOTS 8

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

static unsigned short decodeB3Div(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        buf[i] = vaPlayerObfuscateWeaponAddr_Metropolis[((row + step) & 7) * 209
                                                        + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return (unsigned short)(hi / (((value ^ hi) << 16) + 1));
}

/* weaponRewardPlayerNeedsMaskedWeapon  185 instructions
 * contract : (unsigned char *p, unsigned char *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## `+0x1a41` IS A NEW MARKER, AND IT SITS NEXT TO `+0x1a40` IN THE SAME STORE
 *
 * Both use store B (`0x3a1200`, stride 209), step 3, divide layer -- the stride-1 marker
 * array pattern the weapon-slot code uses for `+0x1a19/1f/25/2b`. `+0x1a40` is the held
 * *weapon* mask and `+0x1a41` the held *upgrade* mask.
 *
 * `+0x1a40` was already known as the weapon-event-queue base (batch 57), where its first
 * byte doubles as this marker. So one address serves as a queue struct, a marker, and now
 * a decoded mask -- three readings.
 *
 * ## THE COVERAGE TEST IS `(a ^ m) & m == 0`, WHICH MEANS `a & m == m`
 *
 * Written as an xor-then-and rather than the direct `and`-compare, twice. It asks "does the
 * player already have every bit this reward offers"; the reward is needed if either the
 * upgrade mask or the weapon mask is not fully covered.
 *
 * ## THIS IS `weaponRewardPlayerCanClaim` MINUS THE TIMER
 *
 * The opening gate -- not mounted, `+0x19e6 != 0x14`, no queued claim -- is exactly that
 * function's, with the `+0x350 > 30` check dropped. So a player who is inside the claim
 * lockout can still be pulled in by the "needs it" path. Two overlapping predicates, one
 * strictly weaker, and the caller tries the strong one first.
 *
 * ## Four inlined decodes, ~150 of 185 instructions
 *
 * Two step-5 store-A gathers and two step-3 store-B gathers, all writing to the same pair of
 * stack words, so each overwrites the last.
 */
int weaponRewardPlayerNeedsMaskedWeapon_Metropolis(unsigned char *p, unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *link;
    int eligible = 0;
    int mounted = 0;
    unsigned short mask;

    link = *(unsigned char **)(p + P_LINK);
    if (link != 0 && link[LINK_MOUNTED] != 0) {
        mounted = (decodeA5(p + P_MARKER_A) == 0x31);
    }

    if (!mounted && decodeA5(p + P_MARKER_B) != 0x14) {
        eligible = !weaponRewardHasQueuedClaimEvent_Metropolis(moby);
    }
    if (!eligible) {
        return 0;
    }

    mask = decodeB3Div(p + P_HELD_UPGRADES);
    if (((mask ^ *(unsigned short *)(pvar + PVAR_UPGRADE_MASK))
         & *(unsigned short *)(pvar + PVAR_UPGRADE_MASK)) != 0) {
        return 1;
    }

    mask = decodeB3Div(p + P_HELD_WEAPONS);
    if (((mask ^ *(unsigned short *)(pvar + PVAR_WEAPON_MASK))
         & *(unsigned short *)(pvar + PVAR_WEAPON_MASK)) != 0) {
        return 1;
    }
    return 0;
}

/* weaponRewardDamageOrProximityCallback  101 instructions
 * contract : (unsigned char *moby, int masterMode) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The reward's per-frame driver, doubling as its reset entry point.
 *
 * ## THE SECOND ARGUMENT SWITCHES THE FUNCTION INTO A COMPLETELY DIFFERENT JOB
 *
 * Non-zero means "reset": set both masks to -1 and stamp the spawn time. Zero means "run the
 * state machine". Nothing is shared between the two arms except the pvar pointer, which is
 * loaded before the branch and reloaded inside one arm.
 *
 * ## The claim scan tries the strong predicate first, then the weak one
 *
 * For each of the eight player slots within `g_rewardClaimRadiusSq`:
 * `weaponRewardPlayerCanClaim(p, moby, 1)` first, and only if that declines,
 * `weaponRewardPlayerNeedsMaskedWeapon(p, moby)`. Both lead to the same
 * `weaponRewardQueueClaimEvent` and an immediate return, so the first eligible player in
 * slot order wins -- there is no nearest-player selection.
 *
 * ## The loop counter and the uid share a register
 *
 * `$iVar4` is the slot index and is then overwritten with `*(int *)player` before the queue
 * call. Harmless only because the function returns immediately afterwards; it means the loop
 * cannot be restructured to continue after a claim.
 *
 * ## The pvar pointer is reused as the player-array cursor
 *
 * `puVar3` holds `moby->pVar` on entry and is reassigned to `&vaPlayerStructArray` inside the
 * scan. Two unrelated pointers in one register, which is why the reset arm reloads it.
 *
 * ## The mask event is gated by a state-entry latch that is consumed, not tested
 *
 * `mobyConsumeStateEntryLatch` has a side effect -- it clears the latch. So the mask event
 * fires once per entry into state 3, and the `HasQueuedMaskEvent` check behind it is a
 * second, independent guard.
 */
void weaponRewardDamageOrProximityCallback_Metropolis(unsigned char *moby, int masterMode)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *p;
    unsigned char state;
    int i;

    if (masterMode != 0) {
        *(int *)(pvar + PVAR_WEAPON_MASK) = -1;
        *(int *)(pvar + PVAR_WEAPON_MASK + 4) = -1;
        *(int *)(pvar + PVAR_SPAWN_TIME) = g_matchClockLimit;
        return;
    }

    state = moby[MOBY_STATE];
    if (state >= 3) {
        if (state == 3
            && mobyConsumeStateEntryLatch_Metropolis(moby)
            && !weaponRewardHasQueuedMaskEvent_Metropolis(moby)) {
            weaponRewardQueueMaskEvent_Metropolis(moby);
        }
        return;
    }
    if (state == 0) {
        return;
    }

    if (*(int *)(pvar + PVAR_SPAWN_TIME) + g_rewardLifetime < g_matchClockLimit) {
        mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
        if (!weaponRewardHasQueuedCleanupEvent_Metropolis(moby)) {
            weaponRewardQueueCleanupEvent_Metropolis(moby);
        }
        return;
    }

    for (i = 0; i < PLAYER_SLOTS; i++) {
        p = vaPlayerStructArray_Metropolis[i];
        if (p == 0) {
            continue;
        }
        if (!(vecDistanceSquared_Metropolis((const float *)(p + P_POSITION),
                                            (const float *)(moby + MOBY_POSITION))
              < g_rewardClaimRadiusSq)) {
            continue;
        }
        if (weaponRewardPlayerCanClaim_Metropolis(p, moby, 1)) {
            weaponRewardQueueClaimEvent_Metropolis(moby, *(int *)(p + P_UID));
            return;
        }
        if (weaponRewardPlayerNeedsMaskedWeapon_Metropolis(p, moby)) {
            weaponRewardQueueClaimEvent_Metropolis(moby, *(int *)(p + P_UID));
            return;
        }
    }
}
