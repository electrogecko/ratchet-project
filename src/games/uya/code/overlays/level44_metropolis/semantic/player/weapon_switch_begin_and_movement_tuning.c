/* Weapon switch initiation and movement tuning refresh (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerHasWeaponUpgradeBit_Metropolis(unsigned char *p, int weaponId);
extern void playerClearWeaponAnimScratch_Metropolis(unsigned char *p);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern int playerTransitionAnim_Metropolis(unsigned char *p, int seq, int mode,
                                           int flag, float blend);
extern void mobyDetachAndClearManipulatorSlot_Metropolis(void *moby, void **slot);
extern void *metropolisRecoveredDirectCall_0046b0a0(void *moby, const void *desc,
                                                    void *arena, int bytes);
extern void mobyAnimLayerStartBlendFromCurrent_Metropolis(void *moby, void *layer,
                                                          int seq, int flag,
                                                          int blend, int mode);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern void dampFloatTowardTarget_Metropolis(float *cur, float target, float rate);
extern void dampFloatTowardTargetWithSnap_Metropolis(float *cur, float *vel,
                                                     float target, float snap,
                                                     float rate, float step);

extern unsigned char g_obfStoreA[];      /* 0x3b6fe0 */
extern unsigned char g_weaponClasses[];  /* 0x3ba090, 128-byte entries */
extern const void *g_layerDescs[2];      /* 0x246268 */

#define P_POSITION      0x00A0
#define P_ANCHOR        0x01D0   /* p + 464 */
#define P_TUNE_A        0x01E0   /* p + 480 */
#define P_TUNE_B        0x01E4   /* p + 484 */
#define P_TUNE_A_TGT    0x01E8   /* p + 488 */
#define P_TUNE_B_TGT    0x01EC   /* p + 492 */
#define P_TUNE_C_TGT    0x01F0   /* p + 496 */
#define P_TUNE_C        0x01F4   /* p + 500 */
#define P_TUNE_C_VEL    0x01F8   /* p + 504 */
#define P_HAS_ANCHOR    0x0216
#define P_STATE_TIMER   0x02F0
#define P_TUNE_BLOCK    0x0374
#define P_SWAY_MODE     0x0474
#define P_WEAPON_ID     0x0478
#define P_EFFECT_LAYERS 0x0748   /* p + 1864 */
#define P_LAYER_PHASE   0x0754
#define P_SWAY_COUNTER  0x10A0
#define P_ARENA         0x2580   /* p + 9600, two 960-byte layer arenas */
#define P_TUNE_SRC      0x2520   /* p->w[9504] */
#define P_LAYER_SEQ     0x2448
#define P_LAYER_WEAPON  0x244C
#define P_MOBY          0x2524
#define P_SWITCH_BLOCK  0x24FD
#define P_STATE_LIMIT   0x14BC
#define P_STATE_GUARD   0x14AE
#define P_TUNE_ALT      0x14C8
#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6
#define P_MARKER_D      0x1A08
#define P_MARKER_F      0x1A0B
#define P_LAYER_FLAGS   0x1A17   /* obfuscated: store A, stride 255, step 3, divide */
#define P_LAYER_BLOCK   0x1A05
#define P_SWITCH_PEND   0x1A07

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

static unsigned int decodeA3Div(const unsigned char *field)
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
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

/* playerBeginWeaponSwitch  329 instructions
 * contract : (unsigned char *p, int weaponId) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Starts a weapon switch: picks the transition animation and blend, then either
 * transitions the body directly or allocates two effect animation layers.
 *
 * ## Six separate `playerHasWeaponUpgradeBit` resolves for four class fields
 *
 * `+0x0c`, `+0x0e`, `+0x10`, `+0x20`, `+0x0b` -- and the redirect through `+0x21` is
 * recomputed before each one. The entry pointer is never kept in a register across two
 * uses. About 130 of the 329 instructions.
 *
 * ## `weaponId == -1` resolves to the equipped weapon, then -1 *or 0* returns
 *
 * `sltiu (weapon + 1), 2` catches both sentinels in one test. So weapon 0 is not a
 * weapon here, which is consistent with the class table's first entry being unused.
 *
 * ## The blend index is a four-way chain with two different fallbacks
 *
 * Class `+0x0b` set -> blend 9, mode 7. Else animation A == 46 -> blend 2. Else weapon
 * 2 -> blend 2; weapon 1 -> blend 5; anything else -> **-1**. Then a separate `movz`
 * converts a negative blend into **11** for the *layer* path only -- the body transition
 * still receives the -1 as a float.
 *
 * So two different meanings for the same computed value, separated by one instruction.
 *
 * ## The direct transition needs three fields clear
 *
 * `+0x19e6` decoding to 0, `+0x1a08` zero and `+0x24fd` zero. All three, and it then
 * sets `+0x754 = 1` and returns without touching the layers. Otherwise the layer path
 * runs -- so the two are alternatives, not stages.
 *
 * ## Animation B of -1 tears both layers down
 *
 * A dedicated two-iteration loop calling `mobyDetachAndClearManipulatorSlot`, separate
 * from the allocation loop below it and reached only by that one comparison.
 *
 * ## Layer 1 is gated on `+0x1a17` decoding to exactly 2
 *
 * The weapon-layer flags field, low byte. Layer 0 has no such gate. And the check is a
 * full step-3 decode inside the loop body, so it runs on the second iteration only --
 * costing forty instructions to skip forty more.
 *
 * ## The layer arena is two fixed 960-byte blocks inside the player
 *
 * `p + 9600 + i * 960`, with descriptors from `0x246268[i]`. So layers are never
 * heap-allocated; the "allocation" is a placement into the player struct and the
 * returned pointer is stored back into `+0x748 + i*4`.
 *
 * ## The new layer's weight starts at exactly 1.0
 *
 * `swc1` of 1.0 into `+0x08` before the blend call -- the same field
 * `playerUpdatePendingWeaponEffectLayers` damps toward 0.0 or 1.0. Producer and consumer
 * agree.
 */
