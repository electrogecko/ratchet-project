/* Granting a weapon and its upgrade -- the producers for the held-weapon masks and the
 * guarded ammo seeds (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerStateEventBitIsSet_Metropolis(void *player, int bit);
extern void playerQueueStateEventNotification_Metropolis(void *player, int bit);
extern void playerQueueStateEventVariantNotification_Metropolis(void *player, int bitA,
                                                                int bitB);

extern unsigned char g_obfStoreB[];                            /* 0x3a1200, stride 209 */
extern unsigned char vaPlayerObfuscateWeaponAddr_Metropolis[]; /* store B body, 0x3a1201 */
extern unsigned char g_obfStoreE[];                            /* 0x3b9b40, stride 129 */
extern unsigned char g_obfStoreEBody[];                        /* store E body, 0x3b9b41 */
extern unsigned int vaGSFrame_Metropolis;                      /* 0x248048 */
extern unsigned char g_weaponTable[];                          /* 0x3ba090, 128-byte rows */

/* Offsets are from the *field pointer* callers pass, which is `player + 0x1a40`. */
#define F_HELD_WEAPONS   0x00   /* player +0x1a40 -- store B, step 3, divide */
#define F_HELD_UPGRADES  0x01   /* player +0x1a41 -- store B, step 3, divide */
#define F_AMMO_SEEDS     0x12   /* player +0x1a52 + weaponId -- store B */
#define F_UPGRADE_COUNTS 0x22   /* player +0x1a62 + weaponId -- store E */

#define ROW_AMMO_CAP     0x1E
#define ROW_UPGRADE_ROW  0x21
#define CTX_PLAYER       0x368

#define STORE_B_STRIDE   209
#define STORE_B_MODULUS  418    /* 0x1a2 */
#define STORE_E_STRIDE   129
#define STORE_E_MODULUS  258    /* 0x102 */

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

/* Store E, zero form: the value word is the bare key, no halfword duplication. */
static void encodeEZero(unsigned char *field)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreE[0];
    } else {
        unsigned char old = *field;

        *field = g_obfStoreEBody[0];
        g_obfStoreEBody[0] = old;
    }
    marker = *field;
    key = *(unsigned int *)&g_obfStoreE[
        ((address * vaGSFrame_Metropolis) % STORE_E_MODULUS) * 4];
    *(unsigned int *)&buf[4] = key;
    *(unsigned int *)&buf[0] = address ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        g_obfStoreEBody[((row + step) & 7) * STORE_E_STRIDE + marker] = buf[i];
    }
}

/* vaGiveWeaponFunc  336 instructions
 * contract : (unsigned char *field, unsigned int weaponId, long long quiet) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THIS CORRECTS THE AMMO-SEED OFFSET USED IN TWO EARLIER FILES
 *
 * The seed array is at **`+0x1a52 + weaponId`**, reached here as `field + 0x12 + weaponId`
 * where callers pass `player + 0x1a40`. `weaponRewardHandleGuberEvent` and
 * `weaponPickupTryGrantOrConsumeForPlayer` both compute the same address
 * (`addiu $9, $9, 6738`).
 *
 * Batches 70 and 72 recorded it as `+0x1a42`, taken from the marker inventory rather than
 * from the disassembly. Both files have been corrected. `+0x1a42` is a real marker but a
 * different one.
 *
 * ## THREE WEAPONS GET A *VARIANT* NOTIFICATION -- TWO BITS EACH
 *
 * Weapon `0xc` uses bits 0xd/0xe, `0xf` uses 0x1e/0x1f, and `3` uses 0x26/0x27. Each is
 * queued only when **neither** bit is already set, through
 * `playerQueueStateEventVariantNotification`. Everything else shares one bit, 0x21.
 *
 * ## THE QUIET PATH STILL NOTIFIES FOR MOST WEAPONS
 *
 * `quiet != 0` skips the generic 0x21 notification entirely -- but the three variant cases
 * above are tested *before* the quiet check, so they fire regardless. A "silent" grant of
 * weapon 0xc still queues its notification.
 *
 * ## Weapon 1 and four others are excluded from the generic notification
 *
 * `weaponId != 0xc && != 0xf && != 0xe && != 0xb`, and then `weaponId == 1` jumps past it as
 * well. Note `0xe` and `0xb` appear only in this exclusion list -- they have no variant case,
 * so they are simply never announced.
 *
 * ## The grant is idempotent: an already-held weapon does nothing at all
 *
 * The whole body after the notifications is inside
 * `if ((decoded_mask >> weaponId & 1) == 0)`, so re-granting neither reseeds the ammo nor
 * re-encodes the mask.
 *
 * ## The ammo seed is only written when the class row has a non-zero capacity
 *
 * `*(short *)(row + 0x1e) != 0` -- the field the checksum-gated override table tunes
 * (batch 62). A weapon with capacity 0 gets its mask bit but no seed.
 */
