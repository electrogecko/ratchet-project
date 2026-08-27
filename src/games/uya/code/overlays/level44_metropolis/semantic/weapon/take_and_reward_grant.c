/* Pickup take eligibility and the reward guber handler that grants weapons
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void guberEventReadBytes_Metropolis(void *event, void *dst, int bytes);
extern void *vaFindPlayerByHandle_Metropolis(int handle);
extern void vaSoundPlayByOClassFunc_Metropolis(int a, int b, void *moby, int oClass);
extern void vaGiveWeaponFunc_Metropolis(void *playerField, int weaponId, int flags);
extern void vaGiveWeaponUpgradeFunc_Metropolis(void *playerField, int weaponId);
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int prev);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *m, float *euler);
extern void weaponRewardBuildFacingVector_Metropolis(float *basisOut, const float *forward);
extern int playerHasWeaponUpgradeBit_Metropolis(void *player, int weaponId);
extern int playerStateEventBitIsSet_Metropolis(void *player, int bit);
extern void playerQueueStateEventNotification_Metropolis(void *player, int bit);
extern void uiShowPopupMessage_Metropolis(int id, int a, unsigned int localIndex);
extern void uiShowPlayerStatusPickupStrip_Metropolis(void *strip, unsigned int localIndex);
extern int weaponPickupHasQueuedPlayerTakeEvent_Metropolis(void *moby);
extern int weaponPickupHasFixedWeaponId_Metropolis(void *moby);
extern int weaponPickupIsRandomWeaponPickupOClass_Metropolis(void *moby);
extern int weaponPickupIsOClass1af2_Metropolis(void *moby);
extern int weaponPickupIsOClass1b0b_Metropolis(void *moby);

extern unsigned char vaPlayerObfuscateAddr_Metropolis[];       /* store A body, 0x3b6fe1 */
extern unsigned char vaPlayerObfuscateWeaponAddr_Metropolis[]; /* store B body, 0x3a1201 */
extern unsigned char g_obfStoreB[];                            /* 0x3a1200 */
extern unsigned int vaGSFrame_Metropolis;                      /* 0x248048 */
extern unsigned char g_weaponTable[];                          /* 0x3ba090 */
extern int *guberMobyRoot_Metropolis;
extern int g_rewardGrantCount;                                 /* 0x247990 */
extern int g_rewardStatusStrip[16];                            /* 0x249900 */

#define MOBY_POSITION  0x0010
#define MOBY_ROTATION  0x0040
#define MOBY_PVAR      0x0068
#define MOBY_RMTX      0x0070

#define PVAR_WEAPON_MASK  0x0008
#define PVAR_UPGRADE_MASK 0x000A
#define PVAR_CLAIMANT     0x0004

#define ROW_AMMO_CAP      0x1E   /* the short the override table tunes */
#define ROW_UPGRADE_ROW   0x21

#define P_UID          0x0000
#define P_ACTIVE       0x0004
#define P_LOCAL_INDEX  0x0008
#define P_MARKER_A     0x19E4
#define P_MARKER_B     0x19E6
#define P_HELD_WEAPONS 0x1A40
#define P_HELD_UPGRADE 0x1A41
#define P_AMMO_SEEDS   0x1A52   /* one marker per weapon; corrected batch 95 */
#define P_MAX_HEALTH   0x2456   /* FLOAT -- full health */
#define P_HEALTH       0x2476   /* FLOAT -- player health; see va/hurt_and_respawn.c */
#define P_LINK         0x2530
#define LINK_MOUNTED   0x027B

#define STORE_B_STRIDE  209
#define STORE_B_MODULUS 418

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
        buf[i] = vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * 255 + marker];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static float decodeA5f(const unsigned char *field)
{
    unsigned int bits = decodeA5(field);
    return *(float *)&bits;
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
        buf[i] = vaPlayerObfuscateWeaponAddr_Metropolis[((row + step) & 7) * STORE_B_STRIDE
                                                        + marker];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return (unsigned short)(hi / (((value ^ hi) << 16) + 1));
}

