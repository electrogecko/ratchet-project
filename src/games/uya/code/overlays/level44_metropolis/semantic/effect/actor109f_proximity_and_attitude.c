/* 109f proximity cache, attack response, motion measure and attitude refresh
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vecDistance3_Metropolis(const float *a, const float *b);            /* 0x4520a0 */
extern float vecLength_Metropolis(const float *v);                               /* 0x451ff0 */
extern float vaFastArcTan_Metropolis(float x, float y);                          /* 0x452570 */
extern float angleAbsDelta_Metropolis(float a, float b);                         /* 0x452ff0 */
extern void dampFloatTowardTargetWithSnap_Metropolis(float *value, void *state,
                                                      float target, float rate,
                                                      float snap, float zero);    /* 0x477e90 */
extern void springAngleToTargetWithClamp_Metropolis(float *angle, void *state,
                                                     int zero, float target,
                                                     float a, float b, float c);  /* 0x478480 */
extern void *mobyAttitudeGetController_Metropolis(void *moby);                   /* 0x4854a8 */
extern void mobyAttitudeCheckAnchorObstruction_Metropolis(void *moby,
                                                           void *controller);     /* 0x485458 */
extern void mobyAttitudeRefreshGroundContact_Metropolis(void *moby,
                                                         void *controller,
                                                         float zero);             /* 0x485218 */
extern void effect109fUpdateControllerYawAndDelta_Metropolis(
    void *moby, void *controller, const float *target, void *scratchA, void *scratchB,
    float attackAngle);                                                           /* 0x4028e8 */
extern void mobyAttitudeApplyDirectionOffset_Metropolis(void *moby,
                                                         void *controller);       /* 0x484c08 */
extern void mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(
    void *moby, void *controller, const float *target);                           /* 0x484df0 */
extern void mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(
    void *moby, void *controller, float attackAngle);                             /* 0x4856b0 */
extern void mobyAttitudeAccumulateFrameStats_Metropolis(void);                   /* 0x4858f8 */

extern int g_effectPhaseClock;                    /* 0x2412ac */
extern void *g_playerSlots[8];                    /* 0x2594a0 */
extern float g_effect109fNearPlayerRadius;        /* 0x2473f8 */
extern float g_effect109fFarPlayerRadius;         /* 0x2473fc */
extern float g_effect109fFrontHalfAngleDegrees;   /* 0x247400 */

typedef struct QuadBytes { unsigned char bytes[16]; } QuadBytes;

int effect109fRefreshAttitudeControllerState_Metropolis(
    void *moby, const float *target, float attackAngle);

#define MOBY_POSITION 0x0010
#define MOBY_STATE    0x0020
#define MOBY_SPEED    0x0048
#define MOBY_PVAR     0x0068
#define MOBY_ROT_Z    0x00F8

/* effect109fHasNearbyPlayerInFront  300 bytes / 75 instructions
 * contract : (void *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player `+0x2524` is dereferenced without a secondary null check
 *
 * ## THE EIGHT-WAY CACHE IS PARTITIONED BY MOBY ARRAY INDEX
 *
 * A scan runs only when `(phaseClock & 7) == ((signed)mobyAddress >> 8 & 7)`; other frames return
 * cached pvar word `+0x37c`. Near radius accepts regardless of facing. Between near and far,
 * facing uses `atan2(dx,dy)` versus moby Z rotation and a degree global converted to radians.
 */
int effect109fHasNearbyPlayerInFront_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    int i;

    if ((g_effectPhaseClock & 7) != ((((int)moby) >> 8) & 7))
        return *(int *)(pvars + 0x37C);

    for (i = 0; i < 8; i++) {
        if (g_playerSlots[i] != 0) {
            unsigned char *playerMoby = *(unsigned char **)((unsigned char *)g_playerSlots[i] + 0x2524);
            float distance = vecDistance3_Metropolis(
                (float *)(playerMoby + MOBY_POSITION), (float *)(moby + MOBY_POSITION));
            if (distance <= g_effect109fFarPlayerRadius) {
                if (distance <= g_effect109fNearPlayerRadius
                    || angleAbsDelta_Metropolis(
                           vaFastArcTan_Metropolis(
                               *(float *)(playerMoby + MOBY_POSITION) - *(float *)(moby + MOBY_POSITION),
                               *(float *)(playerMoby + MOBY_POSITION + 4) - *(float *)(moby + MOBY_POSITION + 4)),
                           *(float *)(moby + MOBY_ROT_Z))
                       <= g_effect109fFrontHalfAngleDegrees * 0.017453292f) {
                    *(int *)(pvars + 0x37C) = 1;
                    return 1;
                }
            }
        }
    }
    *(int *)(pvars + 0x37C) = 0;
    return 0;
}

