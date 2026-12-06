/* Granting or consuming a weapon pickup for a player (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern int vaSoundPlayByOClassFunc_Metropolis(int a, int b, void *moby, int oClass);
extern int soundMarkHandleFlag40_Metropolis(int handle, const void *payload);
extern void vaGiveWeaponFunc_Metropolis(void *playerField, int weaponId, int flags);
extern int playerHasWeaponUpgradeBit_Metropolis(void *player, int weaponId);
extern int playerStateEventBitIsSet_Metropolis(void *player, int bit);
extern void playerQueueStateEventNotification_Metropolis(void *player, int bit);
extern void uiShowPopupMessage_Metropolis(int id, int a, unsigned int localIndex);
extern void weaponPickup1af3AttachToPlayer_Metropolis(void *visual, void *player);
extern int weaponPickupHasFixedWeaponId_Metropolis(void *moby);
extern int weaponPickupIsRandomWeaponPickupOClass_Metropolis(void *moby);
extern int weaponPickupIsOClass1af2_Metropolis(void *moby);
extern int weaponPickupIsOClass1b0b_Metropolis(void *moby);

extern unsigned char g_obfStoreA[];                            /* 0x3b6fe0 */
extern unsigned char vaPlayerObfuscateAddr_Metropolis[];       /* store A body, 0x3b6fe1 */
extern unsigned char g_obfStoreB[];                            /* 0x3a1200 */
extern unsigned char vaPlayerObfuscateWeaponAddr_Metropolis[]; /* store B body, 0x3a1201 */
extern unsigned int vaGSFrame_Metropolis;                      /* 0x248048 */
extern unsigned char vaWeaponsPvar_Metropolis[];               /* 0x3ba090, 128-byte rows */
extern unsigned int g_localUidNibble;                          /* 0x1a5e58 */

#define MOBY_PVAR      0x0068
#define PVAR_HELD_MOBY 0x0078
#define PVAR_FIXED_ID  0x007C
#define PVAR_RANDOM_ID 0x0080

#define ROW_NAME_STRING 0x00
#define ROW_AMMO_CAP    0x1E
#define ROW_UPGRADE_ROW 0x21

#define P_UID          0x0000
#define P_ACTIVE       0x0004
#define P_LOCAL_INDEX  0x0008
#define P_MARKER_B     0x19E6
#define P_HELD_WEAPONS 0x1A40
#define P_AMMO_SEEDS   0x1A52   /* corrected batch 95 */
#define P_HUD_TIMER    0x2514
#define P_MAX_HEALTH   0x2456   /* FLOAT -- full health */
#define P_HEALTH       0x2476   /* FLOAT -- player health, store A step 5 */

#define STORE_A_STRIDE  255
#define STORE_A_MODULUS 510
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
        buf[i] = vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * STORE_A_STRIDE
                                                  + marker];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

/* Step 5: the value is stored PLAIN -- no halfword duplication. */
static void encodeA5(unsigned char *field, unsigned int value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreA[0];
    } else {
        unsigned char old = *field;

        *field = vaPlayerObfuscateAddr_Metropolis[0];
        vaPlayerObfuscateAddr_Metropolis[0] = old;
    }
    marker = *field;
    key = *(unsigned int *)&g_obfStoreA[
        ((address * vaGSFrame_Metropolis) % STORE_A_MODULUS) * 4];
    *(unsigned int *)&buf[4] = value ^ key;
    *(unsigned int *)&buf[0] = address ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * STORE_A_STRIDE
                                         + marker] = buf[i];
    }
}

/* Step 3: the value IS duplicated into both halfwords -- the divide layer needs it. */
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

static void seedGuardedAmmo(unsigned char *player, int weaponId)
{
    int row = weaponId;
    short capacity;

    if (playerHasWeaponUpgradeBit_Metropolis(player, weaponId)) {
        row = *(signed char *)&vaWeaponsPvar_Metropolis[weaponId * 128 + ROW_UPGRADE_ROW];
    }
    capacity = *(short *)&vaWeaponsPvar_Metropolis[row * 128 + ROW_AMMO_CAP];
    encodeB3Div(player + P_AMMO_SEEDS + weaponId, (unsigned short)capacity);
}

