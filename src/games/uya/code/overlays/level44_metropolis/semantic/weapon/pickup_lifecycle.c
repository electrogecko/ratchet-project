/* Weapon-pickup lifecycle: guber events, teardown and delayed respawn
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int a, int b);
extern void guberEventWriteBytes_Metropolis(void *event, const void *src, int bytes);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int prev);
extern int weaponPickupHasFixedWeaponId_Metropolis(void *moby);
extern int weaponPickupIsOClass1b0b_Metropolis(void *moby);
extern int weaponPickupIsRandomWeaponPickupOClass_Metropolis(void *moby);
extern int weaponPickupIsOClass1af2_Metropolis(void *moby);
extern void weaponPickupEnsureLinkedHeldVisual_Metropolis(void *moby);
extern void weaponPickup1af3CleanupOrDelete_Metropolis(void *moby);
extern int weaponPickupIsEnabledForGameMode_Metropolis(unsigned char *moby);

#define MOBY_STATE       0x0020
#define MOBY_PVAR        0x0068
#define MOBY_OCLASS      0x00AA
#define MOBY_MODE_BITS   0x00A6
#define MOBY_PCLASS      0x00B0
#define MOBY_COLL_DAMAGE 0x0032
#define MOBY_COLL_DATA   0x0090
#define CLASS_MODE_BITS  0x0018
#define CLASS_COLLISION  0x0010

#define PVAR_HELD_MOBY   0x0078
#define PVAR_SCALE       0x0030
#define PVAR_RESPAWN     0x0070
#define PVAR_ARMED       0x0084

#define STATE_DELETED    0xFE
#define STATE_INACTIVE   0xFD

/* weaponPickupFunctionSlot08Noop  2 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A `jr $31` and its delay-slot `nop`. It exists to fill slot 8 of the moby function table,
 * which is indexed unconditionally, so the slot cannot hold null.
 */
void weaponPickupFunctionSlot08Noop_Metropolis(Moby *moby)
{
}

/* weaponPickupGetNetworkStateBlockNoop  4 instructions
 * contract : (void *moby, int *ptrOut, int *sizeOut) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Declines to publish a state block: writes zero to both out-parameters and returns zero.
 * The size is written *before* the pointer, which is the reverse of the order the fields
 * appear in every caller.
 */
int weaponPickupGetNetworkStateBlockNoop_Metropolis(void *moby, int *ptrOut, int *sizeOut)
{
    *sizeOut = 0;
    *ptrOut = 0;
    return 0;
}

/* weaponPickupQueueCleanupEvent  9 instructions
 * contract : (void *moby) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A thin wrapper over the guber event allocator with kind 2 and priority 0xfa. It returns
 * the event without writing a payload -- the cleanup event carries no data, only its kind.
 */
void *weaponPickupQueueCleanupEvent_Metropolis(void *moby)
{
    return guberEventCreateForMoby_Metropolis(moby, 2, 0, 0xFA);
}

/* weaponPickupQueuePlayerTakeEvent  17 instructions
 * contract : (void *moby, int playerUid) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The same allocator with kind 1, then a four-byte payload holding the taker's uid. The uid
 * is copied into a stack slot first and the *address* of that slot is passed, so the
 * writer's signature is by-pointer even for a single word.
 */
void weaponPickupQueuePlayerTakeEvent_Metropolis(void *moby, int playerUid)
{
    void *event;
    int payload[4];

    event = guberEventCreateForMoby_Metropolis(moby, 1, 0, 0xFA);
    payload[0] = playerUid;
    guberEventWriteBytes_Metropolis(event, payload, 4);
}

/* weaponPickupDeleteLinkedHeldMoby  37 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Releases the held-visual moby a pickup owns.
 *
 * ## THREE PREDICATES, ONE OUTCOME, AND A FOURTH THAT DOES LESS
 *
 * Fixed-weapon, oclass 0x1b0b and random-weapon pickups all take the full delete path.
 * Anything else with a held moby of oclass 0x1af3 goes through `weaponPickup1af3CleanupOrDelete`
 * instead, and anything else again just drops the pointer without freeing it.
 *
 * So there are three teardown strengths -- free, hand off, leak -- and the third is
 * reachable. Whatever owns those mobys, it is not this function.
 *
 * ## The pointer is cleared on all three arms
 *
 * `pvar->+0x78 = 0` is written separately in each branch rather than once after the `if`.
 * Three stores of the same zero to the same address.
 */
void weaponPickupDeleteLinkedHeldMoby_Metropolis(void *moby)
{
    unsigned char *pvar = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    unsigned char *held;

    if (*(void **)(pvar + PVAR_HELD_MOBY) == 0) {
        return;
    }
    held = *(unsigned char **)(pvar + PVAR_HELD_MOBY);

    if (weaponPickupHasFixedWeaponId_Metropolis(moby)
        || weaponPickupIsOClass1b0b_Metropolis(moby)
        || weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby)) {
        vaMobyDeleteFunc_Metropolis(held);
        *(void **)(pvar + PVAR_HELD_MOBY) = 0;
    } else if (*(short *)(held + MOBY_OCLASS) == 0x1AF3) {
        weaponPickup1af3CleanupOrDelete_Metropolis(held);
        *(void **)(pvar + PVAR_HELD_MOBY) = 0;
    } else {
        *(void **)(pvar + PVAR_HELD_MOBY) = 0;
    }
}

