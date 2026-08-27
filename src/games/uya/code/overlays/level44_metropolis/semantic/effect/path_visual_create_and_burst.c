/* Path-visual moby creation and player-distance burst selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes); /* 0x46a400 */
extern int playerProbeNearestActiveCollisionVolume_Metropolis(
    const float *point, float *outDistanceSquared, float radius);    /* 0x4835a8 */

/* This shared constructor receives four independent float arguments, then all eight integer
 * argument registers and eighteen stack words.  Generic names preserve its register-proven
 * interface without inventing meanings that are not established by this caller. */
extern void sharedEffectBurstCreate_Metropolis(float f0, float f1, float f2, float f3,
                                                const float *position,
                                                int i01, int i02, int i03, int i04, int i05,
                                                int i06, int i07, int i08, int i09, int i10,
                                                int i11, int i12, int i13, int i14, int i15,
                                                int i16, int i17, int i18, int i19, int i20,
                                                int i21, int i22, int i23, int i24, int i25); /* 0x3d9760 */

extern float g_effectPathNearPlayerDistance; /* 0x247ad0 */
extern float g_effectPathFarPlayerDistance;  /* 0x247ad4 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_SCALE          0x002C
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_DRAWN          0x0031
#define MOBY_DRAW_DIST      0x0032
#define MOBY_LIGHTS         0x0038
#define MOBY_PVAR           0x0068
#define MOBY_PARENT         0x00B8

#define PV_PRIMARY_VECTOR   0x0000
#define PV_SECONDARY_VECTOR 0x0020
#define PV_COUNTER_A        0x0034
#define PV_COUNTER_B        0x0038
#define PV_FLOAT_F12        0x003C
#define PV_WORD_A           0x0044
#define PV_WORD_B           0x0048
#define PV_FLOAT_F14        0x004C

/* effectPathVisualCreateOClass1b79  228 bytes / 57 instructions
 * contract : (void *parent, const Vec4 *primary, const Vec4 *secondary,
 *             int wordA, int wordB, float valueF12, float scale, float valueF14) -> void *
 * confidence: high
 * matchable: likely NO -- allocation-success scheduling and 128-bit copies are hand-arranged
 * risks    : the semantic meanings of the three pvar scalars and two words are not exposed by
 *            this function; their ABI lanes and exact destinations are nevertheless certain
 *
 * ## EIGHT ARGUMENTS, AND THE MOBY IS RETURNED
 *
 * Integer-class arguments occupy `$4..$8`, while the three independent float lanes occupy
 * `$f12..$f14`.  Ghidra loses `$8` and `$f13`, then types the function void even though the
 * common epilogue explicitly copies the created moby (or null) into `$2`.
 *
 * ## THE ALLOCATOR'S INITIAL PVAR VECTOR BECOMES THE MOBY POSITION
 *
 * Retail loads pvar `+0x00` before overwriting it with `primary`, and copies that old 128-bit
 * value to moby position.  This implies allocator/template initialization that is not visible
 * in this function.  Substituting either caller vector as the initial position changes behavior.
 *
 * ## LIGHTING IS INHERITED AS ONE 64-BIT VALUE
 *
 * Parent `+0x38` is copied to the child's same offset with `ld`/`sd`; this preserves both packed
 * lighting words together.  The pvar counters at `+0x34/+0x38` are the only explicit zeroing.
 */
