/* 109f event creation, paired visual upkeep/release, and gated attitude refresh
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int family2ObjectIsLocalOwner_Metropolis(void *event);                         /* 0x530fb0 */
extern void *family2ObjectCreateOrReuseMoby_Metropolis(int oClass, int uid, int object,
                                                        int local, int sequence);       /* 0x531248 */
extern void vaSoundPlayByOClassFunc_Metropolis(int sound, int a, void *moby,
                                                int oClass);                            /* 0x4b7958 */
extern float collSampleRaisedPointLineHit_Metropolis(float *point, int a, int b,
                                                      float raise);                     /* 0x476108 */
extern void family2ObjectRegisterActiveActorTarget_Metropolis(int actorUid, int mode); /* 0x52f7c0 */
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out);   /* 0x46bb60 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);                  /* 0x46d628 */
extern void effectPulseChildrenForParent_Metropolis(void *moby, int oClass);           /* 0x3c9218 */
extern void attachedMoby10aePulseChildrenForParent_Metropolis(void *moby, int oClass); /* 0x408138 */
extern void effect109fInitRuntimeState_Metropolis(void *moby);                         /* 0x401bb8 */
extern void mobyGetColorRgb_Metropolis(void *moby, int *r, int *g, int *b);            /* 0x46c8f0 */
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);             /* 0x4520d0 */
extern float vecDistance3_Metropolis(const float *a, const float *b);                   /* 0x4520a0 */
extern void mobyRefreshEffectFacingVector_Metropolis(void *moby);                      /* 0x476ed8 */
extern void mobySetColorRgb_Metropolis(void *moby, int r, int g, int b);               /* 0x46c8c0 */
extern void matrixFromEuler3x3_Metropolis(void *matrix, const float *rotation);         /* 0x452718 */
extern int effect109fApplyDamageAndMotion_Metropolis(void *moby, void *pulse,
                                                      int actorUid, int a, int b);       /* 0x4020b8 */
extern void effect109fProcessActorEvents_Metropolis(int actorUid, void *moby);          /* 0x400318 */
extern void effectEmitImpactBurst_Metropolis(float f12, float f13, float f14, float f15,
                                              float f16, float f17, float f18, float f19,
                                              void *moby, int count, const float *anchor,
                                              int alpha, int life, int i9, int i10, int i11,
                                              int stack0, int stack1);                  /* 0x47f8d0 */
extern void vaMobyDeleteFunc_Metropolis(void *moby);                                   /* 0x46a7b0 */
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state,
                                                        int previous);                  /* 0x475180 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);                 /* 0x4b74c8 */
extern void *mobyAttitudeGetController_Metropolis(void *moby);                         /* 0x4854a8 */
extern void mobyAttitudeCheckAnchorObstruction_Metropolis(void *moby, void *controller); /* 0x485458 */
extern void mobyAttitudeRefreshGroundContact_Metropolis(void *moby, void *controller,
                                                         float zero);                   /* 0x485218 */
extern void effect109fUpdateControllerYawAndDelta_Metropolis(
    void *moby, void *controller, const float *target, void *scratchA, void *scratchB,
    float attackAngle);                                                                 /* 0x4028e8 */
extern void effect109fResolveAttitudeControllerOffset_Metropolis(
    void *moby, void *controller, const float *source, float *out);                     /* 0x4025d8 */
extern void mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(
    void *moby, void *controller, const float *target);                                /* 0x484df0 */
extern void mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(
    void *moby, void *controller, float angle);                                        /* 0x4856b0 */
extern void mobyAttitudeAccumulateFrameStats_Metropolis(void);                         /* 0x4858f8 */

extern int g_effectPhaseClock;                    /* 0x2412ac */
extern float vaGAME_CAMERA_Metropolis[4];         /* 0x24a040 */
extern float g_effectDefaultAnchor[4];            /* 0x242ab0 */

typedef struct Vec4 { float x, y, z, w; } Vec4;

#define MOBY_POSITION    0x0010
#define MOBY_STATE       0x0020
#define MOBY_UPDATE_DIST 0x0030
#define MOBY_DRAWN       0x0031
#define MOBY_DRAW_DIST   0x0032
#define MOBY_MODE_BITS   0x0034
#define MOBY_PVAR        0x0068
#define MOBY_SHADOW      0x006F
#define MOBY_COLL_DATA   0x0098
#define MOBY_ROT_MATRIX  0x00C0
#define MOBY_ROTATION    0x00F0

/* effect109fCreateFromEvent  432 bytes / 108 instructions
 * contract : (int actorUid, void *unused, void *event) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : actorTargetMode is left allocator-initialized when event target index is -1
 *
 * `$5` is genuinely unused, while `$4` registers a nonnegative actor target. Ground Z is sampled
 * with a hidden 0.5 float. Reset health is converted by plain truncation, despite Ghidra's FCSR
 * ROUND/FLOOR rendering. Sound is suppressed only during the first 60 phase ticks.
 */