void playerBeginWeaponSwitch_Metropolis(unsigned char *p, int weaponId)
{
    unsigned char *entry;
    void **layers = (void **)(p + P_EFFECT_LAYERS);
    void *layer;
    int animA;
    int animB;
    int blend;
    int layerBlend;
    int mode = 0;
    int i;

    if (weaponId == -1) {
        weaponId = (*(int *)(p + P_SWAY_MODE) == 2)
                       ? *(int *)(p + P_WEAPON_ID) : -1;
    }
    if ((unsigned int)(weaponId + 1) < 2) {
        return;
    }

    *(int *)(p + P_LAYER_WEAPON) = weaponId;

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    animA = *(short *)(entry + 12);

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    animB = *(short *)(entry + 14);

    if (decodeA5(p + P_MARKER_B) == 0x0C || p[P_SWITCH_BLOCK] != 0) {
        entry = g_weaponClasses + weaponId * 128;
        if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
            entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
        }
        animB = *(short *)(entry + 16);
    }

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    p[P_SWITCH_PEND] = 1;
    p[P_LAYER_BLOCK] = entry[32];

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }

    if (*(signed char *)(entry + 11) != 0) {
        mode = 7;
        blend = 9;
    } else if (animA == 46) {
        blend = 2;
    } else if (weaponId == 2) {
        blend = 2;
    } else if (weaponId == 1) {
        blend = 5;
    } else {
        blend = -1;
    }
    layerBlend = (blend > -1) ? blend : 11;

    playerClearWeaponAnimScratch_Metropolis(p);
    *(int *)(p + P_SWAY_COUNTER) = randomIntRangeInclusive_Metropolis(90, 120);

    if (decodeA5(p + P_MARKER_B) == 0
        && p[P_MARKER_D] == 0
        && p[P_SWITCH_BLOCK] == 0) {
        *(int *)(p + P_LAYER_SEQ) = animA;
        playerTransitionAnim_Metropolis(p, animA, mode, 0, (float)blend);
        *(int *)(p + P_LAYER_PHASE) = 1;
        return;
    }

    if (animB == -1) {
        for (i = 0; i < 2; i++) {
            if (layers[i] != 0) {
                mobyDetachAndClearManipulatorSlot_Metropolis(
                    *(void **)(p + P_MOBY), &layers[i]);
            }
        }
        return;
    }

    for (i = 0; i < 2; i++) {
        if (i == 1
            && (unsigned char)decodeA3Div(p + P_LAYER_FLAGS) != 2) {
            return;
        }
        if (layers[i] != 0) {
            mobyDetachAndClearManipulatorSlot_Metropolis(
                *(void **)(p + P_MOBY), &layers[i]);
        }
        layer = metropolisRecoveredDirectCall_0046b0a0(
            *(void **)(p + P_MOBY), g_layerDescs[i],
            p + P_ARENA + i * 960, 960);
        if (layer == 0) {
            continue;
        }
        layers[i] = layer;

        *(int *)(p + P_LAYER_SEQ) = animB;
        *(int *)(p + P_LAYER_PHASE) = 0;
        *(float *)((unsigned char *)layer + 8) = 1.0f;
        mobyAnimLayerStartBlendFromCurrent_Metropolis(
            *(void **)(p + P_MOBY), layer, *(int *)(p + P_LAYER_SEQ), 0,
            layerBlend, 1);
    }
}

