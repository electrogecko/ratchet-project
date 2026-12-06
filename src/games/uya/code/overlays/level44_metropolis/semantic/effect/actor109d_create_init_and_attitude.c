/* 109d event creation, runtime initialization and attitude stepping
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern int family2ObjectIsLocalOwner_Metropolis(void *event);                   /* 0x530fb0 */
extern void *family2ObjectCreateOrReuseMoby_Metropolis(
    int oClass, int eventUid, int eventObject, int localOwner, int eventSequence); /* 0x531248 */
extern void memFill32_Metropolis(void *dst, int value, int bytes);              /* 0x451c90 */
extern void effectActorSetColorFromSelector_Metropolis(void *moby, int selector); /* 0x3e2fa0 */
extern float collSampleRaisedPointLineHit_Metropolis(
    const float *point, int a, int b, float raise);                             /* 0x476108 */
extern void family2ObjectRegisterActiveActorTarget_Metropolis(int uid, int mode); /* 0x52f7c0 */
extern int randomIntMod_Metropolis(int limit);                                  /* 0x474710 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);           /* 0x46d628 */
extern int metropolisRecoveredDirectCall_0047cb88(void);                       /* 0x47cb88 */
extern void mobyAttitudeSetControllerTuning_Metropolis(
    float frameScale, float fixedScale, float angularStep, float angularLimit,
    void *moby);                                                                /* 0x485868 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previous);                                       /* 0x475180 */
extern void effect109dBlendAnimIfChanged_Metropolis(
    void *moby, int sequence, int blendA, int blendB);                          /* 0x3e71d0 */
extern void *mobyAttitudeGetController_Metropolis(void *moby);                 /* 0x4854a8 */
extern float vecDistance3_Metropolis(const float *a, const float *b);           /* 0x4520a0 */
extern void mobyAttitudeRefreshGroundContact_Metropolis(
    float reset, void *moby, void *controller);                                 /* 0x485218 */
extern void effect109dApplyAttitudeControllerOffset_Metropolis(
    void *moby, void *controller, const float *oldPosition, float *scratch);    /* 0x3e7af8 */
extern void mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(
    void *moby, void *controller, const float *target);                         /* 0x484df0 */
extern void mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(
    float amount, void *moby, void *controller);                                /* 0x4856b0 */
extern void mobyAttitudeAccumulateFrameStats_Metropolis(void);                 /* 0x4858f8 */

extern int *g_vaMissionDefCount;                 /* 0x2412a0 -- pointer */
extern int g_mobyAttitudeFrameNumber;             /* 0x2412ac */
extern unsigned char *g_matchTeamControlTable;    /* 0x34f4ec -- pointer */
extern float g_effect109dAttitudeFrameScaleA;     /* gp-4576 */
extern float g_effect109dAttitudeFrameScaleB;     /* gp-4572 */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_CLASS          0x0024
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_DRAW_DIST      0x0032
#define MOBY_MODE_BITS      0x0034
#define MOBY_PVAR           0x0068
#define MOBY_FIELD_62       0x0062
#define MOBY_ROTATION_Z     0x00F8
#define MOBY_COLL_DATA      0x0098

#define CLASS_COLLISION     0x0010
#define CLASS_MODE_BITS     0x0044

#define PV_HEALTH_VALUE             0x0030
#define PV_LIFECYCLE_STATE          0x003E
#define PV_COLOR_PULSE              0x0070
#define PV_TARGET_POSITION          0x0160
#define PV_OWNER_OR_HEIGHT          0x0220
#define PV_GROUP_ROLE               0x0264
#define PV_EVENT_VECTOR_SCALAR      0x0280
#define PV_SOURCE_TABLE_INDEX       0x02A8
#define PV_DEFERRED_CREATE_UID      0x02AC
#define PV_PATH_TABLE_INDEX         0x02B8
#define PV_ACTOR_TARGET_MODE        0x02C0
#define PV_EVENT_WORD_2C4           0x02C4
#define PV_PATH_NODE_INDEX          0x030C
#define PV_DEFERRED_OWNER_ENABLED   0x033D

/* effect109dCreateFromEvent  592 bytes / 148 instructions
 * contract : (int actorUid, void *unused1, void *eventRecord) -> void *
 * confidence: high
 * matchable: unlikely -- branch-likely loads and four self-referential pvar pointers are retained
 * risks    : the team-control table's actor-mode field and several generic pvar roles need readers
 *
 * ## THE HIDDEN CREATE SEQUENCE IS EVENT `+0x40`
 *
 * This larger event record puts the fifth create/reuse input in `$8` at `+0x40`, not at `+0x18`
 * as in smaller actors. Position occupies `+0x18..+0x24`; Z is then replaced by a ground sample.
 * A deferred-owner event (`+0x34 == 1`) initializes a path table. The other shape forces deferred
 * owner search on, stores `+0x3c` separately, and may resolve actor mode through the source table.
 * The source-table actor mode is applied again after either branch, so that lookup is duplicated.
 */
