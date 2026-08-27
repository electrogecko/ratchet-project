/* Weapon fire / charge-release input handling (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern int vaPadRingBitsOn_Metropolis(int bits, int code, void *out, void *pad);
extern int padMapMaskForControlScheme_Metropolis(int scheme, int playerIndex);
extern int vaCollLineFix_Metropolis(const float *from, const float *to, int mask,
                                    int a, int b);
extern void vaFastDecTimeShort_Metropolis(short *timer);
extern void vaSoundMobyPlayFunc_Metropolis(int id, int flags, void *moby);
extern int mobyHasOClass18ab_Metropolis(unsigned char *p, void *moby);
extern void playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(
    unsigned char *p, int mode);
extern void playerTransitionAnim_Metropolis(unsigned char *p, int seq, int a,
                                            int b, float blend);
extern int playerResolveWeaponSwitchAnimSeq_Metropolis(unsigned char *p, int mode);
extern void playerBeginWeaponSwitch_Metropolis(unsigned char *p, int slot);
extern int playerWeaponEventQueueHasReadyEvent_Metropolis(void *queue, int a,
                                                          int b, int c);

extern unsigned char g_obfStoreA[];         /* 0x3b6fe0 -- stride 255, mod 510 */
extern unsigned char g_obfStoreB[];         /* 0x3a1200 -- stride 209, mod 418 */
extern unsigned char g_playerControlOpts[]; /* 0x1a5a34, one byte per player index */
extern unsigned char g_weaponClassTable[];  /* 0x3ad858, 44-byte rows */

#define P_MOVE_TILT       0x00E0
#define P_WEAPON_MOBY     0x0450
#define P_HELD_GUARD      0x046A
#define P_WEAPON_PHASE    0x0474
#define P_WEAPON_ID       0x0478
#define P_PAD_RING_BITS   0x0460
#define P_CHARGE_FRAMES   0x0628
#define P_SEQ_BUSY        0x061C
#define P_SWING_ANCHOR    0x0730
#define P_LOCKOUT_A       0x0748
#define P_LOCKOUT_B       0x0754
#define P_GROUND_SPEED    0x02AC
#define P_STATE_TIMER     0x02F0
#define P_LADDER_FLAG     0x02D0
#define P_JUMP_BLOCK      0x0320
#define P_FIRE_BLOCK      0x0332
#define P_LOOK_PACK       0x0338
#define P_WRENCH_SUB      0x02D8
#define P_LAND_GUARD      0x0378
#define P_QUICK_SELECT    0x0470
#define P_MARKER_A        0x19E4   /* primary state   -- store A, step 5 */
#define P_MARKER_B        0x19E6   /* secondary state -- store A, step 5 */
#define P_SWITCH_HOLD     0x1A05
#define P_SWITCH_BUSY     0x1A07
#define P_FIRE_GUARD      0x1A0C
#define P_SWITCH_DONE     0x1A0D
#define P_IS_LOCAL        0x1A14
#define P_EVENT_QUEUE     0x1A40   /* store B, step 3, divide */
#define P_SWING_TARGET    0x107C
#define P_ASSIST_MODE     0x1310
#define P_CHARGE_TIER     0x14E4
#define P_WRENCH_COMBO    0x14AC
#define P_HEAVY_FLAG      0x14AE
#define P_ORB_VALID       0x15EE
#define P_MOD_FLAGS       0x18D4
#define P_SWING_ORIGIN    0x18F0
#define P_ANIM_SEQ_ID     0x2448
#define P_AIM_BLEND       0x2468
#define P_JUMP_REARM      0x24A0
#define P_TARGET_ENABLE   0x24FE
#define P_SWITCH_PENDING  0x24FF
#define P_IDLE_BLOCK      0x2500
#define P_CARRIED_FLAG    0x251C
#define P_MOBY            0x2524
#define P_PAD_BLOCK       0x2534
#define P_PLAYER_INDEX    0x2544

#define CLASS_MIN_CHARGE  16
#define CLASS_BASE_CHARGE 12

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
        buf[i] = g_obfStoreB[((row + step) & 7) * 209 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return (unsigned short)(hi / (((value ^ hi) << 16) + 1));
}

/* The four-term "assist is engaged" predicate, written out three times in the original
 * with identical instructions. */