static void encodeB3Div(unsigned char *field, unsigned short value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreB[0];
    } else {
        unsigned char old = *field;

        *field = vaPlayerObfuscateWeaponAddr_Metropolis[0];
        vaPlayerObfuscateWeaponAddr_Metropolis[0] = old;
    }
    marker = *field;
    key = *(unsigned int *)&g_obfStoreB[
        ((address * vaGSFrame_Metropolis) % STORE_B_MODULUS) * 4];
    *(unsigned int *)&buf[4] = (((unsigned int)value << 16) | value) ^ key;
    *(unsigned int *)&buf[0] = address ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        vaPlayerObfuscateWeaponAddr_Metropolis[((row + step) & 7) * STORE_B_STRIDE
                                               + marker] = buf[i];
    }
}

/* weaponPickupPlayerCanTake  232 instructions
 * contract : (unsigned char *p, unsigned char *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## `+0x2476` IS GENUINELY A FLOAT, AND THIS PROVES IT
 *
 * The marker inventory has carried `+0x2476 (FLOAT)` since before the player cluster closed.
 * Here the decoded value is compared with `c.lt.s` against `0.0` and then against another
 * decoded field -- FP compares, not integer ones. So the obfuscation scheme really is
 * type-agnostic in both directions: the same gather/xor produces an integer for `+0x19e4`
 * and a float for `+0x2476`, decided entirely by the consumer.
 *
 * Ghidra renders the integer comparisons as float literals for the same reason --
 * `2.8026e-44` is `0x14` and `6.86636e-44` is `0x31`. Those are the state constants, not
 * floats.
 *
 * ## THE MOUNTED PREDICATE, FOR THE THIRD TIME
 *
 * `+0x2530 != 0 && link[+0x27b] != 0 && decodeA5(+0x19e4) == 0x31` again, after
 * `playerUpdateLocalFrame` and `weaponRewardPlayerCanClaim`. Three call sites in two
 * clusters. It is a real shared predicate that was never factored into a function.
 *
 * ## Four oclass families, three of which are unconditional yes
 *
 * Fixed-weapon, random-weapon and `0x1b0b` pickups are takeable outright once **health is
 * positive** -- i.e. the player is alive. Only `0x1af2` compares two decoded floats,
 * `health < maxHealth`, so it is a **health pickup**: takeable only when hurt.
 *
 * (`+0x2476` is identified as health in `va/hurt_and_respawn.c`. An earlier pass called it a
 * "take budget" and `+0x2456` "points last kill" -- Ghidra's name. The reconstruction was
 * right; the reading was opaque.)
 *
 * ## The last decode elides its intermediate store
 *
 * Every other gather here writes `uStack_40 ^= address` and then reads it back. The final
 * one folds both xors into one expression without the store. Same arithmetic, one fewer
 * instruction, and it reuses the scratch the previous decode left behind.
 */
int weaponPickupPlayerCanTake_Metropolis(unsigned char *p, unsigned char *moby)
{
    unsigned char *link;
    float health;
    int mounted;

    if (weaponPickupHasQueuedPlayerTakeEvent_Metropolis(moby)) {
        return 0;
    }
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

    health = decodeA5f(p + P_HEALTH);
    if (!(health > 0.0f)) {
        return 0;
    }

    if (weaponPickupHasFixedWeaponId_Metropolis(moby)) {
        return 1;
    }
    if (weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby)) {
        return 1;
    }
    if (weaponPickupIsOClass1af2_Metropolis(moby)) {
        return decodeA5f(p + P_HEALTH) < decodeA5f(p + P_MAX_HEALTH);
    }
    if (weaponPickupIsOClass1b0b_Metropolis(moby)) {
        return 1;
    }
    return 0;
}