/* playerUpdateMovementTuning  327 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Refreshes the three movement tuning targets from the active tuning block, applies
 * four per-state overrides, and damps the live values toward them.
 *
 * ## The three seeds are read out of order
 *
 * `tuning->+0x14 -> +0x1e8`, `tuning->+0x18 -> +0x1ec`, `tuning->+0x10 -> +0x1f0`. The
 * source offsets are 20, 24, 16 against destinations 488, 492, 496 -- so the third
 * destination takes the *first* source field. Copying them in order silently swaps two
 * of the three tuning parameters.
 *
 * ## Four overrides, each writing a different one of the three
 *
 * | condition | writes |
 * |---|---|
 * | `+0x19e6 == 4`, `+0x14bc < +0x2f0`, `+0x14ae == 0` | `+0x1ec = +0x14c8` |
 * | `+0x19e4 == 6` | `+0x1ec = tuning->+0x1c` |
 * | `+0x19e4 == 4`, `+0x24fd == 0` | `+0x1e8 = 0.8 - tuning->+0x10` |
 * | `+0x19e4 == 0x7e` | `+0x1f0 = 0.8` |
 *
 * The third is a *subtraction from* a constant, not an assignment of one -- and it reads
 * the same `+0x10` that seeded `+0x1f0` two dozen instructions earlier.
 *
 * ## The damp is the fall-through, and six conditions jump *into* it
 *
 * `+0x216` clear, `+0x1a08 == 0x12`, `+0x1a0b == 0x12`,
 * `+0x1e4 < tuning->+0x18 - 0.17`, `+0x19e6 == 0x11`, or `+0x374` set -- any of these
 * branches straight to the damp block. Only the fall-through path runs the distance test,
 * and only that test can *skip* the damps.
 *
 * So the chain reads like a series of rejections and is the opposite: each one is an
 * unconditional "yes, damp".
 *
 * ## The distance gate is a stopping-distance comparison
 *
 * `+0x1f4 * 0.5 < distance(+0x1d0, +0xa0)` continues to the damp; otherwise the function
 * returns with the targets updated but the live values untouched. Same half-speed shape
 * as `playerDampPositionToGroundContactTarget`'s anchor test.
 *
 * ## Two scalar damps and one spring, all at rate 0.02
 *
 * `+0x1e0` and `+0x1e4` damp toward their targets; `+0x1f4` uses the velocity form with
 * `+0x1f8`, snap 0.02, rate 0.3 and step 0.0666. The shared 0.02 lives in `$f20` across
 * all three calls -- the only callee-saved float register the function uses.
 */
void playerUpdateMovementTuning_Metropolis(unsigned char *p)
{
    const unsigned char *tuning = *(const unsigned char **)(p + P_TUNE_SRC);
    float dist;

    *(float *)(p + P_TUNE_A_TGT) = *(const float *)(tuning + 20);
    *(float *)(p + P_TUNE_B_TGT) = *(const float *)(tuning + 24);
    *(float *)(p + P_TUNE_C_TGT) = *(const float *)(tuning + 16);

    if (decodeA5(p + P_MARKER_B) == 4) {
        if (*(short *)(p + P_STATE_LIMIT) < *(int *)(p + P_STATE_TIMER)
            && p[P_STATE_GUARD] == 0) {
            *(float *)(p + P_TUNE_B_TGT) = *(float *)(p + P_TUNE_ALT);
        }
    } else if (decodeA5(p + P_MARKER_A) == 6) {
        *(float *)(p + P_TUNE_B_TGT) = *(const float *)(tuning + 28);
    } else if (decodeA5(p + P_MARKER_A) == 4) {
        if (p[P_SWITCH_BLOCK] == 0) {
            *(float *)(p + P_TUNE_A_TGT) =
                0.80000001f - *(const float *)(tuning + 16);
        }
    } else if (decodeA5(p + P_MARKER_A) == 0x7E) {
        *(float *)(p + P_TUNE_C_TGT) = 0.80000001f;
    }

    if (p[P_HAS_ANCHOR] != 0
        && decodeA5(p + P_MARKER_D) != 0x12
        && decodeA5(p + P_MARKER_F) != 0x12
        && !(*(float *)(p + P_TUNE_B) < *(const float *)(tuning + 24) - 0.17f)
        && decodeA5(p + P_MARKER_B) != 0x11
        && p[P_TUNE_BLOCK] == 0) {

        dist = vecDistance3_Metropolis((const float *)(p + P_ANCHOR),
                                       (const float *)(p + P_POSITION));
        if (!(*(float *)(p + P_TUNE_C) * 0.5f < dist)) {
            return;
        }
    }

    dampFloatTowardTarget_Metropolis((float *)(p + P_TUNE_A),
                                     *(float *)(p + P_TUNE_A_TGT), 0.02f);
    dampFloatTowardTarget_Metropolis((float *)(p + P_TUNE_B),
                                     *(float *)(p + P_TUNE_B_TGT), 0.02f);
    dampFloatTowardTargetWithSnap_Metropolis((float *)(p + P_TUNE_C),
                                             (float *)(p + P_TUNE_C_VEL),
                                             *(float *)(p + P_TUNE_C_TGT),
                                             0.02f, 0.30000001f, 0.066666670f);
}