void vaGiveWeaponFunc_Metropolis(unsigned char *field, unsigned int weaponId,
                                 long long quiet)
{
    unsigned char *player = *(unsigned char **)(field + CTX_PLAYER);
    unsigned short mask;
    short capacity;

    if (weaponId == 0xC
        && !playerStateEventBitIsSet_Metropolis(player, 0x0D)
        && !playerStateEventBitIsSet_Metropolis(player, 0x0E)) {
        playerQueueStateEventVariantNotification_Metropolis(player, 0x0D, 0x0E);
    } else if (weaponId == 0xF
               && !playerStateEventBitIsSet_Metropolis(player, 0x1E)
               && !playerStateEventBitIsSet_Metropolis(player, 0x1F)) {
        playerQueueStateEventVariantNotification_Metropolis(player, 0x1E, 0x1F);
    } else if (weaponId == 3
               && !playerStateEventBitIsSet_Metropolis(player, 0x26)
               && !playerStateEventBitIsSet_Metropolis(player, 0x27)) {
        playerQueueStateEventVariantNotification_Metropolis(player, 0x26, 0x27);
    } else if (quiet == 0) {
        if (weaponId != 0xC && weaponId != 0xF && weaponId != 0xE && weaponId != 0xB
            && weaponId != 1
            && !playerStateEventBitIsSet_Metropolis(player, 0x21)) {
            playerQueueStateEventNotification_Metropolis(player, 0x21);
        }
    }

    mask = decodeB3Div(player + 0x1A40);
    if ((((int)(short)mask >> (weaponId & 0x1F)) & 1) != 0) {
        return;
    }

    mask = decodeB3Div(field + F_HELD_WEAPONS);
    mask |= (unsigned short)(1 << (weaponId & 0x1F));
    encodeB3Div(field + F_HELD_WEAPONS, mask);

    capacity = *(short *)&g_weaponTable[weaponId * 128 + ROW_AMMO_CAP];
    if (capacity != 0) {
        encodeB3Div(field + F_AMMO_SEEDS + weaponId, (unsigned short)capacity);
    }
}

/* vaGiveWeaponUpgradeFunc  225 instructions
 * contract : (unsigned char *field, unsigned int weaponId) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT CONFIRMS STORE E'S PARAMETERS DIRECTLY
 *
 * `+0x1a62 + weaponId` is written through `0x3b9b40` with modulus **`0x102` = 258**, which is
 * `2 * 129`. That matches the carried table's store E (stride 129, modulus 258) and adds the
 * body base at `0x3b9b41`, one past the counter -- the same layout as stores A and B.
 *
 * All the `2 * stride` moduli in the scheme are now confirmed from writers rather than
 * inferred.
 *
 * ## THE UPGRADE COUNT IS RESET TO ZERO, NOT INCREMENTED
 *
 * The store-E write uses the **bare-key zero form** -- no halfword duplication. So granting an
 * upgrade clears whatever count `+0x1a62 + weaponId` held rather than advancing it. The
 * counting must happen elsewhere.
 *
 * ## THE AMMO RESEED USES THE *UPGRADED* ROW
 *
 *     capacity = *(short *)(0x3ba0ae + weaponTable[weaponId * 128 + 0x21] * 128)
 *
 * The redirect byte at `+0x21` selects a different class row, and its capacity is what gets
 * seeded. So upgrading a weapon can change its ammo capacity, and the seed is rewritten to
 * the new value -- unlike `vaGiveWeaponFunc`, which reads the base row.
 *
 * ## `param_1` is reassigned mid-function
 *
 * `param_1 = param_2 + param_1` after the mask decode, so every subsequent offset is relative
 * to `field + weaponId`. That is why the later constants read `0x22` and `0x12` rather than
 * `0x22 + weaponId`. Reading them without the reassignment puts both arrays at the wrong slot.
 */
void vaGiveWeaponUpgradeFunc_Metropolis(unsigned char *field, unsigned int weaponId)
{
    unsigned char *slot;
    unsigned short mask;
    short capacity;
    int row;

    mask = decodeB3Div(field + F_HELD_UPGRADES);
    mask |= (unsigned short)(1 << (weaponId & 0x1F));
    encodeB3Div(field + F_HELD_UPGRADES, mask);

    slot = field + weaponId;
    encodeEZero(slot + F_UPGRADE_COUNTS);

    row = *(signed char *)&g_weaponTable[weaponId * 128 + ROW_UPGRADE_ROW];
    capacity = *(short *)&g_weaponTable[row * 128 + ROW_AMMO_CAP];
    if (capacity != 0) {
        encodeB3Div(slot + F_AMMO_SEEDS, (unsigned short)capacity);
    }
}