void *effectPathVisualCreateOClass1b79_Metropolis(
    void *parentPtr, const Vec4 *primary, const Vec4 *secondary,
    int wordA, int wordB, float valueF12, float scale, float valueF14)
{
    unsigned char *parent = (unsigned char *)parentPtr;
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x1B79, 0x80);
    unsigned char *pvars;

    if (moby == 0) {
        return 0;
    }

    moby[MOBY_UPDATE_DIST] = 0xFF;
    moby[MOBY_DRAWN] = 1;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x00FF;
    moby[MOBY_STATE] = 0;
    *(void **)(moby + MOBY_PARENT) = parent;
    *(unsigned long long *)(moby + MOBY_LIGHTS) =
        *(const unsigned long long *)(parent + MOBY_LIGHTS);

    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    *(Vec4 *)(moby + MOBY_POSITION) = *(const Vec4 *)(pvars + PV_PRIMARY_VECTOR);
    *(Vec4 *)(pvars + PV_PRIMARY_VECTOR) = *primary;
    *(Vec4 *)(pvars + PV_SECONDARY_VECTOR) = *secondary;
    *(float *)(pvars + PV_FLOAT_F12) = valueF12;
    *(int *)(pvars + PV_WORD_A) = wordA;
    *(int *)(pvars + PV_WORD_B) = wordB;
    *(int *)(pvars + PV_COUNTER_A) = 0;
    *(int *)(pvars + PV_COUNTER_B) = 0;
    *(float *)(pvars + PV_FLOAT_F14) = valueF14;
    *(float *)(moby + MOBY_SCALE) = scale;
    return moby;
}

/* effectPathVisualEmitDistanceBurst  500 bytes / 125 instructions
 * contract : (const Vec4 *position, int unused, const void *anchor, float scale) -> void
 * confidence: high
 * matchable: unlikely -- thirty-argument setup and duplicated preset arms are hand-scheduled
 * risks    : the shared constructor's generic fields remain unnamed; every literal and lane is
 *            preserved, including the eight repeated anchor-pointer stack arguments
 *
 * ## THE SECOND INTEGER ARGUMENT IS GENUINELY UNUSED
 *
 * Callers pass 20 in `$5`, but the function never saves or reads it before reusing `$5` for the
 * probe output pointer.  `$4` supplies the position, `$6` supplies the repeated burst anchor,
 * and scale travels independently in `$f12`.
 *
 * ## THE PROBE COPY FORCES W TO 0.5, AND RESULT ZERO IS REJECTED
 *
 * XYZ comes from the caller position while W is replaced with exactly 0.5.  A burst is emitted
 * only for a strictly positive probe result: return zero follows the same no-burst path as a
 * negative miss, even though the shared probe otherwise treats zero as a valid result code.
 *
 * ## THREE DISTANCE BANDS SELECT THREE EXACT PRESETS
 *
 * The probe writes squared distance, so both global thresholds are squared before comparison.
 * The near comparison is strict; equality enters the middle band.  The far comparison is
 * inclusive, so equality selects the far preset.  All bands use `scale * 0.4f`, three zero float
 * lanes, flag `0x10000`, and the same anchor in integer slots 16 through 24.
 */
void effectPathVisualEmitDistanceBurst_Metropolis(
    const Vec4 *position, int unused, const void *anchor, float scale)
{
    Vec4 probePoint = *position;
    float distanceSquared;
    int presetA;
    int presetB;
    int presetC;

    (void)unused; /* retail overwrites `$5` without reading the caller's value */
    probePoint.w = 0.5f;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(
            (const float *)&probePoint, &distanceSquared, 96.0f) <= 0) {
        return;
    }

    if (distanceSquared
        < g_effectPathNearPlayerDistance * g_effectPathNearPlayerDistance) {
        presetA = 5;
        presetB = 5;
        presetC = 5;
    } else if (distanceSquared
               < g_effectPathFarPlayerDistance * g_effectPathFarPlayerDistance) {
        presetA = 2;
        presetB = 0;
        presetC = 3;
    } else {
        presetA = 0;
        presetB = 0;
        presetC = 2;
    }

    sharedEffectBurstCreate_Metropolis(
        scale * 0.4f, 0.0f, 0.0f, 0.0f, (const float *)position,
        0, presetA, 0, presetB, presetC, 0, 0,
        0, 0, 0, 0, 0, 0, 0x00010000, 0,
        (int)anchor, (int)anchor, (int)anchor, (int)anchor,
        (int)anchor, (int)anchor, (int)anchor, (int)anchor,
        (int)anchor, 0);
}
