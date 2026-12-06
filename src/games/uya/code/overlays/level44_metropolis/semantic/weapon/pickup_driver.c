/* Weapon-pickup state driver, init-event authoring and guber event handler
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int a, int priority);
extern void guberEventWriteBytes_Metropolis(void *event, const void *src, int bytes);
extern void guberEventReadBytes_Metropolis(void *event, void *dst, int bytes);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
extern void *vaFindPlayerByHandle_Metropolis(int handle);
extern void *vaMobyGetDamageFunc_Metropolis(void *moby, int mask, int flags);
extern void *vaGetFilteredDamagerGuberObject_Metropolis(void *moby);
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int prev);
extern void soundStopHandlesForOwner_Metropolis(void *moby, int channel);
extern void soundPlayExtraGlobalDefinition_Metropolis(int id, int a, void *moby, int b);
extern int randomNext_Metropolis(void);                     /* 0x19d650 */

extern int weaponAvailabilityCountEnabled_Metropolis(void);
extern int weaponAvailabilityIsWeaponEnabled_Metropolis(int weaponId);
extern int weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(int weaponId);
extern int weaponAvailabilityMapBitIndexToWeaponId_Metropolis(int bitIndex);
extern int weaponPickupIsRandomWeaponPickupOClass_Metropolis(void *moby);
extern int weaponPickupHasFixedWeaponId_Metropolis(void *moby);
extern int weaponPickupIsOClass1b0b_Metropolis(void *moby);
extern int weaponPickupIsOClass1af2_Metropolis(void *moby);
extern void weaponPickupEnsureLinkedHeldVisual_Metropolis(void *moby);
extern void weaponPickupDeleteLinkedHeldMoby_Metropolis(void *moby);
extern void weaponPickupDeleteOrDeactivateMoby_Metropolis(void *moby, void *a, void *b);
extern void weaponPickupTryGrantOrConsumeForPlayer_Metropolis(void *moby, void *player);
extern void weaponPickupPlayHitFeedback_Metropolis(void *moby, int a, void *damage);
extern int weaponPickupPlayerCanTake_Metropolis(void *player, void *moby);
extern int weaponPickupHasQueuedInitEvent_Metropolis(void *moby);
extern int weaponPickupHasQueuedCleanupEvent_Metropolis(void *moby);
extern void *weaponPickupQueueCleanupEvent_Metropolis(void *moby);
extern void weaponPickupQueuePlayerTakeEvent_Metropolis(void *moby, int uid);

extern unsigned char *vaPlayerStructArray_Metropolis[8];
extern unsigned char *g_matchSetup;    /* *(void **)0x2417c0 */
extern int g_matchClockLimit;          /* 0x1a5f78 */

#define MOBY_POSITION    0x0010
#define MOBY_STATE       0x0020
#define MOBY_COLL_DAMAGE 0x0032
#define MOBY_MODE_BITS   0x0034
#define MOBY_PVAR        0x0068
#define MOBY_COLL_DATA   0x0090

#define PVAR_HELD_MOBY     0x0078
#define PVAR_SCALE         0x0030
#define PVAR_RANDOM_ID     0x0080
#define PVAR_LAST_TICK     0x0088
#define PVAR_RESPAWN_ON    0x0084
#define PVAR_RESPAWN_DELAY 0x0070

#define SETUP_WEAPON_MASK  0x199
#define P_POSITION         0x00A0
#define P_UID              0x0000
#define P_ACTIVE           0x0004

#define PLAYER_SLOTS 8

#define DAMAGE_KIND      0x0024
#define DAMAGE_SOURCE    0x0020
#define DAMAGE_MAGNITUDE 0x002C