/* weaponPickupDeleteOrDeactivateMoby  46 instructions
 * contract : (void *moby, void *unused0, void *unused1) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two trailing arguments are accepted and forwarded by the caller but never
 *            read here; they are in the signature because this sits in a function table
 *
 * Puts a taken pickup into its dormant state.
 *
 * ## MODE BIT 0x1000 IS CLEARED, CONDITIONALLY RESTORED, THEN SET UNCONDITIONALLY
 *
 *     modeBits &= 0xffbe;                       -- clears 0x0001 and 0x0040
 *     modeBits |= pClass->modeBits & 0x1000;    -- restores 0x1000 only if the class has it
 *     ... four instructions later ...
 *     modeBits |= 0x1000;                       -- sets it regardless
 *
 * The middle line cannot change the final value. It is dead, it costs a load and an and,
 * and it must be reproduced. Note also that `0xffbe` does not clear 0x1000 in the first
 * place, so the "restore" was never restoring anything.
 *
 * ## Collision damage is set to 0xff, not zero
 *
 * `collDamage = 0xff` alongside `collData = pClass->collision` -- so the dormant pickup
 * keeps a collision volume and is marked maximally damaging rather than being made inert.
 * Presumably the state change is what stops it responding.
 */
void weaponPickupDeleteOrDeactivateMoby_Metropolis(void *moby, void *unused0,
                                                   void *unused1)
{
    unsigned char *m = (unsigned char *)moby;
    unsigned char *pvar;
    unsigned char *cls;
    unsigned short bits;

    if (m == 0) {
        return;
    }
    if (m[MOBY_STATE] == STATE_DELETED || m[MOBY_STATE] == STATE_INACTIVE) {
        return;
    }

    pvar = *(unsigned char **)(m + MOBY_PVAR);
    mobySetStateAndRememberPrevious_Metropolis(m, 1, -1);

    bits = *(unsigned short *)(m + MOBY_MODE_BITS) & 0xFFBE;
    *(unsigned short *)(m + MOBY_MODE_BITS) = bits;
    cls = *(unsigned char **)(m + MOBY_PCLASS);
    *(unsigned short *)(m + MOBY_MODE_BITS) =
        bits | (*(unsigned short *)(cls + CLASS_MODE_BITS) & 0x1000);

    m[MOBY_COLL_DAMAGE] = 0xFF;
    *(void **)(m + MOBY_COLL_DATA) = *(void **)(cls + CLASS_COLLISION);

    weaponPickupDeleteLinkedHeldMoby_Metropolis(m);

    *(int *)(pvar + PVAR_SCALE) = 0x3F800000;   /* 1.0f, stored as a word */
    *(unsigned short *)(m + MOBY_MODE_BITS) |= 0x1000;

    if (weaponPickupIsOClass1af2_Metropolis(m)) {
        weaponPickupEnsureLinkedHeldVisual_Metropolis(m);
    }
}

/* weaponPickupArmDelayedRespawn  50 instructions
 * contract : (void *moby, void *unused0, void *unused1) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE STATE IS TESTED AGAINST THE SAME TWO CONSTANTS TWICE
 *
 *     lbu  $2, 32($16)
 *     beq  $2, 0xfe -> out
 *     beql $2, 0xfd -> out
 *     beq  $2, 0xfe -> out          <-- provably dead
 *     beql $2, 0xfd -> out          <-- provably dead
 *
 * One load, four comparisons, two of them unreachable. The second pair earns its keep by
 * carrying useful work in its delay slots (`lw $17, 104($16)` and the epilogue's restore),
 * which is presumably why the compiler did not fold them. They must be emitted.
 *
 * ## The armed flag is written from a delay slot, before the call that follows it
 *
 * `sw $2, 132($17)` sits in the delay slot of the `jal` to `weaponPickupIsOClass1af2`, so
 * `pvar->+0x84 = 1` lands before the predicate runs, not after.
 *
 * ## The respawn delay is 30 frames or 30000, and the units are not the same
 *
 * State 0 gets `0x1e`; anything else gets `30000` *and* is deactivated first. A pickup that
 * is already idle re-arms in half a second; one that is still active is torn down and put
 * on what is effectively an indefinite timer.
 */
void weaponPickupArmDelayedRespawn_Metropolis(void *moby, void *unused0, void *unused1)
{
    unsigned char *m = (unsigned char *)moby;
    unsigned char *pvar;
    unsigned char state;

    if (m == 0) {
        return;
    }
    state = m[MOBY_STATE];
    if (state == STATE_DELETED || state == STATE_INACTIVE) {
        return;
    }
    pvar = *(unsigned char **)(m + MOBY_PVAR);
    if (state == STATE_DELETED || state == STATE_INACTIVE) {
        return;
    }
    if (!weaponPickupIsEnabledForGameMode_Metropolis(m)) {
        return;
    }

    *(int *)(pvar + PVAR_ARMED) = 1;
    if (weaponPickupIsOClass1af2_Metropolis(m)) {
        weaponPickupEnsureLinkedHeldVisual_Metropolis(m);
    }

    if (m[MOBY_STATE] == 0) {
        *(int *)(pvar + PVAR_RESPAWN) = 30;
    } else {
        *(int *)(pvar + PVAR_RESPAWN) = 30000;
        weaponPickupDeleteOrDeactivateMoby_Metropolis(m, unused0, unused1);
    }
}
