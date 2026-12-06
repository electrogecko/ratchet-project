/* Recovered direct-call oclass 0x1ac debris creation (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

extern void *vaMobyCreateFunc_Metropolis(int oClass, int size);                /* 0x46a400 */
extern float randomFloatRange_Metropolis(float lo, float hi);                  /* 0x474788 */
extern float randomSignedFloatRange_Metropolis(void);                          /* 0x4747e0 */
extern float randomAngleRadians_Metropolis(void);                              /* 0x474840 */
extern int   randomIntRangeInclusive_Metropolis(int lo, int hi);               /* 0x474740 */
extern int   engineRandomBit_Metropolis(void);                                 /* 0x19d650, outside the overlay */
extern void  vecScale_Metropolis(float scale, float *out, const float *in);    /* 0x451f48 */
extern void  mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);         /* 0x46d628 */
extern void  mobySetColorRgb_Metropolis(void *moby, int r, int g, int b);      /* 0x46c8c0 */

extern int   g_debrisCountBase;   /* 0x2468ac, gp-6292 -- an int, lwc1 + cvt.s.w */
extern float g_debrisSpinScale;   /* 0x2468a8, gp-6296 */

#define MOBY_STATE     0x0020   /* byte */
#define MOBY_UPDATE_D  0x0030   /* byte */
#define MOBY_DRAWN     0x0031   /* byte */
#define MOBY_GROUP     0x0032   /* short */
#define MOBY_MODEBITS  0x0034   /* halfword */
#define MOBY_POSITION  0x0010
#define MOBY_SCALE     0x002C
#define MOBY_PVAR      0x0068
#define MOBY_FLAG_BC   0x00BC   /* byte */
#define MOBY_JOINTS    0x00D0
#define MOBY_SPIN_RATE 0x00F0
#define MOBY_TILT      0x00F4
#define MOBY_YAW       0x00F8

#define PV_VELOCITY    0x0000   /* quad */
#define PV_ANGLE_A     0x0010
#define PV_ANGLE_B     0x0014
#define PV_LIFETIME    0x001C
#define PV_FADE_RATE   0x0020
#define PV_DIRECTION   0x0024
#define PV_SPIN_B      0x0028
#define PV_SPIN_A      0x002C

#define DEG_TO_RAD     0.017453292f   /* 0x3c8efa35 */
#define PER_FRAME      0.016666668f   /* 0x3c888889 = 1/60 */

/* metropolisRecoveredDirectCall_003bce08  652 bytes / 163 instructions
 * proposed : effectCreateOClass01acDebris  == metropolisRecoveredDirectCall_003bce08 0x3bce08
 * evidence : callers `attachedMobyDeleteOClass10aeChildWithBurst` and
 *            `attachedMobyResolveAndDeleteOClass10ad` -- both teardown paths that spawn debris.
 *            It creates oclass `0x1ac`, seeds it from a position and a direction, and randomises
 *            eight fields.
 * contract : (const float *position, const float *direction) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x19d650` is outside the overlay TSV, so `engineRandomBit` is named from its use
 *            (result masked with 1); the two gp globals are unnamed elsewhere
 *
 * ## `$5` IS READ AS THE POSITION AND THEN THE REGISTER IS REUSED FOR THE PVARS
 *
 *     daddu $17,$5,$0          ; $17 = position, at entry
 *     ...
 *     lq $2,0($17)             ; read the position quad
 *     lw $17,104($16)          ; $17 = moby->pVar  -- SAME REGISTER
 *
 * The argument survives only until its one use. Every later `$17` reference is the pvars pointer,
 * and the position is never read again. Tracing `$17` from the epilogue backwards gives the wrong
 * answer for the first third of the function.
 *
 * ## THE DEGREES-PER-SECOND CONVERSION APPEARS TWICE, UNFOLDED BOTH TIMES
 *
 *     rate * 0.017453292f * 0.016666668f      /- (pi/180) * (1/60) -/
 *
 * `randomFloatRange(200, 370)` and `randomFloatRange(200, 550)` are each put through the same two
 * multiplies -- degrees per second into radians per frame at 60 Hz. Four `mul.s` where a single
 * folded constant would be two. Same do-not-fold rule as `cameraSetAngularRates` (batch 17) and
 * `effectConfigureModeBurstParams` (batch 24), and the clearest statement yet of what the pair
 * means: **`(pi/180) * (1/60)` is this codebase's degrees-per-second to radians-per-frame idiom.**
 *
 * The second one is additionally negated, so the two spin axes counter-rotate.
 *
 * ## A RANDOM BIT FLIPS BOTH A DIRECTION FLAG AND A TILT
 *
 *     pvars[+0x24] = -1;
 *     if (engineRandomBit() & 1) { pvars[+0x24] = 1; moby[+0xf4] = -moby[+0xf4]; }
 *
 * The default is written **before** the test and overwritten on the taken branch, so `-1` is the
 * common case and `+1` the exception. Both the flag and the tilt flip together -- they are one
 * decision expressed in two fields, and changing one without the other desynchronises them.
 *
 * ## A DISCARDED-LOOKING CALL THAT IS NOT DISCARDED
 *
 *     jal randomAngleRadians          ; result appears unused...
 *       nop
 *     ...
 *     jal randomFloatRange
 *       swc1 $f0,248($16)             ; ...until the NEXT call's delay slot stores it
 *
 * `moby[+0xf8]` receives the *first* call's result, stored from the delay slot of the second.
 * Three of the four `randomAngleRadians` results in this function are consumed this way. Reading
 * a `jal` with a `nop` delay slot as "result unused" is wrong here -- look forward one call.
 *
 * ## The lifetime is a random range derived from a global scaled two ways
 *
 *     n = (float)g_debrisCountBase;                    /- lwc1 + cvt.s.w: an INT global -/
 *     pvars[+0x1c] = randomIntRangeInclusive((int)(n * 0.7f), (int)(n * 1.2f));
 *
 * The same integer feeds both bounds through different scales, giving a +-25%-ish spread around
 * it. `lwc1` + `cvt.s.w` again marks the global as an `int`, the rule from batches 3, 4 and 6.
 *
 * ## Fixed setup before any randomisation
 *
 * `+0x30 = 64`, `+0x32 = 32`, `+0x31 = 1`, `modeBits |= 0x1000`, `state = 0`, `+0xbc = 0`. The
 * `0x1000` bit is the same one `effect109dUpdateCore` sets every frame and
 * `effect109dReleaseAndDetach` clears (Task 13 batches 114-115).
 *
 * The tail is three fixed calls: `vecScale(0.5f, moby+0xd0, moby+0xd0)` (in place -- source and
 * destination are the same pointer), `mobyRefreshTransformBoundsAndGrid`, and
 * `mobySetColorRgb(moby, 144, 144, 0)`.
 *
 * ## Null create is the only early exit, and it returns the null
 *
 * `beqz $16,0x3bd064` jumps straight to the epilogue, which does `daddu $2,$16,$0` -- so the
 * function returns the null pointer rather than a status. Both callers must check.
 */
