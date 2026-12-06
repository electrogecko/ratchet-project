/* Local weapon slot fire-input handling (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern int padGetHeldMask_Metropolis(void *pad);
extern int playerHasWeaponUpgradeBit_Metropolis(unsigned char *p, int weaponId);
extern int playerGetGuardedWeaponAmmo_Metropolis(unsigned char *p, int weaponId);
extern int playerTryConsumeGuardedWeaponAmmo_Metropolis(unsigned char *p,
                                                        int weaponId, int amount);
extern void playerWeaponEventQueueEnqueue_Metropolis(unsigned char *p, int flags,
                                                     int when, int eventId,
                                                     int slotIndex,
                                                     const void *payload);

extern unsigned char g_obfStoreA[];     /* 0x3b6fe0 -- stride 255, mod 510 */
extern unsigned char g_obfStoreF[];     /* 0x3b82c0 -- stride 193, mod 386 */
extern unsigned int g_obfClock;         /* 0x248048 */
extern int g_frameCounter;              /* 0x2412ac */
extern unsigned char g_weaponClasses[]; /* 0x3ba090 */

#define P_RELOAD_LEFT   0x0328
#define P_JUMP_BLOCK    0x0320
#define P_COMBO_LATCH   0x0469
#define P_FX_LEVEL      0x0470
#define P_FIRE_MASK     0x0460   /* per slot: slot base + 1120 */
#define P_FIRE_LATCH    0x0458   /* per slot: slot base + 1112 */
#define P_WEAPON_ID     0x0478   /* per slot: slot base + 1144 */
#define P_STATE_TIMER   0x02F0
#define P_ANIM_TIME     0x0628
#define P_MODE_14E4     0x14E4
#define P_ALT_FIRE_OK   0x153C
#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6
#define P_FIRE_GUARD    0x1A0C   /* three bytes, tested as one doubleword */
#define P_SWITCH_PEND   0x1A07
#define P_OWNED_MASK    0x1A40
#define P_FIRE_STAMP    0x1A42   /* per weapon -- store F */
#define P_BLOCK_2488    0x2488
#define P_PAD_BLOCK     0x2534

#define SLOT_STRIDE 80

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
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static void encodeF5(unsigned char *field, unsigned int value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreF[0];
    } else {
        unsigned char old = *field;
        *field = g_obfStoreF[1];
        g_obfStoreF[1] = old;
    }
    marker = *field;
    key = *(unsigned int *)&g_obfStoreF[((address * g_obfClock) % 386) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = value ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        g_obfStoreF[((row + step) & 7) * 193 + marker + 1] = buf[i];
    }
}

/* playerUpdateWeaponMobySlotLocal  738 instructions
 * contract : (unsigned char *p, int slotIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Turns held fire input into weapon queue events for slot 0, and on release fires the
 * shot: consumes ammo, stamps the fire time, and seeds the reload timer.
 *
 * ## THREE ADJACENT BYTES TESTED AS ONE 64-BIT LOAD
 *
 * `ld` at `p + 0x1a08` masked with `0x00ffffff00000000` -- which on little-endian covers
 * bytes `+0x1a0c`, `+0x1a0d`, `+0x1a0e`. The mask is *built* at runtime by
 * `dli 0xffff; dsll 16; ori 0xff00; dsll 24` rather than loaded, because no immediate
 * form reaches 64 bits.
 *
 * So a three-byte "any of these set" test costs one load and four shifts instead of three
 * `lbu`/`bnez` pairs. Reconstructing it as three byte tests is semantically identical and
 * structurally nothing like the original.
 *
 * ## Store F's modulus is 386, as the rule predicts
 *
 * The fire-time stamp at `+0x1a42 + weaponId` is written with
 * `(address * clock) % 386` against the 193-stride store -- `2 * stride` again, now on the
 * sixth store. Every store in the scheme is accounted for.
 *
 * ## `+0x1a42 + w` is the frame the weapon last fired
 *
 * Written here as `g_frameCounter`; read by `playerSynchronizeEquippedWeaponMobies` as
 * `elapsed = g_frameCounter - decode(...)`. Producer and consumer agree, and the field's
 * meaning is now fixed.
 *
 * ## Slot 0 only, and weapon 10 excluded
 *
 * `slotIndex != 0` returns immediately; so does `weaponId == 10`. The slot stride is
 * recomputed with a fresh `mult` **four separate times** rather than kept -- 80 is small
 * enough that the compiler re-materialises it.
 *
 * ## The latch is a two-state edge detector with opposite polarity per edge
 *
 * Ammo available and `+0x458 == 0` -> set it and enqueue event **1**. Ammo exhausted and
 * `+0x458 == 1` -> clear it and enqueue event **2**. Pad released -> clear it and enqueue
 * **2** again. Three paths to two events, and the middle one fires without the pad
 * changing.
 *
 * ## Three state windows that *suppress* the shot
 *
 * | state | window |
 * |---|---|
 * | 0x1d | timer < 20, or `slot->+0x470 < 23`, or reload timer non-zero |
 * | 0x0e | `25 < animTime < 35` |
 * | 0x0b | `+0x14e4 == 3` and `10 < animTime < 20` |
 *
 * All three are *rejections*, and the 0x0e and 0x0b windows are open intervals -- a value
 * exactly at a bound passes.
 *
 * ## The secondary marker admits six values, and one of them needs a companion byte
 *
 * 0, 1, 5, 0x0c, 0x0f pass on their own; **4** additionally requires `+0x153c`. All six
 * converge on the same `+0x1a07 == 0` test, so the six decodes exist only to reach one
 * comparison.
 *
 * ## The reload timer is the reciprocal of a rate, stored directly
 *
 * `+0x328 = 1.0f / class->+0x28`. `playerSynchronizeEquippedWeaponMobies` computes
 * `60.0f / class->+0x28` for the same field on the spawn path -- so the two producers
 * disagree by a factor of 60 and the consumers must be reading different units. Flagged
 * rather than resolved: nothing in either function settles which is intended.
 */
