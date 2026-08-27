/* Quick-select order maintenance and remote weapon inventory sync (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaGiveWeaponFunc_Metropolis(unsigned char *field, int weaponId,
                                        int flag);

extern unsigned char g_obfStoreB[];   /* 0x3a1200 -- stride 209, mod 418 */
extern unsigned char g_obfStoreD[];   /* 0x39fb60 -- stride 193, mod 386 */
extern unsigned int g_obfSalt;        /* 0x248048 */
extern unsigned char g_weaponClasses[]; /* 0x3ba090, 128-byte entries */

#define P_WEAPON_ID     0x0478
#define P_QUICK_HEAD    0x1A19   /* store D, stride 193, step 3, divide */
#define P_QUICK_ORDER   0x1A32   /* 8 obfuscated bytes, store B */
#define P_OWNED_MASK    0x1A40   /* store B */
#define P_UPGRADE_MASK  0x1A41   /* store B */
#define P_GUARDED_AMMO  0x1A52   /* 16 obfuscated halfwords, store B */
#define P_NET_RECORD    0x2558

#define QUICK_SLOTS 8

static unsigned int decodeDiv(const unsigned char *store, int stride,
                              const unsigned char *field)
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
        buf[i] = store[((row + step) & 7) * stride + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

static void encodeDiv(unsigned char *store, int stride, int modulus,
                      unsigned char *field, unsigned short value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int raw;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++store[0];
    } else {
        unsigned char old = *field;
        *field = store[1];
        store[1] = old;
    }

    marker = *field;
    raw = ((unsigned int)value << 16) | ((unsigned int)value & 0xFFFF);
    key = *(unsigned int *)&store[((address * g_obfSalt) % modulus) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = raw ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        store[((row + step) & 7) * stride + marker + 1] = buf[i];
    }
}

#define decodeB(f)      decodeDiv(g_obfStoreB, 209, (f))
#define decodeD(f)      decodeDiv(g_obfStoreD, 193, (f))
#define encodeB(f, v)   encodeDiv(g_obfStoreB, 209, 418, (f), (v))
#define encodeD(f, v)   encodeDiv(g_obfStoreD, 193, 386, (f), (v))

/* playerMoveWeaponToFrontOfQuickSelectOrder  388 instructions
 * contract : (unsigned char *p, int weaponId) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Moves one weapon to the front of the eight-entry quick-select order. Every entry is a
 * separately obfuscated byte, so a list operation that would be eight `sb`s costs 388
 * instructions.
 *
 * ## THE LAST MODULUS IS CONFIRMED: stride 193 uses modulus 386
 *
 * The head write at `+0x060` targets store D (`0x39fb60`, stride 193) with
 * `(address * salt) % 386`. That completes the `2 * stride` relation across **all five**
 * stores: 255/510, 129/258, 209/418, 193/386 -- and the remaining store shares 255.
 *
 * The relation is now observed, not predicted, everywhere it applies.
 *
 * ## Move-to-front is two shifts, and the first falls into the second
 *
 * Found at index k: shift k+1..7 down into k..6 (removing it), then **fall through** to
 * the insert path, which shifts 7 down to 1 up by one and writes the weapon at 0. Not
 * found: the removal loop is skipped and only the insert runs, pushing the last entry
 * out.
 *
 * The two loops share no branch -- the first simply runs off its end into the second's
 * setup. Reading them as alternatives loses the removal.
 *
 * ## Each shift step is a full decode *and* a full encode
 *
 * 24 gathered bytes in, 24 scattered bytes out, per element, per loop. Seven of each in
 * the worst case, which is most of the function.
 *
 * ## The eligibility test is an OR with a hardcoded weapon
 *
 * `class->+0x08` non-zero, **or** `weaponId == 12`. So weapon 12 is admitted regardless
 * of its class flag, and nothing else is.
 */
void playerMoveWeaponToFrontOfQuickSelectOrder_Metropolis(unsigned char *p,
                                                          int weaponId)
{
    unsigned char *entry;
    int index;
    int j;

    encodeD(p + P_QUICK_HEAD, (unsigned short)weaponId);

    entry = g_weaponClasses + weaponId * 128;
    if (entry[8] == 0 && weaponId != 12) {
        return;
    }

    for (index = 0; index < QUICK_SLOTS; index++) {
        if ((unsigned char)decodeB(p + P_QUICK_ORDER + index)
            == (unsigned char)weaponId) {
            break;
        }
    }
    if (index == 0) {
        return;
    }

    if (index < QUICK_SLOTS) {
        for (j = index; j < 7; j++) {
            encodeB(p + P_QUICK_ORDER + j,
                    (unsigned short)decodeB(p + P_QUICK_ORDER + j + 1));
        }
    }

    for (j = 7; j > 0; j--) {
        encodeB(p + P_QUICK_ORDER + j,
                (unsigned short)decodeB(p + P_QUICK_ORDER + j - 1));
    }
    encodeB(p + P_QUICK_ORDER, (unsigned char)weaponId);
}

