/* Guarded weapon ammo consumption and pending weapon effect layers (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerHasWeaponUpgradeBit_Metropolis(unsigned char *p, int weaponId);
extern int playerGetGuardedWeaponAmmo_Metropolis(unsigned char *p, int weaponId);
extern void playerResolvePendingWeaponSwitch_Metropolis(unsigned char *p);
extern void mobyAnimLayerStartDirect_Metropolis(void *moby, void *layer, int seq,
                                                int flag, int mode, int extra);
extern void mobyAnimLayerAdvanceAndBuildPose_Metropolis(void *moby, void *layer);
extern void mobyDetachAndClearManipulatorSlot_Metropolis(void *moby, void **slot);
extern void dampFloatTowardTarget_Metropolis(float *cur, float target,
                                             float rate);
extern float angleAddWrapPi_Metropolis(float a, float b);
extern void vecTransformByMatrix3_Metropolis(float *dst, const float *src,
                                             const float *m);
extern int vaPadRingBitsOn_Metropolis(int a, int b, int c, void *pad);
extern int playerGetEquippedWeaponSlot_Metropolis(unsigned char *p);

extern unsigned char g_obfStoreA[];     /* 0x3b6fe0 */
extern unsigned char g_obfStoreB[];     /* 0x3a1200 -- stride 209, mod 418 */
extern unsigned int g_obfSalt;          /* 0x248048 */
extern unsigned char g_weaponClasses[]; /* 0x3ba090, 128-byte entries */
extern unsigned char *g_matchConfig;    /* *(0x2417c0) */

#define P_TILT          0x00B0
#define P_BASIS         0x0380   /* p + 896 */
#define P_BASIS_W       0x03B0   /* p + 944 */
#define P_BASIS_TILT    0x03C0   /* p + 960 */
#define P_BASIS_ANGLE   0x03C8
#define P_QUAD_BLOCK    0x03E4
#define P_SWAY_MODE     0x0474
#define P_WEAPON_ID     0x0478
#define P_EFFECT_LAYERS 0x0748   /* p + 1864, two pointers */
#define P_LAYER_PHASE   0x0754
#define P_ANGLE_SRC     0x0858
#define P_ANGLE_CUR     0x0908
#define P_SPACE_KIND    0x1310
#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6
#define P_LAYER_BLOCK   0x1A05
#define P_SPACE_MODE    0x1A06
#define P_SWITCH_PEND   0x1A07
#define P_IS_LOCAL      0x1A14
#define P_GUARDED_AMMO  0x1A52   /* one obfuscated halfword per weapon, store B */
#define P_LAYER_SEQ     0x2448
#define P_LAYER_WEAPON  0x244C
#define P_MOBY          0x2524
#define P_LINK          0x2530
#define P_PAD_BLOCK     0x2534
#define P_AIM_BASIS     0x23C0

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

static unsigned int decodeB3Div(const unsigned char *field)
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
    return hi / (((value ^ hi) << 16) + 1);
}

static void encodeB3Div(unsigned char *field, short value)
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
        *field = ++g_obfStoreB[0];
    } else {
        unsigned char old = *field;
        *field = g_obfStoreB[1];
        g_obfStoreB[1] = old;
    }

    marker = *field;
    raw = ((unsigned int)value << 16) | ((unsigned int)value & 0xFFFF);
    key = *(unsigned int *)&g_obfStoreB[((address * g_obfSalt) % 418) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = raw ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        g_obfStoreB[((row + step) & 7) * 209 + marker + 1] = buf[i];
    }
}

