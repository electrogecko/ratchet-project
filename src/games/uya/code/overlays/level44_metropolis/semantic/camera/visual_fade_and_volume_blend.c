/* Per-view fade scalars and active screen-volume visual blending
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void dampFloatTowardTarget_Metropolis(
    float *value, float target, float rate);                           /* 0x477d38 */
extern int vaFastDecTimeInt_Metropolis(int *timer);                    /* 0x451b78 */
extern int screenEffectFindActiveVolumeEntry_Metropolis(
    void *cameraBlock, float *blend, int *entryIndex);                 /* 0x474380 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern float g_primaryFadeScalars[];         /* 0x248050 */
extern float g_secondaryFadeScalars[];       /* 0x248058 */
extern unsigned char g_screenEffectVolumes[]; /* 0x261680, stride 0x80 */

extern unsigned char g_screenBlendRed;       /* 0x2480e4 */
extern unsigned char g_screenBlendGreen;     /* 0x2480e5 */
extern unsigned char g_screenBlendBlue;      /* 0x2480e6 */
extern float g_screenBlendParam0;             /* 0x2480e8 */
extern float g_screenBlendParam1;             /* 0x2480ec */
extern float g_screenBlendParam2;             /* 0x2480f0 */
extern float g_screenBlendParam3;             /* 0x2480f4 */

#define PRIMARY_ACTIVE 0x128
#define PRIMARY_TARGET 0x12C
#define PRIMARY_TIMER  0x130

#define SECONDARY_ACTIVE    0x134
#define SECONDARY_ZERO_RATE 0x138
#define SECONDARY_TARGET    0x13C
#define SECONDARY_TIMER     0x140

/* cameraUpdatePrimaryFadeScalar  58 instructions
 * contract : (int viewIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `vaFastDecTimeInt` is hand-written; its exact-one completion result is observed
 *
 * Active float `+0x128` is both an enable test and the hidden `$f13` damping rate. Output
 * `0x248050[view]` moves toward target `+0x12c`. Only when output equals target exactly is the
 * integer timer decremented; a return of exactly one clears the target. Active is cleared once
 * both target and output are nonpositive.
 */
void cameraUpdatePrimaryFadeScalar_Metropolis(int viewIndex)
{
    unsigned char *block = g_playerCameraBlocks + viewIndex * 0x460;
    float rate = *(float *)(block + PRIMARY_ACTIVE);
    float target;

    if (rate == 0.0f) return;
    target = *(float *)(block + PRIMARY_TARGET);
    dampFloatTowardTarget_Metropolis(&g_primaryFadeScalars[viewIndex], target, rate);
    if (g_primaryFadeScalars[viewIndex] == *(float *)(block + PRIMARY_TARGET)) {
        if (vaFastDecTimeInt_Metropolis((int *)(block + PRIMARY_TIMER)) == 1)
            *(float *)(block + PRIMARY_TARGET) = 0.0f;
    }
    if (*(float *)(block + PRIMARY_TARGET) <= 0.0f &&
        g_primaryFadeScalars[viewIndex] <= 0.0f)
        *(float *)(block + PRIMARY_ACTIVE) = 0.0f;
}

/* cameraUpdateSecondaryFadeScalar  68 instructions
 * contract : (int viewIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : same hand-written timer-return dependency as the primary helper
 *
 * ## A ZERO TARGET CHANGES THE DAMPING RATE
 *
 * When target `+0x13c` is nonzero, active float `+0x134` is passed in `$f13` as the damping
 * rate. When target is exactly zero, retail instead loads the separate decay rate at `+0x138`.
 * Ghidra collapsed both calls and did not expose either live second float lane. Timer and final
 * disable behavior otherwise mirror the primary fade.
 */