void *effect109dCreateFromEvent_Metropolis(
    int actorUid, void *unused1, void *eventRecord)
{
    unsigned char *event = (unsigned char *)eventRecord;
    unsigned char *moby;
    unsigned char *pvars;
    int localOwner;
    int sourceIndex;
    int actorMode;
    int groupRole;
    (void)unused1;

    localOwner = family2ObjectIsLocalOwner_Metropolis(eventRecord);
    moby = (unsigned char *)family2ObjectCreateOrReuseMoby_Metropolis(
        0x109D, *(int *)(event + 0x0C), *(int *)(event + 0x04),
        localOwner, *(int *)(event + 0x40));
    if (moby == 0) return 0;

    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x0020;
    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    memFill32_Metropolis(pvars, 0, 0x3E0);
    effectActorSetColorFromSelector_Metropolis(moby, -1);
    if (*g_vaMissionDefCount >= 2) moby[MOBY_FIELD_62] = 1;
    *(Vec4 *)(moby + MOBY_POSITION) = *(Vec4 *)(event + 0x18);
    *(float *)(moby + MOBY_POSITION + 8) =
        collSampleRaisedPointLineHit_Metropolis(
            (const float *)(moby + MOBY_POSITION), 0, 0, 0.5f);

    sourceIndex = *(int *)(event + 0x28);
    *(int *)(pvars + PV_SOURCE_TABLE_INDEX) = sourceIndex;
    *(int *)(pvars + PV_DEFERRED_CREATE_UID) = *(int *)(event + 0x2C);
    *(void **)(pvars + 0x1C) = pvars + PV_COLOR_PULSE;
    *(void **)(pvars + 0x0C) = pvars + PV_OWNER_OR_HEIGHT;
    *(void **)(pvars + 0x00) = pvars + PV_HEALTH_VALUE;
    *(void **)(pvars + 0x10) = pvars + PV_TARGET_POSITION;
    groupRole = *(int *)(event + 0x30);
    *(int *)(pvars + PV_GROUP_ROLE) = groupRole;
    pvars[PV_DEFERRED_OWNER_ENABLED] = event[0x34];
    actorMode = *(int *)(event + 0x38);
    *(int *)(pvars + PV_ACTOR_TARGET_MODE) = actorMode;

    if (event[0x34] == 1) {
        *(int *)(pvars + PV_PATH_NODE_INDEX) = 0;
        *(float *)(pvars + PV_EVENT_VECTOR_SCALAR) = 0.0f;
        *(int *)(pvars + PV_PATH_TABLE_INDEX) = *(int *)(event + 0x3C);
        effectActorSetColorFromSelector_Metropolis(moby, actorMode);
    } else {
        if (sourceIndex != -1) {
            actorMode = *(int *)(g_matchTeamControlTable + sourceIndex * 4 + 0x88);
            *(int *)(pvars + PV_ACTOR_TARGET_MODE) = actorMode;
        }
        *(int *)(pvars + PV_PATH_TABLE_INDEX) = -1;
        pvars[PV_DEFERRED_OWNER_ENABLED] = 1;
        *(int *)(pvars + PV_EVENT_WORD_2C4) = *(int *)(event + 0x3C);
        effectActorSetColorFromSelector_Metropolis(moby, actorMode);
    }
    if (sourceIndex != -1) {
        actorMode = *(int *)(g_matchTeamControlTable + sourceIndex * 4 + 0x88);
        *(int *)(pvars + PV_ACTOR_TARGET_MODE) = actorMode;
    }
    if (actorMode != -1) {
        family2ObjectRegisterActiveActorTarget_Metropolis(actorUid, actorMode);
    }
    if (randomIntMod_Metropolis(4000) >= 3001) {
        *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x8000;
    }
    if (groupRole != 0x539) {
        unsigned char *pclass = *(unsigned char **)(moby + MOBY_CLASS);
        unsigned short mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
        mode = (unsigned short)(mode & 0xFFBE);
        *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
        mode = (unsigned short)(mode |
            (*(unsigned short *)(pclass + CLASS_MODE_BITS) & 0x1000));
        *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
        *(void **)(moby + MOBY_COLL_DATA) = *(void **)(pclass + CLASS_COLLISION);
    }
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}

/* effect109dInitRuntimeState  476 bytes / 119 instructions
 * contract : (void *moby) -> int (retail leaves zero in `$2`)
 * confidence: high
 * matchable: unknown
 * risks    : many controller-tuning fields remain named only by offset
 *
 * The tuning call has moby in `$4` and four independent float lanes `$f12..$f15`; Ghidra prints
 * only two float-like inputs. Frame scales use two globals with multipliers 1/3600 and 1/60.
 */