/* weaponPickupQueueInitEvent  110 instructions
 * contract : (unsigned char *moby, unsigned char *nearPlayer) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the random-bit walk is reconstructed as a clean loop; the emitted form is a
 *            three-label goto tangle with two entry points into the same `while`, and the
 *            order of its `bitIndex++` increments relative to the mask test is preserved
 *            here but the branch layout is not
 *
 * Publishes the pickup's init event, choosing its priority from how crowded the area is and
 * -- for random pickups -- rolling the weapon it will contain.
 *
 * ## PRIORITY 0 ONLY WHEN THE TRIGGERING PLAYER IS CLOSE AND ALONE
 *
 * The event gets priority 0 if `nearPlayer` is within 2.0 units of the pickup (squared
 * distance under 4.0) **and** no other live player is within about 4.47 units of them
 * (squared under 20.0). Every other case -- no near player, too far, or company -- gets
 * 0xfa, the same priority every other event in this family uses.
 *
 * So priority 0 is the exception, not the rule, and it means "one player, uncontested".
 *
 * ## The default priority is reached by falling off the end of the scan
 *
 * `iVar4 = 0` is assigned in the loop *header*, re-executed every iteration, and the 0xfa
 * assignment is a separate label the loop jumps into on a hit. A loop whose result is
 * carried by which exit it takes.
 *
 * ## Weapon 1's bit is excluded from the roll by decrementing the count, not by masking
 *
 * `count = weaponAvailabilityCountEnabled(); if (isEnabled(1)) count--;` then
 * `roll = random() % count` -- but only when `count > 1`. With one or fewer candidates the
 * roll is skipped and index 0 is used. The walk then skips weapon 1's bit index explicitly.
 * Two different mechanisms excluding the same weapon.
 *
 * ## The chosen weapon ships as a single byte
 *
 * `guberEventWriteBytes(event, buf, 1)` -- so the wire carries a weapon id, not a bit index,
 * and the reader in `weaponPickupHandleGuberEvent` stores it straight into the pvar.
 */
void weaponPickupQueueInitEvent_Metropolis(unsigned char *moby, unsigned char *nearPlayer)
{
    unsigned char payload[16];
    void *event;
    unsigned char *other;
    int priority = 0xFA;
    int i;

    if (nearPlayer != 0
        && vecDistanceSquared_Metropolis((const float *)(nearPlayer + P_POSITION),
                                         (const float *)(moby + MOBY_POSITION)) < 4.0f) {
        priority = 0;
        for (i = 0; i < PLAYER_SLOTS; i++) {
            other = vaPlayerStructArray_Metropolis[i];
            if (other != 0 && other != nearPlayer
                && vecDistanceSquared_Metropolis(
                       (const float *)(nearPlayer + P_POSITION),
                       (const float *)(other + P_POSITION)) < 20.0f) {
                priority = 0xFA;
                break;
            }
        }
    }

    event = guberEventCreateForMoby_Metropolis(moby, 0, 0, priority);

    if (weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby)) {
        unsigned int mask = g_matchSetup[SETUP_WEAPON_MASK];
        unsigned int excluded = weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(1);
        unsigned int bitIndex;
        int count;
        int roll = 0;

        count = weaponAvailabilityCountEnabled_Metropolis();
        if (weaponAvailabilityIsWeaponEnabled_Metropolis(1)) {
            count--;
        }
        if (count > 1) {
            roll = randomNext_Metropolis() % count;
        }

        for (bitIndex = 0; (int)bitIndex < 8; bitIndex++) {
            if (bitIndex == excluded) {
                continue;
            }
            if ((((int)mask >> (bitIndex & 0x1F)) & 1) == 0) {
                continue;
            }
            if (roll == 0) {
                break;
            }
            roll--;
        }

        payload[0] = (unsigned char)
            weaponAvailabilityMapBitIndexToWeaponId_Metropolis((int)bitIndex);
        guberEventWriteBytes_Metropolis(event, payload, 1);
    }
}

/* weaponPickupHandleGuberEvent  123 instructions
 * contract : (unsigned char *moby, unsigned char *event) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Dispatches the three pickup events off the low nibble of the event header.
 *
 * ## THE READ DESTINATION IS COMPUTED WITH `ori`, NOT `addiu`
 *
 * `guberEventReadBytes(event, (void *)((uint)&buf | 4), 4)` -- `buf + 4` expressed as
 * `buf | 4`, valid only because the stack slot is 8-byte aligned. The same idiom recorded in
 * the player cluster. It must be emitted as an `ori`.
 *
 * ## `state - 4 < 2` and `state - 1 < 2` are unsigned range tests
 *
 * Two-state windows written as a subtract-and-compare rather than two equality tests. The
 * take path accepts states 4 and 5; the init path accepts 1 and 2.
 *
 * ## The mode-bit update is hoisted above the branch that does not change it
 *
 * `uVar2 = moby->modeBits` is read on *both* arms of the grant `if` and the value is used
 * after it. The grant call can change `modeBits`, which is why the read is duplicated inside
 * rather than done once before -- collapsing it would read a stale value on one path.
 *
 * ## Init handles states 1 and 2 differently, and only state 2 tears down
 *
 * State 1 plays hit feedback and stays. State 2 clears collision, sets `0x41`, stops sounds
 * and drops to state 4. Both then read the random weapon id and both may create the linked
 * visual -- so the shared tail runs regardless of which arm ran.
 *
 * ## The cleanup arm passes -1 as the second argument
 *
 * `weaponPickupDeleteOrDeactivateMoby(moby, (void *)0xffffffff, 0)` -- that parameter is
 * unused by the callee (it is a function-table signature), so the -1 is arbitrary and must
 * still be emitted.
 */