static int assistEngaged(unsigned char *p)
{
    if (decodeA5(p + P_MARKER_A) == 1) {
        return 1;
    }
    if (decodeA5(p + P_MARKER_A) == 0x1D) {
        return 1;
    }
    if (p[P_TARGET_ENABLE] != 0) {
        return 1;
    }
    return p[P_IDLE_BLOCK] != 0;
}

/* playerTryHandleWeaponFireInput  2114 instructions
 * contract : (unsigned char *p) -> int   (non-zero if the state changed)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the wrench path's three exits all store `p[+0x24fe]` and fall to the tail
 *            rather than returning; that is reconstructed from the `beqz $0` shape and is
 *            the reason the function cannot be written without a tail label
 *
 * Reads the fire input for the equipped weapon and, if a gate chain passes, changes state.
 *
 * ## THE RETURN VALUE IS A TIMER COMPARISON, NOT A FLAG
 *
 * `$21` holds `p->+0x2f0` sampled at entry and the epilogue is `slt $2, p->+0x2f0, $21`.
 * So the function reports "did the state change" by observing that the **state timer went
 * backwards** -- it never tracks whether it called the setter. Every early exit instead
 * writes a literal 0 into `$2` and branches past the `slt`.
 *
 * That is worth stating plainly: two different paths can call the state setter and this
 * function still returns 0 if the setter declined.
 *
 * ## Four weapon paths, dispatched by a compare chain that is NOT a jump table
 *
 * `10` (wrench), `6`/`12`, `11`, and everything else. GCC emitted `beq`/`slti`/`beq`
 * rather than a table because the values are sparse -- and the `6` and `12` arms share one
 * target, so the two `beq`s both carry `$9 = p + 0x19e4` in their delay slots.
 *
 * ## An alternate-controls remap folds one pad bit into another
 *
 * `g_playerControlOpts[index] != 0` makes `bits & 0x20` also set `bits | 8` -- the ring
 * mask is rewritten once at entry and every later `vaPadRingBitsOn` sees the merged value.
 * A single `movn` does it, so the untouched case costs nothing.
 *
 * ## THE CHARGE GATE IS A WEAPON-CLASS TABLE AT 0x3ad858, 44-BYTE ROWS
 *
 * `&table[p->+0x107c * 44]`, with `[16]` an integer minimum charge and `[12]` an integer
 * base. Both are `cvt.s.w`-converted before comparison against the float `+0x628`, so the
 * table stores frames as integers and the accumulator is a float.
 *
 * ## CHARGE BUYS A LONGER INPUT WINDOW, SATURATING AT FIFTEEN FRAMES
 *
 * `((int)+0x628 - base) * 2`, floored at 1 and **capped back to 15** when it reaches 16 --
 * via `movz $5,$9,$3` on `slti $5,16`. That value is `vaPadRingBitsOn`'s second argument,
 * which is a **lookback depth in frames** (see `va/dispatch_and_input.c`), not an opcode.
 *
 * So a longer charge widens the window in which the release press still counts: two frames
 * of window per frame of charge, saturating at fifteen. Every constant passed to that
 * function anywhere in the overlay is a small frame count (3, 5, 8, 10, 14, 15, 18), which
 * is the cross-check.
 *
 * ## A dead comparison against a register the branch already proved zero
 *
 * `slt $2, $3, $8` where `$3 = p[+0x46a]` and the only way to reach it is
 * `bnezl $3, tail`. The compiler reused the loaded register instead of `$0`. It must be
 * reproduced as written; `$0` would assemble to different bytes.
 *
 * ## The release threshold is 0.1 or 0.57 depending on one byte, then 0.57 again
 *
 * `p[+0x14ae]` picks `0.57f` over `0.1f` for the speed test. If that test fails and the
 * primary state is 8, the *same* `0.57f` is tested again from a fresh `lui`/`ori` pair.
 * Two independent materialisations of one constant -- so the source has two literals, not
 * a shared variable.
 *
 * ## Charge-cancel thresholds are per-state and one of them is tier-dependent
 *
 * State `0xe` cancels above 32 frames; state `0xb` above 18 frames normally and 20 frames
 * when `+0x14e4 == 3`. The 18/20 pair is spelled as two separate decodes of `+0x19e4`
 * against the same `0xb`, once with `bnel` and once with `beql` on the tier -- the source
 * almost certainly had one `if` with an `? :`, but the emitted form decodes twice.
 *
 * ## `+0x1a40` is both a struct and an obfuscated field
 *
 * It is passed as `&queue` to `playerWeaponEventQueueHasReadyEvent`, and its first byte is
 * the marker for a store-B divide-layer field whose low halfword's **sign bit** gates the
 * tail block (`sll 16` then `bgezl`). One address, two readings.
 *
 * ## The 6/12 path runs two collision line-fixes back to back
 *
 * `vaCollLineFix(+0x18f0, +0x730, 34, ...)` then `vaCollLineFix(+0xe0, +0x730, 2, ...)` --
 * the same destination, two source points and two masks. Both must pass.
 */