void *effectCreateOClass01acDebris_Metropolis(const float *position, const float *direction)
{
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x1AC, 128);
    unsigned char *pvars;
    float angleA;
    float angleB;
    float count;

    if (moby == 0) {
        return moby;
    }

    moby[MOBY_UPDATE_D] = 64;
    *(short *)(moby + MOBY_GROUP) = 32;
    moby[MOBY_DRAWN] = 1;
    *(unsigned short *)(moby + MOBY_MODEBITS) =
        (unsigned short)(*(unsigned short *)(moby + MOBY_MODEBITS) | 0x1000);
    moby[MOBY_STATE] = 0;
    moby[MOBY_FLAG_BC] = 0;

    *(Task16QuadWord *)(moby + MOBY_POSITION) = *(const Task16QuadWord *)position;
    pvars = *(unsigned char **)(moby + MOBY_PVAR);

    *(float *)(moby + MOBY_POSITION + 8) += randomFloatRange_Metropolis(0.2f, 0.7f);
    *(float *)(moby + MOBY_POSITION + 0) += direction[0] * 3.0f;
    *(float *)(moby + MOBY_POSITION + 4) += direction[1] * 3.0f;

    *(Task16QuadWord *)(pvars + PV_VELOCITY) = *(const Task16QuadWord *)direction;
    randomSignedFloatRange_Metropolis();

    *(float *)(moby + MOBY_TILT) = randomFloatRange_Metropolis(0.174533f, 3.1415927f);
    *(float *)(moby + MOBY_SPIN_RATE) = randomFloatRange_Metropolis(200.0f, 370.0f);
    *(float *)(pvars + PV_SPIN_A) =
        *(float *)(moby + MOBY_SPIN_RATE) * DEG_TO_RAD * PER_FRAME;

    *(int *)(pvars + PV_DIRECTION) = -1;
    if (engineRandomBit_Metropolis() & 1) {
        *(int *)(pvars + PV_DIRECTION) = 1;
        *(float *)(moby + MOBY_TILT) = -*(float *)(moby + MOBY_TILT);
    }

    *(float *)(moby + MOBY_YAW) = randomAngleRadians_Metropolis();
    *(float *)(pvars + PV_SPIN_B) =
        -(randomFloatRange_Metropolis(200.0f, 550.0f) * DEG_TO_RAD * PER_FRAME);

    angleA = randomAngleRadians_Metropolis();
    *(float *)(pvars + PV_ANGLE_A) = angleA;
    angleB = randomAngleRadians_Metropolis();
    *(float *)(pvars + PV_ANGLE_B) = angleB;

    count = (float)g_debrisCountBase;
    *(int *)(pvars + PV_LIFETIME) =
        randomIntRangeInclusive_Metropolis((int)(count * 0.7f), (int)(count * 1.2f));

    *(float *)(moby + MOBY_SCALE) = *(float *)(moby + MOBY_SCALE) * g_debrisSpinScale;
    *(float *)(pvars + PV_FADE_RATE) =
        randomFloatRange_Metropolis(-1.2f, -0.4f) * PER_FRAME;

    vecScale_Metropolis(0.5f, (float *)(moby + MOBY_JOINTS), (const float *)(moby + MOBY_JOINTS));
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    mobySetColorRgb_Metropolis(moby, 144, 144, 0);

    return moby;
}