/* playerTryConsumeGuardedWeaponAmmo  303 instructions
 * contract : (unsigned char *p, int weaponId, int amount) -> int ok
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Draws `amount` from the obfuscated per-weapon budget at `+0x1a52 + weaponId`,
 * refilling to the class maximum when it empties.
 *
 * ## THE MODULUS PREDICTION IS CONFIRMED: stride 209 uses modulus 418
 *
 * Its inline writer computes `(address * salt) % 418` against the 209-stride store.
 * Batch thirty-four predicted `2 * stride` from two samples (255/510 and 129/258); this
 * is the third and it matches. The relation is now established for three of the five
 * stores, and 193 -> 386 is the only one still unobserved.
 *
 * ## A non-local player always succeeds
 *
 * `+0x1a14 == 0` returns **1** without touching the budget. So the accounting exists
 * only on the owning machine and remote players are never debited -- which is what makes
 * the field worth obfuscating in the first place.
 *
 * ## `weaponId == -1` means "the equipped one", via the fall-through branch idiom
 *
 * `beql $17, -1` targets its own fall-through, so the delay slot's `lw $17, +0x478`
 * runs only on the sentinel. Sixth sighting of that shape, and the first on an integer
 * compare rather than a float one.
 *
 * ## A class maximum of zero means unlimited
 *
 * `entry->+0x1e == 0` returns 1 immediately. The same halfword is what the refill
 * writes back, so "no maximum" and "refill to zero" are distinguished only by this
 * early return.
 *
 * ## The field is decoded three times and written twice
 *
 * Decode to compare against `amount`; decode to compute `value - amount`; write; decode
 * again to test for zero; write the maximum. Five full gathers of one field in one
 * function -- and the third decode reads back what the first write just stored rather
 * than reusing the register.
 *
 * ## The refill is gated on the match config, and the gate returns success
 *
 * `g_matchConfig->+0x19b == 0` returns 1 with the budget left at whatever the
 * subtraction produced. So disabling the refill does not disable the spend.
 *
 * ## The zero test is `bgtz` on a halfword shifted left 16
 *
 * `sll $2,$2,0x10; bgtz` -- testing the sign and non-zeroness of the low halfword
 * without sign-extending it back. A negative remainder therefore also triggers the
 * refill, which an `> 0` on a sign-extended value would too, but a `!= 0` would not.
 */
int playerTryConsumeGuardedWeaponAmmo_Metropolis(unsigned char *p, int weaponId,
                                                 int amount)
{
    unsigned char *entry;
    unsigned char *field;
    short value;

    if (p[P_IS_LOCAL] == 0) {
        return 1;
    }
    if (weaponId == -1) {
        weaponId = *(int *)(p + P_WEAPON_ID);
    }

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    if (*(short *)(entry + 30) == 0) {
        return 1;
    }

    field = p + P_GUARDED_AMMO + weaponId;

    if ((short)decodeB3Div(field) < (short)amount) {
        return 0;
    }

    value = (short)((short)decodeB3Div(field) - (short)amount);
    encodeB3Div(field, value);

    if (*(signed char *)(g_matchConfig + 411) == 0) {
        return 1;
    }

    if ((short)decodeB3Div(field) > 0) {
        return 1;
    }

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    encodeB3Div(field, *(short *)(entry + 30));
    return 1;
}

/* playerUpdatePendingWeaponEffectLayers  303 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Advances the two weapon effect animation layers, fading them out or starting a new
 * sequence, then rebuilds the aim basis.
 *
 * ## A FIVE-GATE CHAIN WHOSE OUTCOME CHANGES NOTHING
 *
 * The tail runs `+0x3e4 == 0`, `+0x1310 == 1`, `vaPadRingBitsOn(40, 2, 0, pad)`,
 * `playerGetEquippedWeaponSlot != 10`, and `decodeA5(+0x19e4) == 0x10`. Every failing
 * branch is a branch-likely whose delay slot loads `$f12 = +0x908` and whose target is
 * the `jal angleAddWrapPi` -- **the same instruction the passing path reaches**, having
 * loaded the same register from the same address.
 *
 * So all six paths perform an identical call with identical arguments. The gates are not
 * dead (two of them are calls with their own effects, and one is a forty-instruction
 * decode), but their *results* do not reach anything.
 *
 * This is the shape to be careful with: it is not removable -- the calls and the decode
 * are real instructions -- and it is not expressible as a plain `if` chain either, since
 * every arm has the same body. Reconstruct it as written.
 *
 * ## A layer reaching zero weight returns from the whole function
 *
 * `layer->+0x08 == 0.0f` detaches the manipulator slot and **returns**, abandoning the
 * second layer and the entire basis rebuild. An exact float compare against zero, so it
 * only fires on the frame the damp lands precisely -- which `dampFloatTowardTarget` is
 * built to do.
 *
 * ## The fade rate depends on a three-valued phase field
 *
 * `+0x754` of 2 damps toward **0.0** at 0.25, any other non-zero toward 0.0 at 0.07,
 * and zero damps toward **1.0** at 0.2 -- the target is the third argument, not a
 * property of the rate. So one field selects fade-out speed and fade-in direction, and the value 2 is
 * set by the 6-or-12 weapon test through another fall-through-target branch-likely.
 *
 * ## The sequence comes from `+0x0e` or `+0x10` of the class entry
 *
 * `+0x19e6` decoding to 0x0c selects `+0x10`; everything else uses `+0x0e`. Both are
 * reached through a *separate* `playerHasWeaponUpgradeBit` resolve -- the redirect is
 * done twice rather than the entry pointer being kept.
 *
 * ## The basis rebuild has three sources
 *
 * Local with space kind 1 or 2: copy four quadwords from the link's `+0x380`. Non-local:
 * assemble from the player's own `+0x23b0` block. Space kind outside 1..2: take the
 * moby's matrix and run `vecTransformByMatrix3` on it. Only the third path touches
 * `+0x3b0`, and it writes a whole zero quadword before storing 1.0 into its first word.
 *
 * ## The final angle wrap is skipped when a movement space is active
 *
 * `+0x1a06 != 0` returns before `+0x3c8` is updated, but *after* `+0x3c0` has been
 * written from `+0xb0`. So the tilt copy is unconditional and the angle is not.
 */