void playerUpdateWeaponMobySlotLocal_Metropolis(unsigned char *p, int slotIndex)
{
    unsigned char *slot;
    unsigned char *entry;
    int weaponId;
    int suppress = 0;
    int fired = 0;

    slot = p + slotIndex * SLOT_STRIDE;
    weaponId = *(int *)(slot + P_WEAPON_ID);

    if (slotIndex != 0) {
        return;
    }
    if (weaponId == 10) {
        return;
    }
    if (*(short *)(p + P_JUMP_BLOCK) != 0) {
        return;
    }
    if (*(int *)(p + P_FX_LEVEL) < 5) {
        return;
    }

    if ((*(long long *)(p + 0x1A08) & 0x00FFFFFF00000000LL) != 0) {
        suppress = 1;
    } else if (decodeA5(p + P_MARKER_B) == 0x14
               || decodeA5(p + P_MARKER_A) == 0x66
               || decodeA5(p + P_MARKER_A) == 0x64
               || *(short *)(p + P_BLOCK_2488) != 0) {
        suppress = 1;
    }

    if (!suppress) {
        if (padGetHeldMask_Metropolis(*(void **)(p + P_PAD_BLOCK))
            & *(int *)(slot + P_FIRE_MASK)) {
            fired = 1;
            if (playerGetGuardedWeaponAmmo_Metropolis(p, weaponId)) {
                if (slot[P_FIRE_LATCH] == 0) {
                    slot[P_FIRE_LATCH] = 1;
                    playerWeaponEventQueueEnqueue_Metropolis(
                        p + P_OWNED_MASK, 1, -1, -1, 0, 0);
                }
            } else if (slot[P_FIRE_LATCH] == 1) {
                slot[P_FIRE_LATCH] = 0;
                playerWeaponEventQueueEnqueue_Metropolis(
                    p + P_OWNED_MASK, 2, -1, -1, 0, 0);
            }
        } else {
            slot = p + slotIndex * SLOT_STRIDE;
            if (slot[P_FIRE_LATCH] == 1) {
                slot[P_FIRE_LATCH] = 0;
                playerWeaponEventQueueEnqueue_Metropolis(
                    p + P_OWNED_MASK, 2, -1, -1, 0, 0);
            }
        }
    }

    if (suppress) {
        return;
    }

    if (decodeA5(p + P_MARKER_A) == 0x1D) {
        if (*(int *)(p + P_STATE_TIMER) < 20) {
            return;
        }
        slot = p + slotIndex * SLOT_STRIDE;
        if (*(int *)(slot + P_FX_LEVEL) < 23) {
            return;
        }
        if (*(float *)(p + P_RELOAD_LEFT) != 0.0f) {
            return;
        }
    }

    if (decodeA5(p + P_MARKER_A) == 0x0E) {
        if (*(float *)(p + P_ANIM_TIME) > 25.0f
            && *(float *)(p + P_ANIM_TIME) < 35.0f) {
            return;
        }
    }

    if (decodeA5(p + P_MARKER_A) == 0x0B
        && *(int *)(p + P_MODE_14E4) == 3
        && *(float *)(p + P_ANIM_TIME) > 10.0f
        && *(float *)(p + P_ANIM_TIME) < 20.0f) {
        return;
    }

    if (!fired) {
        return;
    }

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }

    if (*(signed char *)(entry + 11) == 0) {
        unsigned int sec = decodeA5(p + P_MARKER_B);

        if (sec == 0 || sec == 1 || sec == 0x0C || sec == 5 || sec == 0x0F
            || (sec == 4 && p[P_ALT_FIRE_OK] != 0)) {
            if (p[P_SWITCH_PEND] != 0) {
                return;
            }
        } else if (decodeA5(p + P_MARKER_A) != 0x22) {
            return;
        }
        if (!(*(float *)(p + P_ANIM_TIME) > 20.0f)) {
            return;
        }
    }

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }

    if (*(signed char *)(entry + 11) == 0) {
        if (!playerGetGuardedWeaponAmmo_Metropolis(p, -1)) {
            if (!playerTryConsumeGuardedWeaponAmmo_Metropolis(p, -1, 1)) {
                playerWeaponEventQueueEnqueue_Metropolis(
                    p + P_OWNED_MASK, 4, -1, -1, 0, 0);
                goto stamp;
            }
        }
    }

    playerWeaponEventQueueEnqueue_Metropolis(p + P_OWNED_MASK, 8, -1, -1, 0, 0);

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    if (*(signed char *)(entry + 11) == 0) {
        p[P_COMBO_LATCH] = 20;
    }

stamp:
    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    *(float *)(p + P_RELOAD_LEFT) = 1.0f / *(const float *)(entry + 40);
    encodeF5(p + P_FIRE_STAMP + weaponId, (unsigned int)g_frameCounter);
}