/* playerSyncRemoteWeaponInventory  428 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Reconciles the local obfuscated inventory with the authoritative copy in the network
 * record: grants newly-owned weapons, mirrors the two masks, seeds ammo, and repairs the
 * quick-select head.
 *
 * ## SIXTY INSTRUCTIONS OF UNREACHABLE CODE, GUARDED BY A SHIFT
 *
 * The ammo loop tests `(1 << i) != 0` with `sllv` and `bnezl`, for `i` in 0..15. That is
 * **always true**, so the entire block at `+0x3b8..+0x4a0` -- including a complete
 * encode -- can never run. It would have written the record's `+0x84` bit **0** into the
 * slot; the reachable branch writes **1** from bit `i`.
 *
 * The largest unreachable region found in this cluster so far, and unreachable for a
 * reason that is invisible unless the shift's range is checked. Not removable: sixty
 * instructions of the original.
 *
 * ## The grant mask is set-minus, not equality
 *
 * `changed = record->+0x80 & (record->+0x80 ^ local)` -- bits present in the record and
 * absent locally. A plain XOR would also fire on weapons the player has but the record
 * does not, and would grant them again.
 *
 * ## Ammo is seeded only where the local slot is *zero*
 *
 * `decoded << 16 == 0` continues; anything else skips. So the sync never overwrites an
 * existing count, and the value written is a literal 1 -- not the record's amount.
 *
 * ## The quick-select head is repaired last and only on mismatch
 *
 * `record->+0x48 != p->+0x478` re-encodes `+0x1a19` from the record. Same store D and
 * modulus 386 as `playerMoveWeaponToFrontOfQuickSelectOrder`, which is the only other
 * writer of that field.
 *
 * ## Four encodes and nineteen decodes in one function
 *
 * `+0x1a40`, `+0x1a41`, `+0x1a52+i` (up to sixteen) and `+0x1a19`. Every one is the full
 * gather or scatter; there is no shared helper in the binary.
 */
void playerSyncRemoteWeaponInventory_Metropolis(unsigned char *p)
{
    const unsigned char *record;
    unsigned int changed;
    int i;

    record = *(const unsigned char *const *)(
        *(const unsigned char *const *)(p + P_NET_RECORD) + 4);

    changed = *(const unsigned short *)(record + 128)
              & (*(const unsigned short *)(record + 128)
                 ^ (unsigned short)(short)decodeB(p + P_OWNED_MASK));

    if (changed != 0) {
        for (i = 0; i < 16; i++) {
            if ((changed >> i) & 1) {
                vaGiveWeaponFunc_Metropolis(p + P_OWNED_MASK, i, 0);
            }
        }
    }

    record = *(const unsigned char *const *)(
        *(const unsigned char *const *)(p + P_NET_RECORD) + 4);
    encodeB(p + P_OWNED_MASK, *(const short *)(record + 128));

    record = *(const unsigned char *const *)(
        *(const unsigned char *const *)(p + P_NET_RECORD) + 4);
    encodeB(p + P_UPGRADE_MASK, *(const short *)(record + 130));

    for (i = 0; i < 16; i++) {
        if ((unsigned short)decodeB(p + P_GUARDED_AMMO + i) != 0) {
            /* `(1 << i) != 0` is always true here, so the original's alternate
             * encode at +0x3b8 is unreachable. */
            continue;
        }
        record = *(const unsigned char *const *)(
            *(const unsigned char *const *)(p + P_NET_RECORD) + 4);
        if (((*(const unsigned short *)(record + 132) >> i) & 1) == 0) {
            continue;
        }
        encodeB(p + P_GUARDED_AMMO + i, 1);
    }

    record = *(const unsigned char *const *)(
        *(const unsigned char *const *)(p + P_NET_RECORD) + 4);
    if (*(const int *)(record + 72) != *(int *)(p + P_WEAPON_ID)) {
        encodeD(p + P_QUICK_HEAD,
                (unsigned short)*(const int *)(record + 72));
    }
}
