/* Target-list debris emitter creation and lifecycle
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);          /* 0x46a400 */
extern int randomIntMod_Metropolis(int modulus);                              /* 0x474710 */
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state,
                                                        int previous);         /* 0x475180 */
extern float collSampleRaisedPointLineHit_Metropolis(float *point, int a, int b,
                                                      float raise);            /* 0x476108 */
extern void effectMotionPVarOffsetToWorld_Metropolis(void *moby, float *out); /* 0x47ec28 */
extern int vaFastDecTimeShort_Metropolis(short *timer);                       /* 0x451ba8 */
extern void vaMobyDeleteFunc_Metropolis(void *moby);                          /* 0x46a7b0 */

/* The callee consumes three independent floats, `$4..$11`, and no observed stack words.
 * Generic names retain its register-proven ABI without assigning meanings owned by that VU-heavy
 * helper. */
extern void weaponImpactBurstEmitDebrisSpray_Metropolis(
    float f12Value, float f13Value, float f14Value,
    const float *position, const float *defaultVector,
    int i06, int i07, int i08, int i09, int i10, int i11);                    /* 0x4287d0 */

extern float g_effectDefaultAnchor[4];       /* 0x242ab0 */
extern unsigned short g_targetEmitterTimer; /* 0x247cc4 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

#define MOBY_POSITION    0x0010
#define MOBY_STATE       0x0020
#define MOBY_UPDATE_DIST 0x0030
#define MOBY_DRAW_DIST   0x0032
#define MOBY_MODE_BITS   0x0034
#define MOBY_PVAR        0x0068

/* effectTargetListEmitterCreateOClass1cd7  324 bytes / 81 instructions
 * contract : (int targetCount, void *const *targets, int chancePercent,
 *             unsigned char controlA, unsigned char controlB,
 *             float burstScale, float groundZ) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : selected-target storage has no cap; pvar count initialization is allocator-owned
 *
 * ## VALIDATION HAPPENS AFTER ALLOCATION AND LEAKS THE MOBY ON FAILURE
 *
 * Zero target count, a null target-array pointer, or a null first target returns null after the
 * oClass `0x1cd7` allocation has already succeeded.  No delete follows.  This is a genuine leak,
 * not a decompiler omission.  Negative count passes the nonzero validation but skips the loop.
 *
 * ## POSITION ALWAYS COMES FROM THE FIRST TARGET, NOT THE FIRST SELECTED TARGET
 *
 * The first pointer's moby position seeds the emitter before selection. Each nonnull list entry
 * is retained independently when `randomIntMod(100) < chancePercent`.  The pvar pointer array
 * begins at `+0x00`; its signed-short count at `+0x3c` is incremented with an unsigned reload.
 * More than fifteen selected entries overwrite the count and following control fields.
 *
 * ## TWO INTEGER AND TWO FLOAT ARGUMENTS ARE HIDDEN BY THE EXPORT
 *
 * Control bytes use `$7/$8`; burst scale and ground Z use `$f12/$f13`.  Pvar bytes `+0x4a/+0x4b`
 * start at zero, while `+0x48/+0x49` preserve the two caller controls.
 */
void *effectTargetListEmitterCreateOClass1cd7_Metropolis(
    int targetCount, void *const *targets, int chancePercent,
    unsigned char controlA, unsigned char controlB, float burstScale, float groundZ)
{
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x1CD7, 0x50);
    unsigned char *pvars;
    int i;

    if (moby == 0 || targetCount == 0 || targets == 0 || targets[0] == 0) {
        return 0; /* retail deliberately does not delete an already-created moby */
    }

    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x00FF;
    *(Vec4 *)(moby + MOBY_POSITION) = *(const Vec4 *)((unsigned char *)targets[0] + MOBY_POSITION);
    *(float *)(pvars + 0x40) = burstScale;
    *(float *)(pvars + 0x44) = groundZ;
    pvars[0x48] = controlA;
    pvars[0x49] = controlB;
    pvars[0x4A] = 0;
    pvars[0x4B] = 0;

    for (i = 0; i < targetCount; i++) {
        if (targets[i] != 0 && randomIntMod_Metropolis(100) < chancePercent) {
            short selectedCount = *(short *)(pvars + 0x3C);
            *(void **)(pvars + selectedCount * 4) = targets[i];
            *(short *)(pvars + 0x3C) =
                (short)(*(unsigned short *)(pvars + 0x3C) + 1);
        }
    }

    mobySetStateAndRememberPrevious_Metropolis(moby, 0, -1);
    return moby;
}

