/* Player local moby pose cache refresh and active-weapon visual effects
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerHasWeaponUpgradeBit_Metropolis(unsigned char *p, int weaponId);
extern void metropolisRecoveredDirectCall_00451f10(float *v);
extern void metropolisRecoveredDirectCall_004718a0(void *moby);
extern void metropolisRecoveredDirectCall_00472508(const void *src, void *spr,
                                                   int bytes);
extern void matrixCopy3x3To4x4_Metropolis(float *dst, const float *src);
extern void metropolisRecoveredDirectCall_00472320(int poseCount, float *dst,
                                                   float scale);
extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes);
extern float angleAddWrapPi_Metropolis(float a, float b);
extern float vaFastSinf_Metropolis(float a);
extern unsigned int vaColorLerpFunc_Metropolis(unsigned int a, unsigned int b,
                                               float t);
extern void vaPartType59SpawnOptionalLifetimeVu_Metropolis(
    const float *params, void *moby, unsigned int color, int a, int b, int c,
    int d, int e, float scale, float rate, float life);

extern unsigned char g_obfStoreD[];     /* 0x39fb60 -- stride 193, step 3, divide */
extern unsigned char g_weaponClasses[]; /* 0x3ba090, 128-byte entries */
extern int g_poseCacheGen;              /* 0x246184 */
extern int g_poseSlot[4];               /* 0x249588 */
extern int g_poseIndex[3];              /* %gp_rel -8072 */
extern const unsigned char g_poseUploadSrc[]; /* 0x2f6cc0 */

#define SPR_BASE 0x70000000

#define P_POSE_A        0x0A40   /* p + 2624 */
#define P_POSE_B        0x0AF0   /* p + 2800 */
#define P_POSE_C        0x0F10   /* p + 3856 */
#define P_POSE_DST      0x0640   /* p + 1600 */
#define P_POSE_SRC      0x0670   /* p + 1648 */
#define P_POSE_ALT_DST  0x0700   /* p + 1792 */
#define P_POSE_ALT_SRC  0x0730   /* p + 1840 */
#define P_POSE_SPILL    0x18F0   /* p + 6384 */
#define P_POSE_SUPPRESS 0x04C4
#define P_SWAY_MODE     0x0474
#define P_WEAPON_ID     0x0478
#define P_POSE_MARKER   0x1A1F   /* obfuscated: store D, stride 193, step 3, divide */
#define P_MOBY          0x2524

#define P_PRIMARY_MOBY  0x0450
#define P_FX_LEVEL      0x0470
#define P_FX_PHASE      0x047C
#define P_SWITCH_PEND   0x1A07
#define P_MARKER_A      0x19E4