void weaponPickupHandleGuberEvent_Metropolis(unsigned char *moby, unsigned char *event)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char buf[4];
    int handle;
    unsigned short bits;
    unsigned int kind = *(unsigned int *)event & 0xF;
    void *player;

    if (kind == 1) {
        guberEventReadBytes_Metropolis(event, (void *)((unsigned int)buf | 4), 4);
        handle = *(int *)((unsigned int)buf | 4);
        player = vaFindPlayerByHandle_Metropolis(handle);

        if ((unsigned int)(moby[MOBY_STATE] - 4) < 2) {
            weaponPickupTryGrantOrConsumeForPlayer_Metropolis(moby, player);
            bits = *(unsigned short *)(moby + MOBY_MODE_BITS);
        } else {
            bits = *(unsigned short *)(moby + MOBY_MODE_BITS);
        }
        *(void **)(moby + MOBY_COLL_DATA) = 0;
        *(unsigned short *)(moby + MOBY_MODE_BITS) = (bits & 0xEFFF) | 0x41;
        soundStopHandlesForOwner_Metropolis(moby, 1);
        weaponPickupDeleteLinkedHeldMoby_Metropolis(moby);
        *(int *)(pvar + PVAR_LAST_TICK) = g_matchClockLimit;
        mobySetStateAndRememberPrevious_Metropolis(moby, 6, -1);
        return;
    }

    if (kind == 0) {
        if ((unsigned int)(moby[MOBY_STATE] - 1) >= 2) {
            return;
        }
        *(int *)(pvar + PVAR_SCALE) = 0;
        bits = *(unsigned short *)(moby + MOBY_MODE_BITS) & 0xEFFF;
        *(unsigned short *)(moby + MOBY_MODE_BITS) = bits;

        if (moby[MOBY_STATE] == 1) {
            weaponPickupPlayHitFeedback_Metropolis(moby, 0, 0);
        } else {
            *(void **)(moby + MOBY_COLL_DATA) = 0;
            *(unsigned short *)(moby + MOBY_MODE_BITS) = bits | 0x41;
            soundStopHandlesForOwner_Metropolis(moby, 1);
            mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
        }

        if (weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby)) {
            guberEventReadBytes_Metropolis(event, buf, 1);
            *(int *)(pvar + PVAR_RANDOM_ID) = buf[0];
        }
        if (weaponPickupHasFixedWeaponId_Metropolis(moby)
            || weaponPickupIsOClass1b0b_Metropolis(moby)
            || weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby)) {
            weaponPickupEnsureLinkedHeldVisual_Metropolis(moby);
        }
        return;
    }

    if (kind == 2) {
        weaponPickupDeleteOrDeactivateMoby_Metropolis(moby, (void *)0xFFFFFFFF, 0);
        soundPlayExtraGlobalDefinition_Metropolis(0x15, 0, moby, 0);
        if (weaponPickupIsOClass1af2_Metropolis(moby)) {
            weaponPickupEnsureLinkedHeldVisual_Metropolis(moby);
        }
    }
}