void *effect109fCreateFromEvent_Metropolis(int actorUid, void *unused, void *eventPtr)
{
    unsigned char *event = (unsigned char *)eventPtr;
    int local = family2ObjectIsLocalOwner_Metropolis(event);
    unsigned char *moby = (unsigned char *)family2ObjectCreateOrReuseMoby_Metropolis(
        0x109F, *(int *)(event + 0x0C), *(int *)(event + 0x04), local, *(int *)(event + 0x18));
    unsigned char *pvars;
    int targetIndex;
    (void)unused;
    if (moby == 0) return 0;
    if (g_effectPhaseClock >= 61) vaSoundPlayByOClassFunc_Metropolis(1, 0, moby, 0x109F);
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x007F;
    moby[MOBY_UPDATE_DIST] = 0x7F;
    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x20;
    *(float *)(moby + MOBY_POSITION + 8) = collSampleRaisedPointLineHit_Metropolis(
        (float *)(moby + MOBY_POSITION), 0, 0, 0.5f);

    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    *(void **)(pvars + 0x00) = pvars + 0x30;
    *(void **)(pvars + 0x0C) = pvars + 0x220;
    *(void **)(pvars + 0x10) = pvars + 0x160;
    *(void **)(pvars + 0x1C) = pvars + 0x70;
    *(int *)(pvars + 0x370) = -1;
    moby[MOBY_STATE] = 0;
    *(int *)(pvars + 0x360) = 0;
    *(int *)(pvars + 0x34C) = 0;
    *(float *)(pvars + 0x30) = *(float *)(pvars + 0x3D0);
    *(int *)(pvars + 0x2CC) = 0;
    *(short *)(pvars + 0x34) = (short)(int)*(float *)(pvars + 0x3D0);
    pvars[0x3E] = 1;
    targetIndex = *(int *)(event + 0x1C);
    *(int *)(pvars + 0x2B8) = targetIndex;
    *(int *)(pvars + 0x36C) = 0;
    *(int *)(pvars + 0x290) = 0;
    if (targetIndex != -1) {
        *(int *)(pvars + 0x2F0) = targetIndex < 2 ? targetIndex : 6;
        family2ObjectRegisterActiveActorTarget_Metropolis(actorUid, *(int *)(pvars + 0x2F0));
    }
    if (*(void **)(pvars + 0x270) != 0)
        mobyGetJointWorldPosition_Metropolis(moby, 0,
            (float *)((unsigned char *)*(void **)(pvars + 0x270) + MOBY_POSITION));
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    if (*(void **)(pvars + 0x270) != 0)
        mobyRefreshTransformBoundsAndGrid_Metropolis(*(void **)(pvars + 0x270));
    effectPulseChildrenForParent_Metropolis(moby, 0x109F);
    attachedMoby10aePulseChildrenForParent_Metropolis(moby, 0x109F);
    return moby;
}

/* effect109fUpdateLinkedVisualsAndEvents  388 bytes / 97 instructions
 * contract : (void *moby, int actorUid) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : null pvars still pass literal address 0x160 to damage handling
 *
 * State zero initializes runtime and snapshots position at pvar `+0x350`. A paired 109e inherits
 * RGB, joint-zero position, and only rotation X/Y before matrix rebuild. Each drawn moby refreshes
 * facing only inside a 16-unit camera radius. Damage and actor events always run; return is zero.
 */
int effect109fUpdateLinkedVisualsAndEvents_Metropolis(void *mobyPtr, int actorUid)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    int rgb[3];
    if (moby[MOBY_STATE] == 0) {
        effect109fInitRuntimeState_Metropolis(moby);
        *(Vec4 *)(pvars + 0x350) = *(Vec4 *)(moby + MOBY_POSITION);
    }
    mobyGetColorRgb_Metropolis(moby, &rgb[0], &rgb[1], &rgb[2]);
    if (pvars != 0 && *(void **)(pvars + 0x270) != 0) {
        unsigned char *pair = *(unsigned char **)(pvars + 0x270);
        if (moby[MOBY_DRAWN] != 0
            && vecDistanceSquared_Metropolis(vaGAME_CAMERA_Metropolis,
                                              (float *)(moby + MOBY_POSITION)) < 256.0f) {
            mobyRefreshEffectFacingVector_Metropolis(moby); moby[MOBY_SHADOW] = 0x0F;
        }
        if (pair[MOBY_DRAWN] != 0
            && vecDistanceSquared_Metropolis(vaGAME_CAMERA_Metropolis,
                                              (float *)(pair + MOBY_POSITION)) < 256.0f) {
            mobyRefreshEffectFacingVector_Metropolis(pair); pair[MOBY_SHADOW] = 0x0F;
        }
        mobySetColorRgb_Metropolis(pair, rgb[0], rgb[1], rgb[2]);
        mobyGetJointWorldPosition_Metropolis(moby, 0, (float *)(pair + MOBY_POSITION));
        *(float *)(pair + MOBY_ROTATION) = *(float *)(moby + MOBY_ROTATION);
        *(float *)(pair + MOBY_ROTATION + 4) = *(float *)(moby + MOBY_ROTATION + 4);
        matrixFromEuler3x3_Metropolis(pair + MOBY_ROT_MATRIX, (float *)(pair + MOBY_ROTATION));
    }
    effect109fApplyDamageAndMotion_Metropolis(
        moby, pvars != 0 ? pvars + 0x160 : (void *)0x160, actorUid, 0, 0);
    effect109fProcessActorEvents_Metropolis(actorUid, moby);
    return 0;
}