void playerUpdatePendingWeaponEffectLayers_Metropolis(unsigned char *p)
{
    void **layers = (void **)(p + P_EFFECT_LAYERS);
    unsigned char *entry;
    unsigned char *layer;
    unsigned char *moby;
    float angle;
    int weapon;
    int seq;
    int i;

    if (p[P_SWITCH_PEND] != 0 && p[P_LAYER_BLOCK] != 0
        && !playerGetGuardedWeaponAmmo_Metropolis(p, -1)) {
        playerResolvePendingWeaponSwitch_Metropolis(p);
    }

    for (i = 0; i < 2; i++) {
        layer = (unsigned char *)layers[i];
        if (layer == 0) {
            continue;
        }

        weapon = (*(int *)(p + P_SWAY_MODE) == 2)
                     ? *(int *)(p + P_WEAPON_ID) : -1;

        if (weapon == *(int *)(p + P_LAYER_WEAPON)) {
            entry = g_weaponClasses + weapon * 128;
            if (playerHasWeaponUpgradeBit_Metropolis(p, weapon)) {
                entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
            }
            seq = *(short *)(entry + 14);

            if (decodeA5(p + P_MARKER_B) == 0x0C) {
                entry = g_weaponClasses + weapon * 128;
                if (playerHasWeaponUpgradeBit_Metropolis(p, weapon)) {
                    entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
                }
                seq = *(short *)(entry + 16);
            }

            if (seq != -1 && ((unsigned char *)layers[i])[35] != seq) {
                *(int *)(p + P_LAYER_SEQ) = seq;
                mobyAnimLayerStartDirect_Metropolis(
                    *(void **)(p + P_MOBY), layers[i], seq, 0, 8, 0);
            }
        }

        mobyAnimLayerAdvanceAndBuildPose_Metropolis(*(void **)(p + P_MOBY),
                                                    layers[i]);

        if (*(int *)(p + P_LAYER_PHASE) != 0) {
            if (*(int *)(p + P_LAYER_PHASE) == 2) {
                dampFloatTowardTarget_Metropolis(
                    (float *)((unsigned char *)layers[i] + 8), 0.0f, 0.25f);
            } else {
                dampFloatTowardTarget_Metropolis(
                    (float *)((unsigned char *)layers[i] + 8), 0.0f,
                    0.070000000f);
            }
            if (*(float *)((unsigned char *)layers[i] + 8) == 0.0f) {
                mobyDetachAndClearManipulatorSlot_Metropolis(
                    *(void **)(p + P_MOBY), &layers[i]);
                return;
            }
            continue;
        }

        dampFloatTowardTarget_Metropolis(
            (float *)((unsigned char *)layers[i] + 8), 1.0f, 0.2f);

        if ((((unsigned char *)layers[i])[5] & 2) == 0) {
            continue;
        }
        if (p[P_LAYER_BLOCK] != 0) {
            continue;
        }

        *(int *)(p + P_LAYER_PHASE) = 1;
        weapon = (*(int *)(p + P_SWAY_MODE) == 2)
                     ? *(int *)(p + P_WEAPON_ID) : -1;
        if (weapon == 6 || weapon == 12) {
            *(int *)(p + P_LAYER_PHASE) = 2;
        }
        *(int *)((unsigned char *)layers[i] + 40) = 0;
        p[P_SWITCH_PEND] = 0;
        return;
    }

    if (*(short *)(p + P_QUAD_BLOCK) == 0
        && *(int *)(p + P_SPACE_KIND) == 1
        && vaPadRingBitsOn_Metropolis(40, 2, 0, *(void **)(p + P_PAD_BLOCK))
        && playerGetEquippedWeaponSlot_Metropolis(p) != 10) {
        (void)decodeA5(p + P_MARKER_A);
    }
    angle = angleAddWrapPi_Metropolis(*(float *)(p + P_ANGLE_CUR),
                                      *(float *)(p + P_ANGLE_SRC));

    if (*(int *)(p + P_SPACE_KIND) < 3 && *(int *)(p + P_SPACE_KIND) > 0) {
        if (p[P_IS_LOCAL] != 0) {
            unsigned char *link = *(unsigned char **)(p + P_LINK);

            *(long long *)(p + P_BASIS) = *(long long *)(link + P_BASIS);
            *(long long *)(p + P_BASIS + 8) = *(long long *)(link + P_BASIS + 8);
            *(long long *)(p + P_BASIS + 16) =
                *(long long *)(link + P_BASIS + 16);
            *(long long *)(p + P_BASIS + 24) =
                *(long long *)(link + P_BASIS + 24);
            *(long long *)(p + P_BASIS + 32) =
                *(long long *)(link + P_BASIS + 32);
            *(long long *)(p + P_BASIS + 40) =
                *(long long *)(link + P_BASIS + 40);
            *(long long *)(p + P_BASIS_W) = *(long long *)(link + P_BASIS);
            *(long long *)(p + P_BASIS_W + 8) =
                *(long long *)(link + P_BASIS + 8);
            *(long long *)(p + P_BASIS_TILT) = *(long long *)(link + 16);
            *(long long *)(p + P_BASIS_TILT + 8) = *(long long *)(link + 24);
        } else {
            *(long long *)(p + P_BASIS) = *(long long *)(p + P_AIM_BASIS);
            *(long long *)(p + P_BASIS + 8) = *(long long *)(p + P_AIM_BASIS + 8);
            *(long long *)(p + P_BASIS + 16) =
                *(long long *)(p + P_AIM_BASIS + 16);
            *(long long *)(p + P_BASIS + 24) =
                *(long long *)(p + P_AIM_BASIS + 24);
            *(long long *)(p + P_BASIS + 32) =
                *(long long *)(p + P_AIM_BASIS + 32);
            *(long long *)(p + P_BASIS + 40) =
                *(long long *)(p + P_AIM_BASIS + 40);
            *(long long *)(p + P_BASIS_W) = *(long long *)(p + P_AIM_BASIS);
            *(long long *)(p + P_BASIS_W + 8) = *(long long *)(p + P_AIM_BASIS + 8);
            *(long long *)(p + P_BASIS_TILT) = *(long long *)(p + 0x23B0);
            *(long long *)(p + P_BASIS_TILT + 8) = *(long long *)(p + 0x23B8);
        }
    } else {
        moby = *(unsigned char **)(p + P_MOBY);
        *(long long *)(p + P_BASIS) = *(long long *)(moby + 192);
        *(long long *)(p + P_BASIS + 8) = *(long long *)(moby + 200);
        *(long long *)(p + P_BASIS + 16) = *(long long *)(moby + 208);
        *(long long *)(p + P_BASIS + 24) = *(long long *)(moby + 216);
        *(long long *)(p + P_BASIS + 32) = *(long long *)(moby + 224);
        *(long long *)(p + P_BASIS + 40) = *(long long *)(moby + 232);
        *(long long *)(p + P_BASIS_W) = 0;
        *(long long *)(p + P_BASIS_W + 8) = 0;
        *(float *)(p + P_BASIS_W) = 1.0f;
        vecTransformByMatrix3_Metropolis((float *)(p + P_BASIS_W),
                                         (const float *)(p + P_BASIS_W),
                                         (const float *)(p + P_BASIS));
    }

    *(long long *)(p + P_BASIS_TILT) = *(long long *)(p + P_TILT);
    *(long long *)(p + P_BASIS_TILT + 8) = *(long long *)(p + P_TILT + 8);

    if (p[P_SPACE_MODE] != 0) {
        return;
    }
    *(float *)(p + P_BASIS_ANGLE) =
        angleAddWrapPi_Metropolis(*(float *)(p + P_BASIS_ANGLE), angle);
}
