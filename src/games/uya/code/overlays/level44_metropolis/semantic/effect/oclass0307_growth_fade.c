/* OClass 0307 growth/fade effect creation and update
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);          /* 0x46a400 */
extern void vaMobyDeleteFunc_Metropolis(void *moby);                          /* 0x46a7b0 */
extern void mobyCopyCurrentPlayerMobyLightState_Metropolis(void *moby);       /* 0x47a278 */
extern void mobySetColorRgb_Metropolis(void *moby, int r, int g, int b);      /* 0x46c8c0 */
extern float randomAngleRadians_Metropolis(void);                             /* 0x474840 */
extern void effectMotionGetMovementAxisVector_Metropolis(const float *position,
                                                          float *out, int mode); /* 0x47ecc0 */
extern void matrixOrientToNegatedVector_Metropolis(float *matrix,
                                                    const float *direction,
                                                    float *scratch);          /* 0x47f000 */
extern void matrixExtractEulerLikeRotation_Metropolis(const float *matrix,
                                                       float *rotation);       /* 0x47a420 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);         /* 0x46d628 */

extern int g_effectMotionUsesMovementAxis; /* 0x242b3c */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

#define MOBY_POSITION     0x0010
#define MOBY_ALPHA        0x0023
#define MOBY_SCALE        0x002C
#define MOBY_UPDATE_DIST  0x0030
#define MOBY_DRAW_DIST    0x0032
#define MOBY_PVAR         0x0068
#define MOBY_MATRIX       0x00C0
#define MOBY_ROTATION     0x00F0

#define PV_SCALE_FACTOR   0x0000
#define PV_ALPHA_STEP     0x0004

/* effectOClass0307Create  344 bytes / 86 instructions
 * contract : (const Vec4 *position, const Vec4 *rotation, unsigned char alphaStep,
 *             float initialScale, float perFrameScaleFactor) -> Moby *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : source-level interleaving of float and integer parameters is ABI-ambiguous; the
 *            chosen order follows the register-proven data roles and corrected wrapper callers
 *
 * ## GHIDRA DROPPED BOTH THE RETURN VALUE AND `$f13`
 *
 * `$f12` multiplies the new moby's scale once; `$f13` is stored at pvar `+0x00` and multiplies
 * scale on every update. The export shows only the first float and types the function `void`.
 * Retail explicitly leaves the created moby in `$2`, and the caller at `0x428338` branches on it
 * before recoloring the result. This is the fifth confirmed dropped return value.
 *
 * ## RANDOM Z ROTATION IS USUALLY COMPUTED AND OVERWRITTEN
 *
 * `randomAngleRadians` always advances the RNG and stores moby rotation Z. If all three supplied
 * XYZ rotation components are nonzero, the complete supplied quad immediately overwrites it. If
 * any component is zero and global `0x242b3c` is enabled, the matrix-derived rotation overwrites
 * it too. The random value survives only when a component is zero and the global is disabled.
 * Do not sink the random call into that last arm; its RNG side effect occurs on every creation.
 *
 * ## ANY ZERO COMPONENT REJECTS THE ENTIRE SUPPLIED ROTATION
 *
 * This is `(x == 0 || y == 0 || z == 0)`, not an all-zero-vector check. The first comparison's
 * branch delay slot loads global `0x242b3c`; that load still occurs and becomes dead when all
 * components are nonzero. When derivation is enabled, the function gets a movement-axis vector
 * from position, orients the moby's matrix to its negation, then extracts Euler-like rotation.
 *
 * Collision/transform refresh occurs after either orientation path. The pvar allocation is 0x80
 * bytes even though this pair reads only the factor word and alpha-step byte at its start.
 */