/* weaponPickupDamageOrProximityCallback  127 instructions
 * contract : (unsigned char *moby, int masterMode) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `masterMode` is accepted and never read -- unlike its reward-family namesake,
 *            which switches on it. The parameter exists for the shared function-table slot
 *
 * The pickup's per-frame driver.
 *
 * ## THE DAMAGE FILTER ASSIGNS THE SAME REGISTER THREE TIMES
 *
 *     iVar5 = iVar2;
 *     if (iVar2 != 0 && (iVar5 = 0, damage->kind != 0x2000000)) iVar5 = iVar2;
 *
 * A null check and a kind check that between them reduce to "keep the damage record unless
 * its kind is `0x2000000`". The intermediate `iVar5 = 0` inside the condition is a real
 * store to a register that is then overwritten on one path -- emitted, dead on that path.
 *
 * ## Collision damage is stamped to 0xff every frame, before the switch
 *
 * The same `0xff` that `weaponPickupDeleteOrDeactivateMoby` writes when parking the pickup.
 * Writing it unconditionally here means the parked value is re-established each frame rather
 * than persisting from the teardown.
 *
 * ## The init path defaults to "queue it" and only an inactive damager cancels
 *
 * `bVar1 = true` up front; it is cleared only when the damage source resolves to a guber
 * object whose `active` flag is zero. A null source or an unresolvable one still queues,
 * with a null player -- which is exactly the case `weaponPickupQueueInitEvent` handles by
 * falling to priority 0xfa.
 *
 * ## The take scan returns on the first eligible player, in slot order
 *
 * Same shape as the reward family's: eight slots, squared radius 4.0, no nearest-player
 * selection. Two families independently doing first-match-wins.
 *
 * ## The respawn arm is four sequential early returns, not one compound test
 *
 * Enabled, delay positive, elapsed past the delay, no cleanup already queued -- each its own
 * branch to the epilogue. It also falls through to the switch default rather than breaking.
 */
void weaponPickupDamageOrProximityCallback_Metropolis(unsigned char *moby, int masterMode)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *damage;
    unsigned char *kept;
    unsigned char *player;
    unsigned char *guberObj;
    int queue;
    int i;

    damage = (unsigned char *)vaMobyGetDamageFunc_Metropolis(moby, 0x0B030001, 0);
    kept = damage;
    if (damage != 0) {
        kept = 0;
        if (*(int *)(damage + DAMAGE_KIND) != 0x2000000) {
            kept = damage;
        }
    }
    moby[MOBY_COLL_DAMAGE] = 0xFF;

    switch (moby[MOBY_STATE]) {
    case 1:
        if (kept != 0
            && *(float *)(kept + DAMAGE_MAGNITUDE) > 0.0f
            && !weaponPickupHasQueuedInitEvent_Metropolis(moby)) {

            queue = 1;
            weaponPickupPlayHitFeedback_Metropolis(moby, 0, kept);
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);

            guberObj = 0;
            if (*(void **)(kept + DAMAGE_SOURCE) != 0) {
                guberObj = (unsigned char *)vaGetFilteredDamagerGuberObject_Metropolis(
                    *(void **)(kept + DAMAGE_SOURCE));
                if (guberObj != 0 && *(int *)(guberObj + P_ACTIVE) == 0) {
                    queue = 0;
                }
            }
            if (queue) {
                weaponPickupQueueInitEvent_Metropolis(moby, guberObj);
            }
        }
        break;

    case 4:
    case 5:
        for (i = 0; i < PLAYER_SLOTS; i++) {
            player = vaPlayerStructArray_Metropolis[i];
            if (player != 0
                && vecDistanceSquared_Metropolis(
                       (const float *)(player + P_POSITION),
                       (const float *)(moby + MOBY_POSITION)) < 4.0f
                && weaponPickupPlayerCanTake_Metropolis(player, moby)) {
                weaponPickupQueuePlayerTakeEvent_Metropolis(moby,
                                                            *(int *)(player + P_UID));
                return;
            }
        }
        break;

    case 6:
        if (*(int *)(pvar + PVAR_RESPAWN_ON) == 0) {
            return;
        }
        if (*(int *)(pvar + PVAR_RESPAWN_DELAY) < 1) {
            return;
        }
        if (g_matchClockLimit - *(int *)(pvar + PVAR_LAST_TICK)
            <= *(int *)(pvar + PVAR_RESPAWN_DELAY)) {
            return;
        }
        if (weaponPickupHasQueuedCleanupEvent_Metropolis(moby)) {
            return;
        }
        weaponPickupQueueCleanupEvent_Metropolis(moby);
        break;

    default:
        break;
    }
}
