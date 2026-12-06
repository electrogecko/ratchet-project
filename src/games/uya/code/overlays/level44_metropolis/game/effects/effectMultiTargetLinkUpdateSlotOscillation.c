/* shelf-compile-profile: opt_stack */
/* Subsystem: effects | Shelf: effectMultiTargetLinkUpdateSlotOscillation */

/* Multi-target link creation, lifecycle, endpoint oscillation and slot drawing
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);              /* 0x46a400 */
extern void vaMobyDeleteFunc_Metropolis(void *moby);                              /* 0x46a7b0 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);            /* 0x4b74c8 */
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state,
                                                        int previous);             /* 0x475180 */
extern void effectMultiTargetLinkUpdateSlot_Metropolis(void *moby, int slotIndex); /* 0x423da8, VU decline */
extern void effectMultiTargetLinkDeferredDraw_Metropolis(void *moby);             /* 0x423ce8 */
extern void vaRegisterDrawFunction_Metropolis(void (*draw)(void *), void *moby);   /* 0x44b988 */
extern float angleAddWrapPi_Metropolis(float angle, float delta);                 /* 0x452f08 */
extern float vaFastCosf_Metropolis(float angle);                                  /* 0x4524a8 */
extern float vaFastSinf_Metropolis(float angle);                                  /* 0x4524c0 */
extern void effectMultiTargetLinkBuildSegmentPoints_Metropolis(float shape,
                                                                float *points,
                                                                int pointCount,
                                                                void *slot);       /* 0x451190, VU decline */
extern float randomFloatRange_Metropolis(float lo, float hi);                     /* 0x474788 */
extern unsigned int vaColorLerpFunc_Metropolis(float t, int mode,
                                                unsigned int color);              /* 0x453028 */
extern void effectMultiTargetLinkDrawSegmentStrip_Metropolis(float width,
                                                              float variation,
                                                              float configScale,
                                                              const float *points,
                                                              int pointCount,
                                                              const unsigned int *colorsA,
                                                              const unsigned int *colorsB,
                                                              const void *drawConfig); /* 0x451360, VU decline */

extern unsigned int g_multiTargetLinkColorA;       /* 0x247b08 */
extern unsigned int g_multiTargetLinkColorB;       /* 0x247b0c */
extern unsigned char g_multiTargetLinkConfig[];    /* 0x247b10 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

#define MOBY_STATE        0x0020
#define MOBY_UPDATE_DIST  0x0030
#define MOBY_DRAW_DIST    0x0032
#define MOBY_MODE_BITS    0x0034
#define MOBY_PVAR         0x0068
#define MOBY_COLL_DATA    0x0098

#define SLOT_STRIDE       0x00E0
#define SLOT_COLOR_A0     0x0020
#define SLOT_COLOR_A1     0x0024
#define SLOT_COLOR_B0     0x0028
#define SLOT_COLOR_B1     0x002C
#define SLOT_OFFSET_A     0x0030
#define SLOT_PHASE_A      0x0050
#define SLOT_PHASE_STEP_A 0x0070
#define SLOT_AMPLITUDE_A  0x0090
#define SLOT_ACTIVE_TIMER 0x00C0
#define SLOT_RESET_TIMER  0x00C4
#define SLOT_TARGET_B     0x00C8
#define SLOT_TARGET_A     0x00D0

#define PV_CONFIG         0x02A0
#define PV_SLOT_COUNT     0x02A4

#define CFG_POINT_COUNT   0x0000
#define CFG_SCALE         0x0004
#define CFG_BUILD_SHAPE   0x0018
#define CFG_WIDTH_LO      0x001C
#define CFG_WIDTH_HI      0x0020
#define CFG_VARIATION_LO  0x0024
#define CFG_VARIATION_HI  0x0028
#define CFG_COLOR_T_LO    0x002C
#define CFG_COLOR_T_HI    0x0030
#define CFG_DRAW_DATA     0x0034

/* effectMultiTargetLinkCreateOClass1be6  588 bytes / 147 instructions
 * contract : (int validTargetCount, Moby **targetScan, int colorMode, int requestedSlots,
 *             int resetTimer, float scale) -> Moby *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `validTargetCount` is named from the loop's actual counter; the caller supplies a
 *            compact-count plus a sparse array, but the array's hard capacity is not visible here;
 *            float/integer source ordering is ABI-ambiguous, so the float is written last
 *
 * ## ONE SLOT CONSUMES TWO VALID TARGETS
 *
 * Each zeroed 0xe0-byte slot first receives a target at `+0xd0`. The next valid target goes to
 * `+0xc8`, copies `resetTimer` into `+0xc0/+0xc4`, and only then advances the slot cursor. An
 * odd target count therefore leaves the last slot with only its `+0xd0` target.
 *
 * ## THE ARRAY CURSOR IS NOT BOUNDED BY THE COUNT
 *
 * `$7` counts live accepted targets while `$8` indexes `targetScan`. Null entries, states
 * `0xfe`/`0xfd`, and mode-bit-2 entries advance only `$8`. The loop continues until it has
 * accepted `validTargetCount` objects or filled the requested slots, so inconsistent count/list
 * input makes it scan beyond the nominal number of entries. Reproduce; do not add a cursor cap.
 *
 * ## REQUESTS OF FOUR OR MORE ARE CLAMPED TO THREE; NEGATIVE REQUESTS STAY NEGATIVE
 *
 * `slti $3,$18,4` plus `movn $5,$18,$3` implements `requestedSlots < 4 ? requestedSlots : 3`.
 * It is a signed comparison: negative values are stored at pvar `+0x2a4`, then the population
 * loop is skipped. Three matches the exact space before the config fields: `3 * 0xe0 = 0x2a0`.
 *
 * The call's float scale is independently in `$f12`; integer arguments occupy `$4..$8`.
 * Creation also mutates shared config floats to `scale*0.05` and `scale*0.02`. Their apparent
 * low/high order is reversed for positive scale when the draw routine later passes them to
 * `randomFloatRange`; preserve the call order rather than sorting the endpoints.
 */