/* weaponRewardHandleGuberEvent  470 instructions
 * contract : (unsigned char *moby, unsigned char *event) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the sixteen-bit grant loop has three arms whose decodes of `+0x1a40` are
 *            textually identical but sit at different points in the branch tree; they are
 *            written out separately here because the emitted code repeats each gather
 *
 * ## THIS IS THE PRODUCER FOR THE GUARDED AMMO FIELD
 *
 * When a player already owns a weapon whose bit is set, the handler looks the ammo capacity
 * up from the weapon table and writes it into `player->+0x1a42 + weaponId` through the
 * store-B writer. That is the field `playerTryConsumeGuardedWeaponAmmo` (batch 37) reads.
 * Producer and consumer now both accounted for.
 *
 * ## AND IT SETTLES WHAT THE OVERRIDE TABLE'S SHORT STAT IS
 *
 * The capacity comes from `*(short *)(0x3ba0ae + row * 128)` -- offset `0x1e` into the
 * weapon row. That is exactly the field `weaponClassOverrideApplyShortDelta` (batch 62)
 * tunes. **The checksum-gated short override is ammo capacity**, which is why it is the one
 * with no floor on its tolerance: capacities are small integers.
 *
 * The upgrade redirect is the same `row + 0x21` byte the `weaponRow` helper uses.
 *
 * ## The root-targeted event is a different message with the same kind number
 *
 * `event->targetObjectUid == *guberMobyRoot` selects a spawn payload -- position, direction,
 * then the two masks -- while kind 0 aimed at the moby itself is a *claim*. Same nibble, two
 * meanings, disambiguated only by the target. Reading the kind without checking the target
 * mis-parses the spawn packet as a claim.
 *
 * ## The spawn path reads twelve bytes twice and pads the fourth component itself
 *
 * Two `guberEventReadBytes(..., 0xc)` calls rather than one of 24. The position's `w` is
 * then written as 0.0 and the direction's as 0 -- the wire carries three floats each and the
 * fourth lane is local.
 *
 * ## The grant loop covers sixteen bits but the masks are halfwords
 *
 * `uVar9 < 0x10` with `1 << (bit & 0x1f)` against `unsigned short` fields. Bits 0..15 are
 * all the masks can hold, so the bound is exact rather than generous -- but the shift is
 * written for a 32-bit value.
 *
 * ## The status strip is a global, cleared per slot inside the loop
 *
 * `0x249900` is zeroed one word at a time as the loop visits each bit, then handed to the UI
 * whole. Not cleared up front -- so a shorter loop would leave stale entries.
 */