void *effectOClass0307Create_Metropolis(const Vec4 *position, const Vec4 *rotation,
                                         unsigned char alphaStep, float initialScale,
                                         float perFrameScaleFactor)
{
    unsigned char *moby;
    unsigned char *pvars;
    float direction[4];
    float matrixScratch[12];
    int movementAxisEnabled;

    moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x0307, 0x80);
    if (moby == 0) {
        return 0;
    }

    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    mobyCopyCurrentPlayerMobyLightState_Metropolis(moby);
    mobySetColorRgb_Metropolis(moby, 0x28, 0x28, 0x46);
    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x40;
    *(float *)(moby + MOBY_SCALE) *= initialScale;
    pvars[PV_ALPHA_STEP] = alphaStep;
    *(float *)(pvars + PV_SCALE_FACTOR) = perFrameScaleFactor;
    *(Vec4 *)(moby + MOBY_POSITION) = *position;

    *(float *)(moby + MOBY_ROTATION + 8) = randomAngleRadians_Metropolis();
    movementAxisEnabled = g_effectMotionUsesMovementAxis; /* unconditional retail delay-slot load */
    if (rotation->x == 0.0f || rotation->y == 0.0f || rotation->z == 0.0f) {
        if (movementAxisEnabled != 0) {
            effectMotionGetMovementAxisVector_Metropolis(
                (float *)(moby + MOBY_POSITION), direction, 0);
            matrixOrientToNegatedVector_Metropolis(
                (float *)(moby + MOBY_MATRIX), direction, matrixScratch);
            matrixExtractEulerLikeRotation_Metropolis(
                (float *)(moby + MOBY_MATRIX), (float *)(moby + MOBY_ROTATION));
        }
    } else {
        *(Vec4 *)(moby + MOBY_ROTATION) = *rotation;
    }

    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}

/* effectOClass0307Update  172 bytes / 43 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `MOBY_ALPHA` follows the visible color/fade use; the field's engine-level name is
 *            not independently pinned here
 *
 * ## SCALE IS EXPONENTIAL, ALPHA IS MODULO-256
 *
 * Every frame performs `scale *= pvar[0]`. The create callers commonly supply 1.025, so this is
 * growth, not a fixed size. Alpha at moby `+0x23` then subtracts the byte step with `subu` and
 * `sb`; it wraps modulo 256 before the unsigned deletion test.
 *
 * The moby is deleted when `newAlpha <= alphaStep`, encoded as `sltu step,newAlpha` followed by
 * `bnez` to keep it. This deletes one step before a conventional `newAlpha == 0` fade endpoint.
 * Preserve the post-subtract comparison and unsigned senses.
 *
 * ## ORIENTATION REFRESH IS GATED, BUT SCALE AND FADE ARE NOT
 *
 * Global `0x242b3c` is loaded before scale multiplication. When nonzero, the same three-call
 * movement-axis/matrix/Euler chain used during creation refreshes orientation. Scale and alpha
 * still advance when it is zero.
 */
void effectOClass0307Update_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars;
    float direction[4];
    float matrixScratch[12];
    unsigned char alpha;
    unsigned char step;
    int refreshOrientation = g_effectMotionUsesMovementAxis != 0;

    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    *(float *)(moby + MOBY_SCALE) *= *(float *)(pvars + PV_SCALE_FACTOR);
    if (refreshOrientation) {
        effectMotionGetMovementAxisVector_Metropolis(
            (float *)(moby + MOBY_POSITION), direction, 0);
        matrixOrientToNegatedVector_Metropolis(
            (float *)(moby + MOBY_MATRIX), direction, matrixScratch);
        matrixExtractEulerLikeRotation_Metropolis(
            (float *)(moby + MOBY_MATRIX), (float *)(moby + MOBY_ROTATION));
    }

    step = pvars[PV_ALPHA_STEP];
    alpha = (unsigned char)(moby[MOBY_ALPHA] - step);
    moby[MOBY_ALPHA] = alpha;
    if (alpha <= pvars[PV_ALPHA_STEP]) { /* retail reloads the byte step */
        vaMobyDeleteFunc_Metropolis(moby);
    }
}