/* weaponPickupTryGrantOrConsumeForPlayer  427 instructions
 * contract : (unsigned char *moby, unsigned char *player) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THIS FUNCTION PINS DOWN BOTH STORE WRITERS AND THE DUPLICATION RULE
 *
 * Store A: counter at `0x3b6fe0`, body from `0x3b6fe1`, stride 255, modulus **0x1fe = 510**.
 * Store B: counter at `0x3a1200`, body from `0x3a1201`, stride 209, modulus **0x1a2 = 418**.
 * Both are `2 x stride`, as on every store.
 *
 * More importantly, the two writers here differ in one respect: the step-3 store-B write
 * duplicates its value into both halfwords, and the step-5 store-A write **stores the value
 * plain**. Combined with the step/divide correspondence from batch 68, the rule is complete:
 *
 *     step 3  ->  divide layer  ->  value duplicated into both halfwords
 *     step 5  ->  no divide     ->  value stored as-is
 *
 * The duplication is not a property of writing; it is what the divide layer consumes.
 *
 * ## `0x1af2` IS A HEALTH PICKUP, AND THIS IS WHERE IT HEALS
 *
 * The arm ends with `+0x2476 = decodeA5(+0x2456)` -- **health restored to full**.
 * `weaponPickupPlayerCanTake` gates it on `health < maxHealth`, a **strict** inequality, so
 * taking one makes the two equal and the same player cannot take another until damaged again.
 *
 * (`+0x2476` is identified as health in `va/hurt_and_respawn.c`, which subtracts damage from
 * it and seeds it with 15.0f on respawn.)
 *
 * Producer and consumer both accounted for, and the strictness of the comparison is what
 * makes the mechanism work.
 *
 * ## FORTY INSTRUCTIONS EMITTED TWICE, DIFFERING IN ONE OFFSET
 *
 * The fixed-weapon arm reads the id from `pvar->+0x7c` and the random arm from `pvar->+0x80`.
 * Everything else -- the grant, the upgrade redirect, the capacity lookup, the full store-B
 * writer, the active check, the popup -- is identical and written out twice. Only the two
 * `lw` offsets differ.
 *
 * ## A PREDICATE CALLED FOR NO REASON
 *
 * The final `else` is `weaponPickupIsOClass1b0b_Metropolis(moby);` with the result
 * discarded and nothing following it. A call, a branch delay slot, and no use of `$2`.
 *
 * ## The local-player test is the top nibble of the uid
 *
 * `*(unsigned *)player >> 0x1c == g_localUidNibble` -- four bits of the uid identify the
 * machine, and only then does the pickup play its sound. A remote player's grant is silent.
 *
 * ## `special2(0, 0, 0x12, 0x29)` is `por` again
 *
 * The same MMI zero-a-quad idiom as `weaponRewardBuildFacingVector`, used here to clear the
 * sound-position scratch before one component is written.
 */
int weaponPickupTryGrantOrConsumeForPlayer_Metropolis(unsigned char *moby,
                                                      unsigned char *player)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned int bits;
    float health;
    int weaponId;
    int row;

    if (player == 0) {
        return 0;
    }

    bits = decodeA5(player + P_HEALTH);
    health = *(float *)&bits;
    if (health <= 0.0f) {
        return 0;
    }
    if (decodeA5(player + P_MARKER_B) == 0x14) {
        return 0;
    }

    if (*(unsigned int *)(player + P_UID) >> 0x1C == g_localUidNibble) {
        int handle = vaSoundPlayByOClassFunc_Metropolis(1, 0, moby, 0x1ABA);
        float scratch[4];

        scratch[0] = 0.0f;
        scratch[1] = 0.0f;
        scratch[2] = 0.5f;
        scratch[3] = 0.0f;
        soundMarkHandleFlag40_Metropolis(handle, scratch);
    }

    if (weaponPickupHasFixedWeaponId_Metropolis(moby)) {
        weaponId = *(int *)(pvar + PVAR_FIXED_ID);
        vaGiveWeaponFunc_Metropolis(player + P_HELD_WEAPONS, weaponId, 0);
        seedGuardedAmmo(player, weaponId);

        if (*(int *)(player + P_ACTIVE) != 0) {
            row = *(int *)(pvar + PVAR_FIXED_ID);
            if (playerHasWeaponUpgradeBit_Metropolis(player, row)) {
                row = *(signed char *)&vaWeaponsPvar_Metropolis[row * 128
                                                                + ROW_UPGRADE_ROW];
            }
            uiShowPopupMessage_Metropolis(
                *(short *)&vaWeaponsPvar_Metropolis[row * 128 + ROW_NAME_STRING], -1,
                (unsigned int)player[P_LOCAL_INDEX]);
        }
        return 1;
    }

    if (weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby)) {
        weaponId = *(int *)(pvar + PVAR_RANDOM_ID);
        vaGiveWeaponFunc_Metropolis(player + P_HELD_WEAPONS, weaponId, 0);
        seedGuardedAmmo(player, weaponId);

        if (*(int *)(player + P_ACTIVE) != 0) {
            row = *(int *)(pvar + PVAR_RANDOM_ID);
            if (playerHasWeaponUpgradeBit_Metropolis(player, row)) {
                row = *(signed char *)&vaWeaponsPvar_Metropolis[row * 128
                                                                + ROW_UPGRADE_ROW];
            }
            uiShowPopupMessage_Metropolis(
                *(short *)&vaWeaponsPvar_Metropolis[row * 128 + ROW_NAME_STRING], -1,
                (unsigned int)player[P_LOCAL_INDEX]);
        }
        return 1;
    }

    if (weaponPickupIsOClass1af2_Metropolis(moby)) {
        if (*(void **)(pvar + PVAR_HELD_MOBY) != 0) {
            weaponPickup1af3AttachToPlayer_Metropolis(*(void **)(pvar + PVAR_HELD_MOBY),
                                                      player);
            *(void **)(pvar + PVAR_HELD_MOBY) = 0;
        }

        encodeA5(player + P_HEALTH, decodeA5(player + P_MAX_HEALTH));

        if (*(int *)(player + P_ACTIVE) != 0) {
            *(int *)(player + P_HUD_TIMER) = 0x168;
            if (playerStateEventBitIsSet_Metropolis(player, 0xF)) {
                uiShowPopupMessage_Metropolis(0x1250, -1,
                                              (unsigned int)player[P_LOCAL_INDEX]);
                return 1;
            }
            playerQueueStateEventNotification_Metropolis(player, 0xF);
            return 1;
        }
        return 1;
    }

    /* result discarded */
    weaponPickupIsOClass1b0b_Metropolis(moby);
    return 1;
}
