/* Weapon-slot input, switch arbitration and weapon-moby state (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int vaPadRingBitsOn_Metropolis(int bits, int code, void *out, void *pad);
extern int vaFastDecTimeByte_Metropolis(unsigned char *timer);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int a, int b);
extern void playerClearWeaponAnimScratch_Metropolis(unsigned char *p);
extern void playerResolvePendingWeaponSwitch_Metropolis(unsigned char *p);
extern int playerCanUseControlAssist_Metropolis(unsigned char *p);
extern int playerHasWeaponUpgradeBit_Metropolis(unsigned char *p, int weapon);
extern int weaponClassSwitchAllowedAlwaysTrue_Metropolis(int classId);
extern void weaponClassSwitchFallbackNoop_Metropolis(int classId);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 -- stride 255, mod 510 */
extern unsigned char g_obfStoreB[];   /* 0x3a1200 -- stride 209, mod 418 */
extern unsigned char g_obfStoreD[];   /* 0x39fb60 -- stride 193, mod 386 */
extern unsigned int g_obfClock;       /* 0x248048 */
extern unsigned char g_weaponTable[]; /* 0x3ba090, 128-byte rows */

#define SLOT_RECORD_STRIDE 80

#define P_WEAPON_MOBY     0x0450   /* + slot * 80 */
#define P_WEAPON_MOBY_2   0x0454
#define P_SWITCH_TIMER    0x0469
#define P_HELD_GUARD      0x046A
#define P_SWITCH_PHASE    0x046C
#define P_SWITCH_RELOAD   0x046D
#define P_QUICK_SELECT    0x0470
#define P_WEAPON_PHASE    0x0474
#define P_WEAPON_ID       0x0478
#define P_MODE_ID         0x04C8
#define P_LOCKOUT_A       0x0748
#define P_LOCKOUT_B       0x0754
#define P_VIEW_MOBY_A     0x0740
#define P_VIEW_MOBY_B     0x0744
#define P_STATE_TIMER     0x02F0
#define P_WRENCH_SUB      0x02D8
#define P_ONLINE_FLAG     0x0377
#define P_SWITCH_RANDOM   0x10A0
#define P_RETICLE_FLAGS   0x1280
#define P_RETICLE_RANGE   0x12C0
#define P_MOD_FLAGS       0x18D4
#define P_PENDING_ID      0x18D0   /* + slot * 4 */
#define P_MARKER_A        0x19E4   /* store A, step 5 */
#define P_MARKER_B        0x19E6   /* store A, step 5 */
#define P_SWITCH_HOLD     0x1A05
#define P_SWITCH_BUSY     0x1A07
#define P_FIRE_GUARD      0x1A0C
#define P_ASSIST_LATCH    0x1A0E
#define P_WRENCH_TOGGLE   0x1A12
#define P_IS_LOCAL        0x1A13
#define P_SKIN_ID         0x1A17   /* store A, step 3, divide */
#define P_QUEUED_ID       0x1A19   /* + slot -- store D */
#define P_MODE_SLOT       0x1A1A   /* store D */
#define P_ACTIVE_ID       0x1A1F   /* + slot -- store D */
#define P_PREV_ID         0x1A25   /* + slot -- store D */
#define P_MODE_LATCH      0x1A26   /* store D */
#define P_DIRTY_FLAG      0x1A2B   /* + slot -- store D */
#define P_MODE_ACK        0x1A2C   /* store D */
#define P_DEFERRED_ID     0x1A31   /* store A, step 3, divide */
#define P_EVENT_QUEUE     0x1A40   /* store B, step 3, divide */
#define P_CARRIED_FLAG    0x251C
#define P_PAD_BLOCK       0x2534
#define P_SWITCH_PENDING  0x24FF