/* effectMultiTargetLinkUpdateSlotOscillation  168 bytes / 42 instructions
 * contract : (LinkSlot *slot, void *unusedConfig) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : phase/amplitude names describe the arithmetic; the visual meaning of each axis is
 *            inferred from the paired endpoint layout
 *
 * ## THE SECOND ARGUMENT IS PASSED AND NEVER READ
 *
 * The caller loads pvar `+0x2a0` into `$5`, but this function never touches `$5`. Keep the
 * parameter because removing it changes the call site.
 *
 * ## GHIDRA LOST THE DELTA FROM ALL THREE ANGLE CALLS
 *
 * For each of two 0x10-separated endpoint records, `angleAddWrapPi` receives the current phase
 * in `$f12` and a distinct step from `+0x70/+0x74/+0x78` in `$f13`. The export shows one
 * argument. The outputs are `(cos(x)*ampX, sin(y)*ampY, -sin(z)*ampZ)`; the explicit negative
 * applies before the Z amplitude multiply.
 *
 * The loop begins at 1, decrements before the body, then uses `bgez` while advancing the slot by
 * 0x10 in the delay slot. It therefore executes exactly twice, not once.
 *
 * The three phase-result stores are software chained through later call delay slots: the X result
 * is stored in the Y call's delay slot, Y in the Z call's, and Z in the cosine call's. Straight C
 * expresses the values but a matcher must reproduce that call/store overlap.
 */
void effectMultiTargetLinkUpdateSlotOscillation_Metropolis(void *slotPtr, void *unusedConfig)
{
    unsigned char *endpoint = (unsigned char *)slotPtr;
    int i;

    (void)unusedConfig;
    for (i = 0; i < 2; i++, endpoint += 0x10) {
        *(float *)(endpoint + SLOT_PHASE_A + 0x00) = angleAddWrapPi_Metropolis(
            *(float *)(endpoint + SLOT_PHASE_A + 0x00),
            *(float *)(endpoint + SLOT_PHASE_STEP_A + 0x00));
        *(float *)(endpoint + SLOT_PHASE_A + 0x04) = angleAddWrapPi_Metropolis(
            *(float *)(endpoint + SLOT_PHASE_A + 0x04),
            *(float *)(endpoint + SLOT_PHASE_STEP_A + 0x04));
        *(float *)(endpoint + SLOT_PHASE_A + 0x08) = angleAddWrapPi_Metropolis(
            *(float *)(endpoint + SLOT_PHASE_A + 0x08),
            *(float *)(endpoint + SLOT_PHASE_STEP_A + 0x08));

        *(float *)(endpoint + SLOT_OFFSET_A + 0x00) =
            vaFastCosf_Metropolis(*(float *)(endpoint + SLOT_PHASE_A + 0x00))
            * *(float *)(endpoint + SLOT_AMPLITUDE_A + 0x00);
        *(float *)(endpoint + SLOT_OFFSET_A + 0x04) =
            vaFastSinf_Metropolis(*(float *)(endpoint + SLOT_PHASE_A + 0x04))
            * *(float *)(endpoint + SLOT_AMPLITUDE_A + 0x04);
        *(float *)(endpoint + SLOT_OFFSET_A + 0x08) =
            -vaFastSinf_Metropolis(*(float *)(endpoint + SLOT_PHASE_A + 0x08))
            * *(float *)(endpoint + SLOT_AMPLITUDE_A + 0x08);
    }
}