/* effect109fApplyAttackVectorDamaged  268 bytes / 67 instructions
 * contract : (void *moby, const float *target, float attackAngle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Heading changes above five degrees store the new attack angle and increment pvar `+0x28c`.
 * Flag `+0xa8` bit 0x10 is set only around attitude refresh and restored exactly afterward.
 * A distance beyond twice radius `+0xa4` triggers a seven-argument angular spring call.
 * Retail also saves the moby's position quad to stack at entry and never reads that copy.
 */
void effect109fApplyAttackVectorDamaged_Metropolis(
    void *mobyPtr, const float *target, float attackAngle)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned int savedFlags = *(unsigned int *)(pvars + 0xA8);

    if (angleAbsDelta_Metropolis(*(float *)(pvars + 0x278), attackAngle) > 0.08726646f) {
        *(float *)(pvars + 0x258) = attackAngle;
        *(int *)(pvars + 0x28C) += 1;
    }
    *(unsigned int *)(pvars + 0xA8) = savedFlags | 0x10;
    effect109fRefreshAttitudeControllerState_Metropolis(moby, target, attackAngle);
    *(int *)(pvars + 0x374) = 0;
    if (vecDistance3_Metropolis((float *)(moby + MOBY_POSITION), target)
        > *(float *)(pvars + 0xA4) * 2.0f) {
        springAngleToTargetWithClamp_Metropolis(
            (float *)(moby + MOBY_ROT_Z), pvars + 0x124, 0, attackAngle,
            *(float *)(pvars + 0x84), *(float *)(pvars + 0x88), *(float *)(pvars + 0x8C));
    }
    *(unsigned int *)(pvars + 0xA8) = savedFlags;
}

/* effect109fMeasureMotionVector  240 bytes / 60 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Motion length at pvar `+0x110`, divided by approximately 0.1, is clamped to 0.7..1.1 and
 * damped into moby `+0x48`. If the resulting float is exactly zero, a distance to pvar `+0x310`
 * is computed and discarded—a genuine dead call whose side effects are only any callee globals.
 */
void effect109fMeasureMotionVector_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    float scaled = vecLength_Metropolis((float *)(pvars + 0x110)) / 0.10000001f;
    float target = 1.1f;

    if (scaled <= 1.1f) {
        target = scaled;
        if (scaled < 0.0f) target = 0.0f;
    }
    if (target < 0.7f) target = 0.7f;
    dampFloatTowardTargetWithSnap_Metropolis(
        (float *)(moby + MOBY_SPEED), pvars + 0x254, target, 0.1f, 0.1f, 0.0f);
    if (*(float *)(moby + MOBY_SPEED) == 0.0f)
        (void)vecDistance3_Metropolis((float *)(moby + MOBY_POSITION), (float *)(pvars + 0x310));
}

/* effect109fRefreshAttitudeControllerState  340 bytes / 85 instructions
 * contract : (void *moby, const float *target, float attackAngle) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Null controller returns 8. A controller already stamped with the current phase returns cached
 * result `+0x94`. Otherwise previous/current results rotate, optional obstruction runs, and stale
 * controllers (two or more ticks, or stamp zero) receive a full ground/contact reset before the
 * five-controller-call pipeline. The new cached `+0x94` is returned.
 */
int effect109fRefreshAttitudeControllerState_Metropolis(
    void *moby, const float *target, float attackAngle)
{
    unsigned char *controller = (unsigned char *)mobyAttitudeGetController_Metropolis(moby);
    unsigned char scratchA[16], scratchB[16];
    int lastFrame;

    if (controller == 0) return 8;
    lastFrame = *(int *)(controller + 0xBC);
    if (g_effectPhaseClock == lastFrame) return *(int *)(controller + 0x94);

    *(int *)(controller + 0x98) = *(int *)(controller + 0x94);
    *(int *)(controller + 0x94) = 0;
    if ((*(unsigned int *)(controller + 0x38) & 0x100) == 0)
        mobyAttitudeCheckAnchorObstruction_Metropolis(moby, controller);

    if (g_effectPhaseClock - lastFrame > 1 || lastFrame == 0) {
        mobyAttitudeRefreshGroundContact_Metropolis(moby, controller, 0.0f);
        *(float *)(controller + 0xB4) = 0.0f;
        controller[0xEA] = 0xFF;
        *(unsigned int *)(controller + 0x9C) &= ~2u;
        *(QuadBytes *)(controller + 0xA0) = (QuadBytes){{0}};
        *(int *)(controller + 0x80) = 0;
    }
    *(int *)(controller + 0xBC) = g_effectPhaseClock;
    effect109fUpdateControllerYawAndDelta_Metropolis(
        moby, controller, target, scratchA, scratchB, attackAngle);
    mobyAttitudeApplyDirectionOffset_Metropolis(moby, controller);
    mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(moby, controller, target);
    mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(moby, controller, attackAngle);
    mobyAttitudeAccumulateFrameStats_Metropolis();
    return *(int *)(controller + 0x94);
}