void weaponRewardHandleGuberEvent_Metropolis(unsigned char *moby, unsigned char *event)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *player;
    unsigned char *heldField;
    unsigned char *seed;
    float position[4];
    float direction[4];
    int payload[4];
    int nextState;
    unsigned int bit;
    unsigned short held;
    short capacity;
    int row;

    if (event != 0 && *(int *)(event + 4) == *guberMobyRoot_Metropolis) {
        if ((*(unsigned int *)event & 0xF) != 0) {
            return;
        }
        guberEventReadBytes_Metropolis(event, position, 0xC);
        guberEventReadBytes_Metropolis(event, direction, 0xC);

        *(float *)(moby + MOBY_POSITION) = position[0];
        *(float *)(moby + MOBY_POSITION + 4) = position[1];
        *(float *)(moby + MOBY_POSITION + 12) = 0.0f;
        *(float *)(moby + MOBY_POSITION + 8) = position[2];
        direction[3] = 0.0f;

        weaponRewardBuildFacingVector_Metropolis((float *)(moby + MOBY_RMTX), direction);
        matrixExtractEulerLikeRotation_Metropolis((const float *)(moby + MOBY_RMTX),
                                                  (float *)(moby + MOBY_ROTATION));
        guberEventReadBytes_Metropolis(event, pvar + PVAR_WEAPON_MASK, 2);
        guberEventReadBytes_Metropolis(event, pvar + PVAR_UPGRADE_MASK, 2);
        return;
    }

    switch (*(unsigned int *)event & 0xF) {
    case 1:
        guberEventReadBytes_Metropolis(event, pvar + PVAR_WEAPON_MASK, 2);
        guberEventReadBytes_Metropolis(event, pvar + PVAR_UPGRADE_MASK, 2);
        nextState = 5;
        break;

    case 2:
        mobySetStateAndRememberPrevious_Metropolis(moby, 5, -1);
        return;

    case 0:
        guberEventReadBytes_Metropolis(event, payload, 4);
        player = (unsigned char *)vaFindPlayerByHandle_Metropolis(payload[0]);
        if (player != 0 && *(int *)(player + P_ACTIVE) != 0) {
            vaSoundPlayByOClassFunc_Metropolis(0, 0, moby, 0x1AFC);
        }
        *(int *)(pvar + PVAR_CLAIMANT) = payload[0];
        g_rewardGrantCount = 0;

        for (bit = 0; (int)bit < 0x10; bit++) {
            g_rewardStatusStrip[bit] = 0;
            heldField = player + P_HELD_WEAPONS;

            if ((((int)*(unsigned short *)(pvar + PVAR_UPGRADE_MASK) >> (bit & 0x1F)) & 1)
                != 0) {
                held = decodeB3Div(heldField);
                if ((((int)(short)held >> (bit & 0x1F)) & 1) == 0) {
                    vaGiveWeaponFunc_Metropolis(heldField, (int)bit, 0);
                    *(unsigned short *)(pvar + PVAR_WEAPON_MASK) &=
                        (unsigned short)~(1 << (bit & 0x1F));
                }
                *(unsigned short *)(pvar + PVAR_UPGRADE_MASK) &=
                    (unsigned short)~(1 << (bit & 0x1F));

                held = decodeB3Div(player + P_HELD_UPGRADE);
                if ((((int)(short)held >> (bit & 0x1F)) & 1) == 0) {
                    g_rewardGrantCount++;
                    g_rewardStatusStrip[bit] = 2;
                    vaGiveWeaponUpgradeFunc_Metropolis(heldField, (int)bit);
                }
                continue;
            }

            if ((((int)*(unsigned short *)(pvar + PVAR_WEAPON_MASK) >> (bit & 0x1F)) & 1)
                == 0) {
                continue;
            }

            held = decodeB3Div(heldField);
            if ((((int)(short)held >> (bit & 0x1F)) & 1) == 0) {
                g_rewardGrantCount++;
                g_rewardStatusStrip[bit] = 1;
                vaGiveWeaponFunc_Metropolis(heldField, (int)bit, 0);
                *(unsigned short *)(pvar + PVAR_WEAPON_MASK) &=
                    (unsigned short)~(1 << (bit & 0x1F));
                continue;
            }

            if ((((int)*(unsigned short *)(pvar + PVAR_WEAPON_MASK) >> (bit & 0x1F)) & 1)
                == 0) {
                continue;
            }
            held = decodeB3Div(heldField);
            if ((((int)(short)held >> (bit & 0x1F)) & 1) == 0) {
                continue;
            }

            row = (int)bit;
            if (playerHasWeaponUpgradeBit_Metropolis(player, (int)bit)) {
                row = *(signed char *)&g_weaponTable[bit * 128 + ROW_UPGRADE_ROW];
            }
            capacity = *(short *)&g_weaponTable[row * 128 + ROW_AMMO_CAP];
            if (capacity != 0) {
                seed = player + P_AMMO_SEEDS + bit;
                encodeB3Div(seed, (unsigned short)capacity);
            }
        }

        if (*(int *)(player + P_ACTIVE) != 0) {
            uiShowPopupMessage_Metropolis(0xD2C, -1,
                                          (unsigned int)player[P_LOCAL_INDEX]);
            if (!playerStateEventBitIsSet_Metropolis(player, 0x23)) {
                playerQueueStateEventNotification_Metropolis(player, 0x23);
            }
            uiShowPlayerStatusPickupStrip_Metropolis(g_rewardStatusStrip,
                                                     (unsigned int)player[P_LOCAL_INDEX]);
        }
        nextState = 3;
        break;

    default:
        return;
    }

    mobySetStateAndRememberPrevious_Metropolis(moby, nextState, -1);
}