#define STATE_FX_BLOCK 0x63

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
        buf[i] = ((unsigned char *)0x3b6fe0)[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static unsigned int decodeD3Div(const unsigned char *field)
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
        buf[i] = g_obfStoreD[((row + step) & 7) * 193 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

/* playerRefreshLocalMobyPoseCaches  252 instructions
 * contract : (unsigned char *p, void *mobyOverride) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Rebuilds the three cached pose quadwords and, when the weapon calls for it, DMAs
 * pose blocks out of the EE scratchpad.
 *
 * ## A fourth obfuscation store: 0x39fb60, stride 193, WITH the divide layer
 *
 * `+0x1a1f` decodes through a store at `0x3a0000 - 0x4a0`, stride 193, step 3, and it
 * *does* run the divide. The other 193-stride store (0x3a08a8, the state history) does
 * not. So stride does not imply the layer -- all four parameters really are
 * independent, and this is the row that proves the last pairing is not fixed.
 *
 * ## The same three-way test appears three times, verbatim
 *
 * `(+0x474 == 2 ? +0x478 : -1) == 6 || == 12`. Written out at `+0x240`, `+0x274` and
 * `+0x360`, twelve instructions each, with the same registers. The first is guarded by
 * the `+0x1a1f` decode being -1; the other two are not. Thirty-six instructions that a
 * reconstruction wants to fold into one helper and must not.
 *
 * ## `mobyOverride` is a second entry point, not an option
 *
 * A non-zero second argument *is* the moby; zero means "use `+0x2524`". The branch is in
 * the prologue and the delay slot loads `+0x2524`, so the two cases share every later
 * instruction.
 *
 * ## The generation check is a one-shot gated on -1
 *
 * `*0x246184 == -1` runs the pose-table init and then sets the word to **29**, so it
 * never runs again. The three-entry loop reads three gp-relative indices into
 * `moby->class->+0x1c + 4`, dereferences each, and takes `entry[entry[0] + 4]` -- a
 * self-relative offset in the first byte.
 *
 * ## `+0x2f6cc0` is uploaded to scratchpad, 80 bytes, before the blocks are read back
 *
 * The DMA writes SPR from a fixed ROM table; the loop then reads *64-byte* blocks back
 * out of SPR at `index * 64`. So 80 bytes in and up to four 64-byte blocks out -- the
 * upload is a table of indices, not the pose data.
 *
 * ## The zero-index case writes a spill quadword and still copies
 *
 * `g_poseSlot[i] == 0` copies `p+0x670+64i` to `p+0x18f0` first and *then* runs the
 * same `memCopyBlock16` with a source of `SPR + 0`. The copy is not skipped -- only the
 * spill is conditional, and the branch-likely makes that easy to misread as an else.
 *
 * ## The final quadword is either loaded or zeroed
 *
 * The third occurrence of the 6-or-12 test picks between a fourth 64-byte block plus a
 * spill store, and `sq $0` into `p+0x18f0`. Nothing in between.
 */
void playerRefreshLocalMobyPoseCaches_Metropolis(unsigned char *p,
                                                 unsigned char *mobyOverride)
{
    unsigned char *moby;
    unsigned char *entry;
    float scratch[16];
    float basis[16];
    int weapon;
    int variant;
    int wantSpr;
    int i;

    moby = mobyOverride ? mobyOverride : *(unsigned char **)(p + P_MOBY);

    weapon = *(int *)(p + P_WEAPON_ID);
    if (weapon != 0) {
        if (playerHasWeaponUpgradeBit_Metropolis(p, weapon)) {
            entry = g_weaponClasses + weapon * 128;
            entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
        } else {
            entry = g_weaponClasses + weapon * 128;
        }
        if (*(signed char *)(entry + 10) != g_poseIndex[0]) {
            g_poseIndex[0] = *(signed char *)(entry + 10);
            g_poseSlot[0] = 0;
        }
    }

    if (g_poseCacheGen == -1) {
        const unsigned char *tbl =
            *(const unsigned char *const *)(
                *(unsigned char **)(moby + 36) + 28);
        const unsigned char *rec =
            *(const unsigned char *const *)(tbl + 120);

        g_poseCacheGen = 29;
        g_poseSlot[3] = rec[rec[0] + 4];
    }

    if (g_poseSlot[0] == 0) {
        const unsigned char *const *tbl =
            (const unsigned char *const *)(
                *(const unsigned char *const *)(
                    *(unsigned char **)(moby + 36) + 28) + 4);

        for (i = 0; i < 3; i++) {
            const unsigned char *rec = tbl[g_poseIndex[i]];
            g_poseSlot[i] = rec[rec[0] + 4];
        }
    }

    *(long long *)&scratch[0] = *(long long *)(p + P_POSE_A);
    *(long long *)&scratch[2] = *(long long *)(p + P_POSE_A + 8);
    *(long long *)&scratch[4] = *(long long *)(p + P_POSE_B);
    *(long long *)&scratch[6] = *(long long *)(p + P_POSE_B + 8);
    *(long long *)&scratch[8] = *(long long *)(p + P_POSE_C);
    *(long long *)&scratch[10] = *(long long *)(p + P_POSE_C + 8);

    metropolisRecoveredDirectCall_00451f10((float *)(p + P_POSE_A));
    metropolisRecoveredDirectCall_00451f10((float *)(p + P_POSE_B));
    metropolisRecoveredDirectCall_00451f10((float *)(p + P_POSE_C));
    metropolisRecoveredDirectCall_004718a0(moby);

    if (*(int *)(p + P_POSE_SUPPRESS) != 0) {
        wantSpr = 1;
    } else if (*(int *)(p + P_SWAY_MODE) != 0) {
        variant = (*(int *)(p + P_SWAY_MODE) == 2)
                      ? *(int *)(p + P_WEAPON_ID) : -1;
        wantSpr = (variant == 6 || variant == 12);
    } else if ((int)decodeD3Div(p + P_POSE_MARKER) != -1) {
        variant = (int)decodeD3Div(p + P_POSE_MARKER);
        wantSpr = (variant == 6 || variant == 12);
    } else {
        variant = (*(int *)(p + P_SWAY_MODE) == 2)
                      ? *(int *)(p + P_WEAPON_ID) : -1;
        wantSpr = (variant == 6 || variant == 12);
    }

    if (!wantSpr) {
        return;
    }

    metropolisRecoveredDirectCall_00472508(g_poseUploadSrc, (void *)SPR_BASE, 80);

    *(long long *)(p + P_POSE_A) = *(long long *)&scratch[0];
    *(long long *)(p + P_POSE_A + 8) = *(long long *)&scratch[2];
    *(long long *)(p + P_POSE_B) = *(long long *)&scratch[4];
    *(long long *)(p + P_POSE_B + 8) = *(long long *)&scratch[6];
    *(long long *)(p + P_POSE_C) = *(long long *)&scratch[8];
    *(long long *)(p + P_POSE_C + 8) = *(long long *)&scratch[10];

    matrixCopy3x3To4x4_Metropolis(basis, (const float *)(moby + 192));
    *(long long *)&basis[12] = *(long long *)(moby + 16);
    *(long long *)&basis[14] = *(long long *)(moby + 24);

    metropolisRecoveredDirectCall_00472320(
        *(unsigned char **)(moby + 36) ? (*(unsigned char **)(moby + 36))[8] : 0,
        basis, *(float *)(moby + 44) * 0.0009765625f);

    for (i = 0; i < 3; i++) {
        if (g_poseSlot[i] == 0) {
            *(long long *)(p + P_POSE_SPILL) =
                *(long long *)(p + P_POSE_SRC + i * 64);
            *(long long *)(p + P_POSE_SPILL + 8) =
                *(long long *)(p + P_POSE_SRC + i * 64 + 8);
        }
        memCopyBlock16_Metropolis(p + P_POSE_DST + i * 64,
                                  (const void *)(SPR_BASE + g_poseSlot[i] * 64),
                                  64);
    }

    variant = (*(int *)(p + P_SWAY_MODE) == 2) ? *(int *)(p + P_WEAPON_ID) : -1;
    if (variant == 6 || variant == 12) {
        *(long long *)(p + P_POSE_SPILL) = *(long long *)(p + P_POSE_ALT_SRC);
        *(long long *)(p + P_POSE_SPILL + 8) =
            *(long long *)(p + P_POSE_ALT_SRC + 8);
        memCopyBlock16_Metropolis(p + P_POSE_ALT_DST,
                                  (const void *)(SPR_BASE + g_poseSlot[3] * 64),
                                  64);
    } else {
        *(long long *)(p + P_POSE_SPILL) = 0;
        *(long long *)(p + P_POSE_SPILL + 8) = 0;
    }
}

/* playerUpdateActiveWeaponMobyVisualEffects  254 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Tints the held weapon's moby and, for two of the four weapons, spawns a particle.
 *
 * ## `$f0` across a delay slot, third sighting
 *
 * `swc1 $f0, +0x47c` sits in the delay slot of `jal vaFastSinf` in **all four** arms,
 * so what gets stored is the *wrapped phase* and what feeds the multiply is the *sine*.
 * Four occurrences in one function. This is now unambiguous: any `swc1 $f0` in a `jal`
 * delay slot stores the pre-call value.
 *
 * ## The alpha is built by two `movz` clamps and then merged with a fixed RGB
 *
 * `a = +0x470 - 15`; `a >= 65 -> 64`; `a < 0 -> 0`; then `(a << 24) | 0x00ffffff`. Both
 * clamps are `movz` on a comparison result, so neither is a branch, and the RGB is
 * always white -- the value only ever carries alpha.
 *
 * ## The mask is `min(alpha, constant)` written as `slt` + `movn`
 *
 * `0x32ffffff` and `0x38ffffff` in the two particle arms, ANDed with the colour
 * afterwards. Since the RGB half is all ones, the AND only bites on alpha, so the pair
 * is a ceiling on brightness expressed as a bit mask.
 *
 * ## Four weapons, four different phase rates, and only two spawn particles
 *
 * | weapon | rate | colours | particle |
 * |---|---|---|---|
 * | 1 (switch pending) | 0.11353 | ff0040ff / ff10bebe | yes, 0x32ffffff |
 * | 1 (idle) | 0.04072 | ff0028c8 / ff10b4b4 | yes, 0x38ffffff |
 * | 2 | 0.05815 | ffdfdfdf / ff20205f | no |
 * | 5 | 0.05237 | ff00ffff / ff104080 | yes, 0x35ffffff |
 *
 * Weapons 0, 3 and 4 return without touching anything. Weapon 2's arm is reached by a
 * `beq` *before* the `< 3` range test, so it is checked first despite sorting second.
 *
 * ## Weapon 1 lerps twice; weapons 2 and 5 lerp once
 *
 * The two weapon-1 arms blend the pair by the sine and then blend *that* into the
 * moby's existing `+0x78` at a fixed 0.22 or 0.15. So weapon 1's tint has inertia and
 * the others snap.
 *
 * ## `+0x470 < 23` returns, but the alpha subtracts 15
 *
 * The gate and the offset disagree by 8, so the alpha entering the clamp is always at
 * least 8 -- the `a < 0` clamp is unreachable from this call path and exists for the
 * value's other producers.
 */
void playerUpdateActiveWeaponMobyVisualEffects_Metropolis(unsigned char *p)
{
    unsigned char *moby;
    float params[8];
    unsigned int mask;
    unsigned int color;
    int alpha;

    if (*(unsigned char **)(p + P_PRIMARY_MOBY) == 0) {
        return;
    }
    if (decodeA5(p + P_MARKER_A) == STATE_FX_BLOCK) {
        return;
    }

    moby = *(unsigned char **)(p + P_PRIMARY_MOBY);
    if ((moby[52] & 1) != 0) {
        return;
    }
    if (*(int *)(p + P_FX_LEVEL) < 23) {
        return;
    }

    alpha = *(int *)(p + P_FX_LEVEL) - 15;
    if (alpha >= 65) {
        alpha = 64;
    }
    if (alpha < 0) {
        alpha = 0;
    }
    mask = ((unsigned int)alpha << 24) | 0x00FFFFFF;

    if (*(int *)(p + P_WEAPON_ID) == 2) {
        *(float *)(p + P_FX_PHASE) =
            angleAddWrapPi_Metropolis(*(float *)(p + P_FX_PHASE), 0.058150001f);
        *(int *)(moby + 120) = vaColorLerpFunc_Metropolis(
            0xFFDFDFDF, 0xFF20205F,
            vaFastSinf_Metropolis(*(float *)(p + P_FX_PHASE)) * 0.5f + 0.5f);
        return;
    }

    if (*(int *)(p + P_WEAPON_ID) == 1) {
        params[0] = 0.19480000f;
        params[1] = -0.31700000f;
        params[2] = 0.0f;
        params[3] = 0.0f;

        if (p[P_SWITCH_PEND] != 0) {
            *(float *)(p + P_FX_PHASE) =
                angleAddWrapPi_Metropolis(*(float *)(p + P_FX_PHASE),
                                          0.11353000f);
            color = vaColorLerpFunc_Metropolis(
                0xFF0040FF, 0xFF10BEBE,
                vaFastSinf_Metropolis(*(float *)(p + P_FX_PHASE)) * 0.5f + 0.5f);
            color = vaColorLerpFunc_Metropolis(*(unsigned int *)(moby + 120),
                                               color, 0.22000000f);
            *(unsigned int *)(moby + 120) = color;
            mask = (mask < 0x32FFFFFF) ? mask : 0x32FFFFFF;
            vaPartType59SpawnOptionalLifetimeVu_Metropolis(
                params, moby, color & mask, -1, 1, 2, 0, -1,
                50398.0f, 0.15000001f, 1.0f);
        } else {
            *(float *)(p + P_FX_PHASE) =
                angleAddWrapPi_Metropolis(*(float *)(p + P_FX_PHASE),
                                          0.040720001f);
            color = vaColorLerpFunc_Metropolis(
                0xFF0028C8, 0xFF10B4B4,
                vaFastSinf_Metropolis(*(float *)(p + P_FX_PHASE)) * 0.5f + 0.5f);
            color = vaColorLerpFunc_Metropolis(*(unsigned int *)(moby + 120),
                                               color, 0.15000001f);
            *(unsigned int *)(moby + 120) = color;
            mask = (mask < 0x38FFFFFF) ? mask : 0x38FFFFFF;
            vaPartType59SpawnOptionalLifetimeVu_Metropolis(
                params, moby, color & mask, -1, 1, 2, 0, -1,
                50398.0f, 0.15000001f, 1.0f);
        }
        return;
    }

    if (*(int *)(p + P_WEAPON_ID) != 5) {
        return;
    }

    *(float *)(p + P_FX_PHASE) =
        angleAddWrapPi_Metropolis(*(float *)(p + P_FX_PHASE), 0.052370001f);
    color = vaColorLerpFunc_Metropolis(
        0xFF00FFFF, 0xFF104080,
        vaFastSinf_Metropolis(*(float *)(p + P_FX_PHASE)) * 0.5f + 0.5f);
    *(unsigned int *)(moby + 120) = color;

    params[0] = 0.33299999f;
    params[1] = -0.050000001f;
    params[2] = 0.0f;
    params[3] = 0.0f;
    vaPartType59SpawnOptionalLifetimeVu_Metropolis(
        params, moby, color & 0x35FFFFFF, -1, 1, 2, 0, -1,
        73628.0f, 0.15000001f, 1.0f);
}