static unsigned int decodeStep5(const unsigned char *store, int stride,
                                const unsigned char *field)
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
        buf[i] = store[((row + step) & 7) * stride + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static unsigned int decodeStep3(const unsigned char *store, int stride,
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

static void encodeStep3(unsigned char *store, int stride, int modulus,
                        unsigned char *field, unsigned short value, int isZero)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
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
    key = *(unsigned int *)&store[((address * g_obfClock) % modulus) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    /* zero is written as the bare key -- no halfword duplication, no `xori` */
    *(unsigned int *)&buf[4] =
        isZero ? key
               : ((((unsigned int)value << 16) | value) ^ key);

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        store[((row + step) & 7) * stride + marker + 1] = buf[i];
    }
}

#define decA5(f)     decodeStep5(g_obfStoreA, 255, (f))
#define decA3(f)     decodeStep3(g_obfStoreA, 255, (f))
#define decB3(f)     decodeStep3(g_obfStoreB, 209, (f))
#define decD3(f)     decodeStep3(g_obfStoreD, 193, (f))
#define encA3(f, v)  encodeStep3(g_obfStoreA, 255, 510, (f), (v), 0)
#define encD3(f, v)  encodeStep3(g_obfStoreD, 193, 386, (f), (v), 0)
#define encD3z(f)    encodeStep3(g_obfStoreD, 193, 386, (f), 0, 1)
#define encA3z(f)    encodeStep3(g_obfStoreA, 255, 510, (f), 0, 1)

static unsigned char *weaponRow(unsigned char *p, int weapon)
{
    if (playerHasWeaponUpgradeBit_Metropolis(p, weapon)) {
        return &g_weaponTable[*(signed char *)&g_weaponTable[weapon * 128 + 33]
                              * 128];
    }
    return &g_weaponTable[weapon * 128];
}

/* playerUpdateWeaponSlotInputAndMobyState  3242 instructions
 * contract : (unsigned char *p, int slot) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the slot == 1 branch at 0x504af4 contains two sub-blocks that differ only in
 *            a mode constant (14 vs 15) and a bit test; they are reconstructed as written
 *            rather than merged, because the bit tests are genuinely different
 *          : the eleven-entry jump table at 0x3ad990 has five distinct targets; the
 *            mapping from weapon id to range is read off the table, not from a switch
 *
 * The weapon slot's per-frame driver: quick-switch input, switch arbitration, and the
 * weapon moby's animation state.
 *
 * ## THREE DIFFERENT PER-SLOT STRIDES IN ONE FUNCTION
 *
 * `slot` indexes three unrelated things:
 *
 *   - `p + slot`             -- the obfuscated field bytes `+0x1a19/1f/25/2b`, stride 1
 *   - `p + slot * 4  + 0x18d0` -- the pending weapon id, stride 4
 *   - `p + slot * 80 + 0x450`  -- an 80-byte weapon record
 *
 * A stride-1 array of obfuscated markers is only possible because a marker is one byte and
 * the scheme keys on the *address*; two adjacent fields decode differently for free.
 *
 * ## STEP SELECTS THE LAYER, NOT THE STORE -- the scheme closes here
 *
 * `+0x1a31` and `+0x1a17` are **store A with step 3 and the divide layer**. Store A was
 * previously only observed with step 5 (no divide) and step 3, and this function shows a
 * step-3 store-A field carrying the divide. Combined with every earlier observation:
 *
 *     step 5  ->  no divide layer
 *     step 3  ->  divide layer
 *
 * holds on every store. The store fixes the table, stride and modulus; the step alone
 * decides whether the tamper check is present. Nothing further is store-specific.
 *
 * ## The entry guard can return before doing anything
 *
 * `p[+0x1a0c] && slot == 0 && (p[+0x1a12] == 0 || weapon == 10)` clears `+0x1a12` and
 * returns. It is the only early return; every other path falls through to the shared
 * epilogue.
 *
 * ## A dead conditional move on a value the branch already fixed
 *
 * `movz $21, $0, $2` with `$2 = p[+0x46c] ^ 2`, reached only when `bne $3,$4` proved
 * `p[+0x46c] == 1`. So `$2` is always 3 and the move never fires. It sits in the delay
 * slot of the branch that proved it. Reproduce as written.
 *
 * ## Zero is written as the bare key, nine times
 *
 * Nine of the twenty-four writers here encode zero, and every one of them stores
 * `buf[4..7] = K` with no halfword duplication and no `xori` -- the same shape recorded in
 * batch 53. That confirms the zero form is the compiler's, not one call site's quirk.
 *
 * ## Two switch requests, two constants, one shape
 *
 * Pad ring code 3 on mask 128 requests weapon 10; `p[+0x1a13]` with `+0x1a1f != 0xb` and
 * `+0x19e6 != 0x14` requests weapon 11. Both save the current weapon into `+0x1a25` first
 * and only if it is non-zero. So `+0x1a25` is "what to go back to" and is deliberately
 * never allowed to hold 0.
 *
 * ## `0x19` is the "no weapon" sentinel, and it is written where 0 would do
 *
 * Two sites store `0x19` into `+0x1a25` when the slot's weapon id is zero, and a later
 * gate maps `0x19` back to 0 with `movz`. A sentinel round-trip that exists only so the
 * "absent marker" reading (`*field == 0`) stays distinguishable from a stored zero.
 *
 * ## The reticle range is an eleven-entry jump table with five outcomes
 *
 * `0x3ad990`, indexed by `weapon - 1` after `sltiu 11`. The values are 200, 120, 35, 30
 * and 0, with 20 as the out-of-range default, all into `+0x12c0`. Then `+0x1280 &= ~0x20`
 * unconditionally.
 */
void playerUpdateWeaponSlotInputAndMobyState_Metropolis(unsigned char *p, int slot)
{
    unsigned char *fields;   /* p + slot   -- obfuscated field bytes */
    unsigned char *rec;      /* p + slot * 80 -- weapon record */
    unsigned char *pad;
    unsigned char *row;
    int changed;
    int requeued;
    int weapon;
    int value;
    int i;

    pad = *(unsigned char **)(p + P_PAD_BLOCK);

    if (slot == 0 && p[P_ASSIST_LATCH] != 0
        && *(int *)(p + P_WEAPON_ID) != 10) {
        p[P_WRENCH_TOGGLE] = 1;
    }
    if (p[P_FIRE_GUARD] != 0 && slot == 0
        && (p[P_WRENCH_TOGGLE] == 0 || *(int *)(p + P_WEAPON_ID) == 10)) {
        p[P_WRENCH_TOGGLE] = 0;
        return;
    }

    changed = 0;
    fields = p + slot;
    rec = p + slot * SLOT_RECORD_STRIDE;

    if (vaPadRingBitsOn_Metropolis(128, 3, 0, pad) || p[P_WRENCH_TOGGLE] != 0) {
        if (slot == 0) {
            weapon = *(int *)(p + P_WEAPON_ID);
            if (weapon != 10 && p[P_IS_LOCAL] == 0) {
                if (p[P_WRENCH_TOGGLE] != 0 && weapon != 0) {
                    encD3(p + P_PREV_ID, (unsigned short)weapon);
                }
                encD3(p + P_ACTIVE_ID, 10);
                changed = 1;
            }
        }
    }

    if (slot == 0 && p[P_IS_LOCAL] != 0) {
        if (*(int *)(p + P_WEAPON_ID) != 11
            && decD3(p + P_ACTIVE_ID) != 0xB
            && decA5(p + P_MARKER_B) != 0x14) {
            weapon = *(int *)(p + P_WEAPON_ID);
            if (weapon != 0) {
                encD3(p + P_PREV_ID, (unsigned short)weapon);
            }
            encD3(p + P_ACTIVE_ID, 11);
            changed = 1;
        }
    }

    if (slot == 0 && p[P_IS_LOCAL] == 0) {
        if (((*(int *)(pad + 420) & 0x20)
             || ((*(int *)(pad + 420) & 8)
                 && playerCanUseControlAssist_Metropolis(p)))
            && p[P_ASSIST_LATCH] == 0) {

            if (!(decA5(p + P_MARKER_A) == 0x13
                  && *(int *)(p + P_STATE_TIMER) < 8)
                && decA5(p + P_MARKER_A) != 0x14) {
                value = *(int *)(p + P_PENDING_ID + slot * 4);
                if (*(int *)(p + P_WEAPON_ID) != value && value != 0) {
                    encD3(fields + P_ACTIVE_ID, (unsigned short)value);
                    changed = 1;
                }
            }
        }
    }

    if (slot == 1) {
        if (p[P_ONLINE_FLAG] != 0 && (decB3(p + P_EVENT_QUEUE) & 0x4000)) {
            if (!(*(int *)(p + P_MOD_FLAGS) == 14
                  && *(int *)(rec + P_WEAPON_ID) != 0)) {
                encD3(p + P_MODE_SLOT, 14);
                value = *(int *)(rec + P_WEAPON_ID);
                if (value != 0) {
                    encD3(fields + P_PREV_ID, (unsigned short)value);
                } else {
                    encD3(fields + P_PREV_ID, 0x19);
                }
                goto arbitrate;
            }
        }
        if (p[P_ONLINE_FLAG] == 0
            && (short)decB3(p + P_EVENT_QUEUE) < 0) {
            if (!(*(int *)(p + P_MOD_FLAGS) == 15
                  && *(int *)(rec + P_WEAPON_ID) != 0)) {
                encD3(p + P_MODE_SLOT, 15);
                value = *(int *)(rec + P_WEAPON_ID);
                if (value != 0) {
                    encD3(fields + P_PREV_ID, (unsigned short)value);
                } else {
                    encD3(fields + P_PREV_ID, 0x19);
                }
                goto arbitrate;
            }
        }
        if (*(short *)(p + P_WRENCH_SUB) == 0
            && *(int *)(p + P_MODE_ID) == 14
            && decD3(p + P_MODE_LATCH) != 0) {
            encD3(p + P_MODE_ACK, 1);
        }
    }

arbitrate:
    if (decD3(fields + P_DIRTY_FLAG) != 0) {
        encD3z(fields + P_DIRTY_FLAG);

        if (decD3(fields + P_PREV_ID) != 0
            && decD3(fields + P_PREV_ID) != *(int *)(rec + P_WEAPON_ID)) {

            value = 1;
            if (decD3(fields + P_PREV_ID) != 0x19
                && decD3(fields + P_PREV_ID) != 0xA) {
                value = ((short)decB3(p + P_EVENT_QUEUE)
                         >> decD3(fields + P_PREV_ID)) & 1;
            }
            if (value) {
                weapon = (int)decD3(fields + P_PREV_ID);
                if (fields[P_PREV_ID] == 0 || weapon == 0x19) {
                    weapon = 0;
                }
                if (decD3(fields + P_PREV_ID) != 0xA) {
                    *(int *)(p + P_PENDING_ID + slot * 4) = weapon;
                }
                encD3(fields + P_ACTIVE_ID, (unsigned short)weapon);
                encD3z(fields + P_PREV_ID);

                if (slot == 0) {
                    changed = 1;
                    row = weaponRow(p, (int)decD3(p + P_ACTIVE_ID));
                    *(short *)(row + 28) = 32;
                    changed = 1;
                }
            }
        }
    }

    if (slot == 0 && *(void **)(p + P_CARRIED_FLAG) != 0) {
        int forceHolster = changed;

        if (!forceHolster) {
            forceHolster = (decD3(p + P_QUEUED_ID) != 0
                            && decD3(fields + P_ACTIVE_ID)
                                   != decD3(fields + P_QUEUED_ID));
        }
        if (forceHolster
            && decD3(fields + P_ACTIVE_ID) != 0xB
            && decD3(fields + P_ACTIVE_ID) != 0xA) {
            changed = 0;
            encD3z(fields + P_ACTIVE_ID);
            encA3z(p + P_DEFERRED_ID);
        }
    }

    requeued = 0;
    if (decD3(fields + P_QUEUED_ID) != 0) {
        if (decD3(fields + P_QUEUED_ID) == decD3(fields + P_ACTIVE_ID)) {
            encD3z(fields + P_QUEUED_ID);
        } else {
            if (slot == 1 && p[P_MODE_LATCH] != 0) {
                (void)decD3(p + P_MODE_LATCH);
            }
            if (decD3(fields + P_QUEUED_ID) == 0x19) {
                encD3z(fields + P_ACTIVE_ID);
                *(int *)(p + P_PENDING_ID + slot * 4) = 0;
            } else {
                unsigned char *src = fields + P_QUEUED_ID;

                if (slot == 0 && *(int *)(p + P_PENDING_ID) != 0
                    && p[P_QUEUED_ID] != 0) {
                    (void)decD3(p + P_QUEUED_ID);
                }
                encD3(fields + P_ACTIVE_ID, (unsigned short)decD3(src));
                *(int *)(p + P_PENDING_ID + slot * 4) =
                    (int)decD3(fields + P_ACTIVE_ID);

                if (slot == 0) {
                    row = weaponRow(p, (int)decD3(p + P_ACTIVE_ID));
                    *(short *)(row + 28) = 32;
                }
            }
            changed = 1;
            requeued = 1;
        }
    }

    /* the `movz` below is dead: the branch above proved `+0x46c == 1`, so the xor is 3 */
    if (rec[P_SWITCH_PHASE] == 1) {
        if ((rec[P_SWITCH_PHASE] ^ 2) == 0) {
            changed = 0;
        }
        if (rec[P_SWITCH_TIMER] == 0) {
            rec[P_SWITCH_TIMER] = rec[P_SWITCH_RELOAD];
        }
    }

    if (!vaFastDecTimeByte_Metropolis(rec + P_SWITCH_TIMER)) {
        if (p[P_IS_LOCAL] == 0 || p[P_SWITCH_BUSY] == 0) {
            changed = 0;
        } else {
            weapon = (*(int *)(p + P_WEAPON_PHASE) == 2)
                         ? *(int *)(p + P_WEAPON_ID)
                         : -1;
            if (weapon != 6 && weapon != 12) {
                changed = 0;
            } else {
                if (*(int *)(p + P_LOCKOUT_A) != 0) {
                    *(int *)(p + P_LOCKOUT_B) = 1;
                }
                p[P_SWITCH_PENDING] = 1;
                p[P_SWITCH_BUSY] = 0;
                p[P_SWITCH_HOLD] = 0;
                rec[P_SWITCH_TIMER] = 0;
            }
        }
    }

    if (slot == 0) {
        if (changed) {
            encA3(p + P_DEFERRED_ID, (unsigned short)decD3(p + P_ACTIVE_ID));
        }
        if (decA3(p + P_DEFERRED_ID) != 0) {
            int classId;

            row = weaponRow(p, (int)decA3(p + P_DEFERRED_ID));
            classId = *(short *)(row + 4);
            if (!weaponClassSwitchAllowedAlwaysTrue_Metropolis(classId)) {
                weaponClassSwitchFallbackNoop_Metropolis(classId);
                goto finish;
            }
            encD3(fields + P_ACTIVE_ID,
                  (unsigned short)decA3(p + P_DEFERRED_ID));
            changed = 1;
        }
    }

finish:
    if (changed == 0) {
        if (requeued) {
            encD3z(fields + P_ACTIVE_ID);
        }
        return;
    }

    *(int *)(rec + P_QUICK_SELECT) = 3;
    playerClearWeaponAnimScratch_Metropolis(p);
    *(int *)(p + P_SWITCH_RANDOM) = randomIntRangeInclusive_Metropolis(50, 90);
    if (p[P_SWITCH_BUSY] != 0) {
        playerResolvePendingWeaponSwitch_Metropolis(p);
    }

    if (slot == 0) {
        static const float rangeByWeapon[11] = {
            200.0f, 120.0f, 35.0f, 30.0f, 0.0f,
            200.0f, 120.0f, 35.0f, 30.0f, 0.0f, 200.0f
        };

        i = (int)decD3(p + P_ACTIVE_ID) - 1;
        if ((unsigned int)i < 11) {
            *(float *)(p + P_RETICLE_RANGE) = rangeByWeapon[i];
        } else {
            *(float *)(p + P_RETICLE_RANGE) = 20.0f;
        }
        *(unsigned short *)(p + P_RETICLE_FLAGS) &= 0xFFDF;
    }

    rec[P_HELD_GUARD] = 0;
    encD3z(fields + P_QUEUED_ID);
    p[P_WRENCH_TOGGLE] = 0;

    weapon = (int)decD3(fields + P_ACTIVE_ID);
    if (slot == 0) {
        row = weaponRow(p, weapon);
        if (*(signed char *)(row + 11) != (signed char)decA3(p + P_SKIN_ID)) {
            if (*(unsigned char **)(p + P_VIEW_MOBY_A) != 0) {
                *(int *)(*(unsigned char **)(p + P_VIEW_MOBY_A) + 52) = 1;
            }
            if (*(unsigned char **)(p + P_VIEW_MOBY_B) != 0) {
                *(int *)(*(unsigned char **)(p + P_VIEW_MOBY_B) + 52) = 1;
            }
        }
    }

    if (*(unsigned char **)(rec + P_WEAPON_MOBY) != 0) {
        unsigned char *cls =
            *(unsigned char **)(*(unsigned char **)(rec + P_WEAPON_MOBY) + 36);

        if (!(cls[12] < 3)) {
            mobyAnimBlendToSequence_Metropolis(
                *(void **)(rec + P_WEAPON_MOBY), 2, 0, 2);
        }
    }
    if (*(unsigned char **)(rec + P_WEAPON_MOBY_2) != 0 && slot != 3) {
        unsigned char *cls =
            *(unsigned char **)(*(unsigned char **)(rec + P_WEAPON_MOBY_2) + 36);

        if (!(cls[12] < 3)) {
            mobyAnimBlendToSequence_Metropolis(
                *(void **)(rec + P_WEAPON_MOBY_2), 2, 0, 2);
        }
    }

    *(int *)(rec + P_WEAPON_PHASE) = 3;
}