int playerTryHandleWeaponFireInput_Metropolis(unsigned char *p)
{
    unsigned char *pad;
    unsigned char *weaponMoby;
    unsigned char *cls;
    int timerAtEntry;
    int ringBits;
    int index;
    int code;
    int mask;
    int result;
    unsigned int prim;
    unsigned int sec;
    float threshold;
    int scratch[4];

    if (p[P_FIRE_GUARD] != 0) {
        if (*(int *)(p + P_WEAPON_ID) != 10) {
            return 0;
        }
        if (*(short *)(p + P_WRENCH_SUB) != 1) {
            return 0;
        }
    }
    if (*(void **)(p + P_WEAPON_MOBY) == 0) {
        return 0;
    }
    if (p[P_HELD_GUARD] != 0) {
        return 0;
    }
    if (*(int *)(p + P_WEAPON_PHASE) != 2) {
        return 0;
    }

    index = *(int *)(p + P_PLAYER_INDEX);
    pad = *(unsigned char **)(p + P_PAD_BLOCK);
    ringBits = *(int *)(p + P_PAD_RING_BITS);
    if (g_playerControlOpts[index] != 0 && (ringBits & 0x20)) {
        ringBits |= 8;
    }
    timerAtEntry = *(int *)(p + P_STATE_TIMER);

    if (*(int *)(p + P_WEAPON_ID) == 10) {
        /* ---- wrench ---------------------------------------------------------- */
        if (p[P_LAND_GUARD] != 0) {
            goto tail;
        }
        sec = decodeA5(p + P_MARKER_B);
        if (sec == 0 || sec == 1) {
            goto wrenchSwing;
        }
        if (sec != 4) {
            goto chargeRelease;
        }
        if (p[P_WRENCH_COMBO] == 0) {
            goto chargeRelease;
        }

    wrenchSwing:
        if (!vaPadRingBitsOn_Metropolis(ringBits, 10, scratch, pad)) {
            goto tail;
        }
        if (*(short *)(p + P_JUMP_BLOCK) != 0) {
            goto tail;
        }
        weaponMoby = *(unsigned char **)(p + P_WEAPON_MOBY);
        if (weaponMoby == 0) {
            goto tail;
        }
        if (!mobyHasOClass18ab_Metropolis(p, weaponMoby)) {
            goto tail;
        }
        if (weaponMoby[0x20] != 0) {
            goto tail;
        }
        if (p[P_TARGET_ENABLE] != 0) {
            goto tail;
        }

        mask = padMapMaskForControlScheme_Metropolis(8, index);
        if (!(*(int *)(pad + 416) & mask)) {
            if (!assistEngaged(p)) {
                goto swingRelease;
            }
            if (*(int *)(p + P_STATE_TIMER) < 21
                && g_playerControlOpts[index] != 1) {
                goto swingRelease;
            }
        }

        result = 0;
        if (assistEngaged(p)) {
            if (!(*(int *)(p + P_STATE_TIMER) < 21)
                || *(int *)(p + P_ASSIST_MODE) == 1) {
                result = 1;
            }
        }

        if (result != 0 && p[P_IS_LOCAL] != 0) {
            playerTransitionAnim_Metropolis(p, 26, 0, 0, 3.0f);
            p[P_TARGET_ENABLE] = (unsigned char)result;
            goto tail;
        }
        if (*(void **)(p + P_CARRIED_FLAG) != 0) {
            playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(p, 0);
            p[P_TARGET_ENABLE] = (unsigned char)result;
            goto tail;
        }
        (*(void (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 0x34))(p, 21, 1, 0, 1);
        p[P_TARGET_ENABLE] = (unsigned char)result;
        goto tail;

    swingRelease:
        (*(void (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 0x34))(p, 19, 1, 0, 1);
        goto tail;

    chargeRelease:
        prim = decodeA5(p + P_MARKER_A);
        if (prim == 7 || prim == 9 || prim == 8 || prim == 6) {
            goto chargeTimerGate;
        }
        if (decodeA5(p + P_MARKER_A) == 0xE
            && *(float *)(p + P_CHARGE_FRAMES) > 32.0f) {
            goto chargeTimerGate;
        }
        if (decodeA5(p + P_MARKER_A) == 0xB
            && *(int *)(p + P_CHARGE_TIER) != 3
            && *(float *)(p + P_CHARGE_FRAMES) > 18.0f) {
            goto chargeTimerGate;
        }
        if (decodeA5(p + P_MARKER_A) == 0xB
            && *(int *)(p + P_CHARGE_TIER) == 3
            && *(float *)(p + P_CHARGE_FRAMES) > 20.0f) {
            goto chargeTimerGate;
        }
        if (decodeA5(p + P_MARKER_A) == 0x2C) {
            goto chargeTimerGate;
        }
        if (decodeA5(p + P_MARKER_A) != 0x11) {
            goto secondaryGate;
        }

    chargeTimerGate:
        if (*(int *)(p + P_STATE_TIMER) < 11) {
            goto secondaryGate;
        }
        code = 14;
        if (decodeA5(p + P_MARKER_A) == 0xB) {
            code = 18;
        } else if (decodeA5(p + P_MARKER_A) == 0xE) {
            code = 18;
        }
        if (!vaPadRingBitsOn_Metropolis(ringBits, code, 0, pad)) {
            goto tail;
        }
        threshold = (p[P_HEAVY_FLAG] != 0) ? 0.57f : 0.1f;
        if (*(float *)(p + P_GROUND_SPEED) > threshold) {
            goto releaseFast;
        }
        if (decodeA5(p + P_MARKER_A) == 8
            && *(float *)(p + P_GROUND_SPEED) > 0.57f) {
            goto releaseFast;
        }
        (*(void (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 0x34))(p, 19, 1, 0, 1);
        goto tail;

    releaseFast:
        (*(void (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 0x34))(p, 20, 1, 0, 1);
        goto tail;

    secondaryGate:
        if (decodeA5(p + P_MARKER_B) != 6) {
            goto tail;
        }
        cls = &g_weaponClassTable[*(short *)(p + P_SWING_TARGET) * 44];

        if (decodeA5(p + P_MARKER_A) == 0x15
            && !(*(int *)(p + P_STATE_TIMER) < 31)
            && p[P_HELD_GUARD] == 0) {
            if (*(int *)(p + P_SEQ_BUSY) != 0) {
                goto tail;
            }
            if ((float)*(int *)(cls + CLASS_MIN_CHARGE)
                <= *(float *)(p + P_CHARGE_FRAMES)) {
                mask = padMapMaskForControlScheme_Metropolis(8, index);
                if (*(int *)(pad + 416) & mask) {
                    if (vaPadRingBitsOn_Metropolis(ringBits, 15, 0, pad)) {
                        if (*(void **)(p + P_CARRIED_FLAG) != 0) {
                            playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(
                                p, 0);
                            goto tail;
                        }
                        (*(void (**)(unsigned char *, int, int, int, int))(
                            *(unsigned char **)(p + 0x14) + 0x34))(p, 21, 1, 0, 1);
                        goto tail;
                    }
                }
            }
        }

        if (*(int *)(p + P_SEQ_BUSY) != 0) {
            goto tail;
        }
        if (p[P_HELD_GUARD] != 0) {
            goto tail;
        }
        if (!((float)*(int *)(cls + CLASS_MIN_CHARGE)
              <= *(float *)(p + P_CHARGE_FRAMES))) {
            goto tail;
        }
        code = ((int)*(float *)(p + P_CHARGE_FRAMES)
                - *(int *)(cls + CLASS_BASE_CHARGE)) * 2;
        /* the `$3` here is `p[+0x46a]`, which the branch above proved zero */
        if (!((int)p[P_HELD_GUARD] < code)) {
            code = 1;
        }
        if (!(code < 16)) {
            code = 15;
        }
        if (!vaPadRingBitsOn_Metropolis(ringBits, code, 0, pad)) {
            goto tail;
        }
        mask = padMapMaskForControlScheme_Metropolis(8, index);
        if (*(int *)(pad + 416) & mask) {
            if (*(void **)(p + P_CARRIED_FLAG) != 0) {
                playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(p, 0);
                goto tail;
            }
            (*(void (**)(unsigned char *, int, int, int, int))(
                *(unsigned char **)(p + 0x14) + 0x34))(p, 21, 1, 0, 1);
            goto tail;
        }
        (*(void (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 0x34))(p, 19, 1, 0, 1);
        goto tail;

    } else if (*(int *)(p + P_WEAPON_ID) == 11) {
        /* ---- swingshot ------------------------------------------------------- */
        code = (*(short *)(p + 0x2DE) != 0) ? 8 : 5;

        sec = decodeA5(p + P_MARKER_B);
        if (sec == 0 || sec == 1 || sec == 0xC || sec == 4 || sec == 2
            || sec == 0x1E) {
            goto swingFire;
        }
        if (decodeA5(p + P_MARKER_B) == 5) {
            goto swingFire;
        }
        if (decodeA5(p + P_MARKER_A) == 0x1D) {
            goto swingFire;
        }
        if (decodeA5(p + P_MARKER_A) == 0x7D) {
            goto swingFire;
        }
        if (p[P_TARGET_ENABLE] == 0) {
            goto tail;
        }

    swingFire:
        if (!vaPadRingBitsOn_Metropolis(ringBits, code, 0, pad)) {
            if (!(*(int *)(pad + 416) & ringBits)) {
                goto tail;
            }
            if (*(int *)(p + P_QUICK_SELECT) < 16) {
                goto tail;
            }
        }
        if (p[P_ORB_VALID] == 0) {
            goto tail;
        }
        if (*(short *)(p + P_FIRE_BLOCK) != 0) {
            goto tail;
        }
        if (decodeA5(p + P_MARKER_A) == 0x2B) {
            goto tail;
        }
        (*(void (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 0x34))(p, 43, 1, 0, 1);
        goto tail;

    } else if (*(int *)(p + P_WEAPON_ID) == 6
               || *(int *)(p + P_WEAPON_ID) == 12) {
        /* ---- grapple-class gadgets ------------------------------------------- */
        if (decodeA5(p + P_MARKER_A) != 0x22 && p[P_SWITCH_BUSY] == 0) {
            p[P_SWITCH_PENDING] = 0;
            goto gadgetFire;
        }
        if (p[P_SWITCH_PENDING] != 0) {
            p[P_SWITCH_PENDING] = 0;
            goto gadgetFire;
        }
        if (*(float *)(p + P_SWING_ORIGIN) == 0.0f) {
            p[P_SWITCH_PENDING] = 0;
            goto gadgetFire;
        }
        if (!vaCollLineFix_Metropolis((const float *)(p + P_SWING_ORIGIN),
                                      (const float *)(p + P_SWING_ANCHOR),
                                      34, 0, 0)) {
            goto gadgetFire;
        }
        if (!vaCollLineFix_Metropolis((const float *)(p + P_MOVE_TILT),
                                      (const float *)(p + P_SWING_ANCHOR),
                                      2, 0, 0)) {
            goto gadgetFire;
        }

        if (decodeA5(p + P_MARKER_A) == 0x22) {
            (*(void (**)(unsigned char *, int, int, int, int))(
                *(unsigned char **)(p + 0x14) + 0x34))(p, 0, 1, 0, 1);
            result = 1;
        } else if (*(int *)(p + P_LOCKOUT_A) != 0) {
            *(int *)(p + P_LOCKOUT_B) = 1;
            p[P_SWITCH_BUSY] = 0;
            p[P_SWITCH_HOLD] = 0;
            result = 1;
        } else {
            if (decodeA5(p + P_MARKER_A) == 0
                && (*(unsigned char **)(p + P_MOBY))[0x43]
                       == *(int *)(p + P_ANIM_SEQ_ID)) {
                playerTransitionAnim_Metropolis(
                    p, playerResolveWeaponSwitchAnimSeq_Metropolis(p, 0), 0, 0,
                    -2.0f);
                p[P_SWITCH_BUSY] = 0;
            } else {
                p[P_SWITCH_BUSY] = 0;
            }
            p[P_SWITCH_HOLD] = 0;
            result = 1;
        }
        p[P_SWITCH_DONE] = 0;
        p[P_SWITCH_PENDING] = (unsigned char)result;

    gadgetFire:
        if (decodeA5(p + P_MARKER_A) == 0x1D) {
            goto tail;
        }
        if (p[P_TARGET_ENABLE] != 0) {
            goto tail;
        }
        if (p[P_SWITCH_BUSY] != 0) {
            goto tail;
        }
        if (decodeA5(p + P_MARKER_A) == 0x22) {
            goto tail;
        }

        result = playerWeaponEventQueueHasReadyEvent_Metropolis(
            p + P_EVENT_QUEUE, 0, 1, 0);
        if (result != 8) {
            if (result == 4) {
                vaSoundMobyPlayFunc_Metropolis(1, 0,
                                               *(void **)(p + P_WEAPON_MOBY));
            }
            goto tail;
        }
        if (decodeA5(p + P_MARKER_B) == 0xC) {
            goto gadgetCancel;
        }
        if (decodeA5(p + P_MARKER_B) == 0) {
            goto gadgetCancel;
        }
        if (decodeA5(p + P_MARKER_A) == 3) {
            goto gadgetCancel;
        }
        if (decodeA5(p + P_MARKER_B) == 1
            && *(float *)(p + P_AIM_BLEND) < 0.7f) {
            goto gadgetCancel;
        }
        playerBeginWeaponSwitch_Metropolis(p, -1);
        p[P_SWITCH_DONE] = 1;
        goto tail;

    gadgetCancel:
        (*(void (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 0x34))(p, 34, 1, 0, 1);
        goto tail;
    }

tail:
    if (*(int *)(p + P_STATE_TIMER) != timerAtEntry) {
        return *(int *)(p + P_STATE_TIMER) < timerAtEntry;
    }
    if ((short)decodeB3Div(p + P_EVENT_QUEUE) >= 0) {
        return *(int *)(p + P_STATE_TIMER) < timerAtEntry;
    }
    if (*(int *)(p + P_MOD_FLAGS) != 15) {
        return *(int *)(p + P_STATE_TIMER) < timerAtEntry;
    }
    if (assistEngaged(p)) {
        return *(int *)(p + P_STATE_TIMER) < timerAtEntry;
    }
    if (*(long long *)(p + P_LOOK_PACK) & 0x0000FFFFFFFF0000LL) {
        return *(int *)(p + P_STATE_TIMER) < timerAtEntry;
    }

    vaFastDecTimeShort_Metropolis((short *)(p + P_JUMP_REARM));
    if (*(short *)(p + P_JUMP_REARM) != 0
        && *(short *)(p + P_JUMP_BLOCK) == 0
        && p[P_LAND_GUARD] == 0) {

        sec = decodeA5(p + P_MARKER_B);
        result = 0;
        if (sec == 0 || sec == 1 || sec == 0xC) {
            result = 1;
        } else if (sec == 2) {
            result = (*(int *)(p + P_LADDER_FLAG) != 0);
        } else if (decodeA5(p + P_MARKER_B) == 4) {
            result = (*(int *)(p + P_LADDER_FLAG) != 0);
        }

        if (result) {
            mask = padMapMaskForControlScheme_Metropolis(8, index);
            if (*(int *)(pad + 420) & mask) {
                (*(void (**)(unsigned char *, int, int, int, int))(
                    *(unsigned char **)(p + 0x14) + 0x34))(p, 125, 1, 0, 1);
            }
        }
    }

    mask = padMapMaskForControlScheme_Metropolis(8, index);
    if (*(int *)(pad + 420) & mask) {
        *(short *)(p + P_JUMP_REARM) = 30;
    }
    return *(int *)(p + P_STATE_TIMER) < timerAtEntry;
}