/* effect109fDeletePairedMobyAndFinish  376 bytes / 94 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : paired pointer is used and deleted without a null check
 *
 * Parent and pair each receive identical eighteen-argument impact bursts. The pair is deleted,
 * state becomes 0x25, collData clears, mode bit 0x1000 clears while 0x41 sets, and sounds stop.
 */
void effect109fDeletePairedMobyAndFinish_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    void *pair = *(void **)(pvars + 0x270);
#define RELEASE_BURST(target) effectEmitImpactBurst_Metropolis( \
    3.0f,7.0f,4.0f,7.0f,-1.0f,-1.0f,1.0f,1.0f, \
    (target),15,g_effectDefaultAnchor,255,180,0,0,35,0,3)
    vaSoundPlayByOClassFunc_Metropolis(3, 0, moby, 0x109E);
    RELEASE_BURST(moby);
    RELEASE_BURST(pair);
    vaMobyDeleteFunc_Metropolis(pair);
    *(void **)(pvars + 0x270) = 0;
    mobySetStateAndRememberPrevious_Metropolis(moby, 0x25, -1);
    *(void **)(moby + MOBY_COLL_DATA) = 0;
    *(unsigned short *)(moby + MOBY_MODE_BITS) =
        (unsigned short)((*(unsigned short *)(moby + MOBY_MODE_BITS) | 0x41) & 0xEFFF);
    soundStopHandlesForOwner_Metropolis(moby, 1);
#undef RELEASE_BURST
}

/* effect109fRefreshAttitudeGateForTarget  428 bytes / 107 instructions
 * contract : (void *moby, const float *target, int updateYaw, float attackAngle) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : controller `+0x34` is read before the null check, so null controller faults
 *
 * Targets closer than controller radius return zero. A new-frame update temporarily sets flag 4,
 * resets selected stale fields, optionally runs yaw update only when mode equals one, resolves a
 * VU offset, and restores the original flags exactly. Same-frame calls return cached `+0x94`.
 */
int effect109fRefreshAttitudeGateForTarget_Metropolis(
    void *moby, const float *target, int updateYaw, float attackAngle)
{
    unsigned char *controller = (unsigned char *)mobyAttitudeGetController_Metropolis(moby);
    float distance = vecDistance3_Metropolis((float *)((unsigned char *)moby + MOBY_POSITION), target);
    unsigned int savedFlags;
    Vec4 source, scratchA, scratchB;
    int lastFrame;

    /* Retail dereferences controller here before testing it. */
    if (distance < *(float *)(controller + 0x34)) return 0;
    if (controller == 0) return 8;
    if (g_effectPhaseClock == *(int *)(controller + 0xBC)) return *(int *)(controller + 0x94);

    savedFlags = *(unsigned int *)(controller + 0x38);
    *(int *)(controller + 0xA8) = 0;
    *(int *)(controller + 0x98) = *(int *)(controller + 0x94);
    *(unsigned int *)(controller + 0x38) = savedFlags | 4;
    *(int *)(controller + 0x94) = 0;
    if ((savedFlags & 0x100) == 0) mobyAttitudeCheckAnchorObstruction_Metropolis(moby, controller);
    source = *(Vec4 *)((unsigned char *)moby + MOBY_POSITION);
    lastFrame = *(int *)(controller + 0xBC);
    if (g_effectPhaseClock - lastFrame > 1 || lastFrame == 0) {
        mobyAttitudeRefreshGroundContact_Metropolis(moby, controller, 0.0f);
        *(float *)(controller + 0xB4) = 0.0f;
        controller[0xEA] = 0xFF;
        *(unsigned int *)(controller + 0x9C) &= ~2u;
        *(int *)(controller + 0x80) = 0;
    }
    *(int *)(controller + 0xBC) = g_effectPhaseClock;
    if (updateYaw == 1)
        effect109fUpdateControllerYawAndDelta_Metropolis(
            moby, controller, target, &scratchA, &scratchB, attackAngle);
    effect109fResolveAttitudeControllerOffset_Metropolis(moby, controller,
                                                          (float *)&source, (float *)&scratchB);
    mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(moby, controller, target);
    mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(moby, controller, attackAngle);
    mobyAttitudeAccumulateFrameStats_Metropolis();
    *(unsigned int *)(controller + 0x38) = savedFlags;
    return *(int *)(controller + 0x94);
}