void cameraUpdateSecondaryFadeScalar_Metropolis(int viewIndex)
{
    unsigned char *block = g_playerCameraBlocks + viewIndex * 0x460;
    float active = *(float *)(block + SECONDARY_ACTIVE);
    float target;
    float rate;

    if (active == 0.0f) return;
    target = *(float *)(block + SECONDARY_TARGET);
    rate = target == 0.0f ? *(float *)(block + SECONDARY_ZERO_RATE) : active;
    dampFloatTowardTarget_Metropolis(&g_secondaryFadeScalars[viewIndex], target, rate);
    if (g_secondaryFadeScalars[viewIndex] == *(float *)(block + SECONDARY_TARGET)) {
        if (vaFastDecTimeInt_Metropolis((int *)(block + SECONDARY_TIMER)) == 1)
            *(float *)(block + SECONDARY_TARGET) = 0.0f;
    }
    if (*(float *)(block + SECONDARY_TARGET) <= 0.0f &&
        g_secondaryFadeScalars[viewIndex] <= 0.0f)
        *(float *)(block + SECONDARY_ACTIVE) = 0.0f;
}

/* cameraUpdateScreenEffectBlend  94 instructions
 * contract : (void *cameraBlock) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : volume float meanings are unnamed; offsets, interpolation, and output mapping exact
 *
 * ## PACKED RGB USES 255 WEIGHTS BUT DIVIDES BY 256
 *
 * The active-volume query writes blend and index to adjacent stack words; retail forms the index
 * pointer with `ori $6,$sp,4`. A missing result or an entry without flag bit two leaves every
 * output untouched. Otherwise `weightB = trunc(blend*255)` and `weightA = 255-weightB`; RGB is
 * `(B*weightB + A*weightA) >> 8`. Thus even blend zero/one generally produces endpoint minus one
 * for nonzero channels. Ghidra's ROUND/FLOOR split is the standard FCSR artefact: assembly has a
 * single `trunc.w.s`.
 *
 * Four float pairs are linearly blended without clamping. Outputs `+0xe8/+0xec` scale by 1024;
 * outputs `+0xf0/+0xf4` are `255 - blend*255`.
 */
void cameraUpdateScreenEffectBlend_Metropolis(void *cameraBlock)
{
    float blend;
    int entryIndex;
    unsigned char *entry;
    float inverse;
    int weightB;
    int weightA;
    unsigned int colorA;
    unsigned int colorB;

    if (!screenEffectFindActiveVolumeEntry_Metropolis(
            cameraBlock, &blend, &entryIndex)) return;
    entry = g_screenEffectVolumes + entryIndex * 0x80;
    if ((*(unsigned int *)(entry + 0x50) & 2) == 0) return;

    inverse = 1.0f - blend;
    weightB = (int)(blend * 255.0f);
    weightA = 255 - weightB;
    colorA = *(unsigned int *)(entry + 0x54);
    colorB = *(unsigned int *)(entry + 0x58);
    g_screenBlendRed = (unsigned char)(
        ((colorB & 0xFF) * weightB + (colorA & 0xFF) * weightA) >> 8);
    g_screenBlendGreen = (unsigned char)(
        ((((colorB >> 8) & 0xFF) * weightB) +
         (((colorA >> 8) & 0xFF) * weightA)) >> 8);
    g_screenBlendBlue = (unsigned char)(
        ((((colorB >> 16) & 0xFF) * weightB) +
         (((colorA >> 16) & 0xFF) * weightA)) >> 8);

    g_screenBlendParam0 =
        (*(float *)(entry + 0x6C) * blend + *(float *)(entry + 0x5C) * inverse) * 1024.0f;
    g_screenBlendParam1 =
        (*(float *)(entry + 0x74) * blend + *(float *)(entry + 0x64) * inverse) * 1024.0f;
    g_screenBlendParam2 = 255.0f -
        (*(float *)(entry + 0x70) * blend + *(float *)(entry + 0x60) * inverse) * 255.0f;
    g_screenBlendParam3 = 255.0f -
        (*(float *)(entry + 0x78) * blend + *(float *)(entry + 0x68) * inverse) * 255.0f;
}