int effect109dInitRuntimeState_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    *(int *)(p + 0x294) = 0;
    *(Vec4 *)(p + 0x360) = *(Vec4 *)(moby + MOBY_POSITION);
    *(int *)(p + 0x298) = metropolisRecoveredDirectCall_0047cb88();
    p[0x170] = 0x1C;
    p[0x1A8] = 3;
    *(float *)(p + 0x194) = 0.5f;
    *(float *)(p + 0x19C) = 0.150000006f;
    *(float *)(p + 0x190) = 0.5f;
    p[0x1D7] = 1;
    *(int *)(p + 0x1DC) = -1;
    if (*(short *)(p + 0x34) == 0) {
        *(short *)(p + 0x34) = 5;
        *(float *)(p + 0x30) = 5.0f;
    }
    p[PV_LIFECYCLE_STATE] = 1;
    *(float *)(p + 0x40) = 0.200000003f;
    p[0x167] = 0x80;
    p[0x168] = 0;
    p[0x169] = 0;
    *(float *)(p + 0x278) = *(float *)(moby + MOBY_ROTATION_Z);
    *(float *)(p + 0x70) = 0.600000024f;
    *(float *)(p + 0x74) = 0.300000012f;
    *(float *)(p + 0x7C) = 1.0f;
    *(float *)(p + 0x80) = 1.39626336f;
    *(float *)(p + 0xA0) = 0.34906584f;
    *(float *)(p + 0x9C) = 0.00272222212f;
    *(float *)(p + 0xA4) = 0.0333333351f;
    *(float *)(p + 0x78) = 1.0f;
    *(int *)(p + 0xAC) = -1;
    *(short *)(p + 0x16C) = 4;
    *(short *)(p + 0x16E) = 15;
    mobyAttitudeSetControllerTuning_Metropolis(
        g_effect109dAttitudeFrameScaleA * 0.000277777785f,
        g_effect109dAttitudeFrameScaleB * 0.0166666675f,
        0.00698131695f, 0.209439531f, moby);
    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x00FF;
    *(int *)(p + 0x288) = 0;
    *(int *)(p + 0x284) = 0x00010001;
    mobySetStateAndRememberPrevious_Metropolis(moby, 1, 0);
    effect109dBlendAnimIfChanged_Metropolis(moby, 0, 0, 0);
    return 0;
}

/* effect109dAttitudeAdvanceTowardTarget  344 bytes / 86 instructions
 * contract : (float pitchAmount, void *moby, const float *target) -> void
 * confidence: high
 * matchable: unlikely -- branch-likely return-value residue and frame-refresh scheduling remain
 * risks    : controller internals retain structural offset names
 *
 * ## THE APPARENT NULL GUARD IS TOO LATE
 *
 * Retail loads `controller+0x34` for the distance comparison before testing controller for zero.
 * A null controller therefore faults; preserve that ordering rather than writing a safe guard.
 */
void effect109dAttitudeAdvanceTowardTarget_Metropolis(
    float pitchAmount, void *mobyPtr, const float *target)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *controller = (unsigned char *)mobyAttitudeGetController_Metropolis(moby);
    float distance = vecDistance3_Metropolis((const float *)(moby + MOBY_POSITION), target);
    unsigned int oldFlags;
    Vec4 oldPosition;
    Vec4 scratch;

    /* Deliberately dereference before the null test: this is retail order. */
    if (distance < *(float *)(controller + 0x34) || controller == 0 ||
        g_mobyAttitudeFrameNumber == *(int *)(controller + 0xBC)) return;

    oldFlags = *(unsigned int *)(controller + 0x38);
    *(int *)(controller + 0xA8) = 0;
    *(int *)(controller + 0x98) = *(int *)(controller + 0x94);
    *(unsigned int *)(controller + 0x38) = oldFlags | 4;
    *(int *)(controller + 0x94) = 0;
    oldPosition = *(Vec4 *)(moby + MOBY_POSITION);
    if (g_mobyAttitudeFrameNumber - *(int *)(controller + 0xBC) >= 2 ||
        *(int *)(controller + 0xBC) == 0) {
        mobyAttitudeRefreshGroundContact_Metropolis(0.0f, moby, controller);
        *(int *)(controller + 0xB4) = 0;
        controller[0xEA] = 0xFF;
        *(unsigned int *)(controller + 0x9C) &= ~2u;
        *(int *)(controller + 0x80) = 0;
    }
    *(int *)(controller + 0xBC) = g_mobyAttitudeFrameNumber;
    effect109dApplyAttitudeControllerOffset_Metropolis(
        moby, controller, (const float *)&oldPosition, (float *)&scratch);
    mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(moby, controller, target);
    mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(pitchAmount, moby, controller);
    mobyAttitudeAccumulateFrameStats_Metropolis();
    *(unsigned int *)(controller + 0x38) = oldFlags;
}