/* effectTargetListEmitterUpdate  484 bytes / 121 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a null pvar reaches an intentional null dereference in state 1; normal creation
 *            always supplies pvars
 *
 * ## STATE ZERO INITIALIZES ONCE AND RETURNS
 *
 * State becomes one, the global short lifetime is copied to pvar `+0x3e`, and ground Z `+0x44`
 * is left alone unless it equals exactly -100000.  Only that sentinel triggers a 0.5-unit raised
 * line sample; the stored result receives a +0.1 surface bias.
 *
 * ## ONLY INVALID TARGETS CONTRIBUTE TO THE COMPLETION COUNT
 *
 * Null targets, states `0xfe/0xfd`, mode bit 1, and targets with null pvars increment the invalid
 * count. Valid targets emit debris but do not increment it. Thus equality with selected count
 * means every target is unusable and deletes the emitter; an empty selected list also satisfies
 * equality immediately.
 *
 * ## CONTROL A BYPASSES BOTH NORMAL EXPIRY TESTS
 *
 * While pvar byte `+0x4a` is zero, all-invalid or expired-timer deletes. Once it is nonzero,
 * those tests are skipped and deletion depends solely on byte `+0x4b`. Consequently `(1,0)`
 * keeps the emitter alive indefinitely, whereas `(1,1)` deletes it immediately.
 */
void effectTargetListEmitterUpdate_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    int invalidCount = 0;
    int i;

    if (moby[MOBY_STATE] == 0) {
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        *(unsigned short *)(pvars + 0x3E) = g_targetEmitterTimer;
        if (*(float *)(pvars + 0x44) == -100000.0f) {
            *(float *)(pvars + 0x44) = collSampleRaisedPointLineHit_Metropolis(
                (float *)(moby + MOBY_POSITION), 0, 0, 0.5f) + 0.1f;
        }
        return;
    }
    if (moby[MOBY_STATE] != 1) {
        return;
    }

    if (pvars != 0 && *(short *)(pvars + 0x3C) > 0) {
        for (i = 0; i < *(short *)(pvars + 0x3C); i++) {
            unsigned char *target = *(unsigned char **)(pvars + i * 4);
            float worldPosition[4];

            if (target == 0 || target[MOBY_STATE] == 0xFE || target[MOBY_STATE] == 0xFD
                || (*(unsigned short *)(target + MOBY_MODE_BITS) & 2) != 0
                || *(void **)(target + MOBY_PVAR) == 0) {
                invalidCount++;
                continue;
            }

            effectMotionPVarOffsetToWorld_Metropolis(target, worldPosition);
            weaponImpactBurstEmitDebrisSpray_Metropolis(
                *(float *)(pvars + 0x44), *(float *)(pvars + 0x40), -11.0f,
                worldPosition, g_effectDefaultAnchor, 30, 7, 6, 2, 64, 2);
        }
    }

    /* No null guard: retail dereferences pvars here even when the earlier loop skipped it. */
    if (pvars[0x4A] == 0) {
        if (invalidCount == *(short *)(pvars + 0x3C)
            || vaFastDecTimeShort_Metropolis((short *)(pvars + 0x3E)) != 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        if (pvars[0x4A] == 0) {
            return;
        }
    }
    if (pvars[0x4B] != 0) {
        vaMobyDeleteFunc_Metropolis(moby);
    }
}
