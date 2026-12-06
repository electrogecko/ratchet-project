/* 109a top-level phase and movement-state controller
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern int effect109aUpdateCore_Metropolis(int actorUid, void *moby);            /* 0x3e25c0 */
extern void effect109aPlayReleaseBurst_Metropolis(void *moby);                  /* 0x3e2888 */
extern void effect109aTickTimers_Metropolis(void *moby);                        /* 0x3e2928 */
extern void effect109aFindMovementAvoidancePoint_Metropolis(void *moby);        /* 0x3e2980 */
extern void effect109aRefreshDirectMovementTarget_Metropolis(void *moby);       /* 0x3e2e40 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previous);                                        /* 0x475180 */
extern void mobyAnimBlendToSequence_Metropolis(
    void *moby, int sequence, int a, int ticks);                                 /* 0x474e40 */
extern long long vaFastDecTimeShort_Metropolis(short *timer);                   /* 0x451ba8, handwritten */
extern int randomIntRangeInclusive_Metropolis(int low, int high);                /* 0x474740 */
extern unsigned int mobyUpdateEffectMotionAndDamagePulse_Metropolis(
    void *moby, void *pulse);                                                     /* 0x4811e8 */
extern int family2MobyGetLocalStateLatch_Metropolis(void *moby);                /* 0x530cf0 */
extern void *sharedEffectBurstCreate_Metropolis(
    float f0, float f1, float f2, float f3,
    const float *position,
    int i01, int i02, int i03, int i04, int i05, int i06, int i07, int i08,
    int i09, int i10, int i11, int i12, int i13, int i14, int i15, int i16,
    int i17, int i18, int i19, int i20, int i21, int i22, int i23, int i24,
    int i25);                                                                    /* 0x3d9760 */
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(void *moby);    /* 0x5313b8 */
extern void family2ObjectQueueReleasePacket_Metropolis(int actorUid);            /* 0x531470 */
extern int mobyConsumeStateEntryLatch_Metropolis(void *moby);                   /* 0x483030 */
extern float collSampleRaisedPointLineHit_Metropolis(
    const float *point, int a, int b, float raise);                              /* 0x476108 */
extern float angleAddWrapPi_Metropolis(float angle, float delta);                /* 0x452f08 */
extern float vaFastSinf_Metropolis(float angle);                                /* 0x4524c0 */
extern void mobyAttitudeSetControllerTuning_Metropolis(
    void *moby, float a, float b, float c, float d);                              /* 0x485868 */
extern float vecDistance3_Metropolis(const float *a, const float *b);           /* 0x4520a0 */
extern float vecDistance3Squared_Metropolis(const float *a, const float *b);    /* 0x4520f8 */
extern void mobyAttitudeUpdateTowardPoint_Metropolis(void *moby, const float *point); /* 0x4845c8 */
extern void mobyUnregisterTrackedSlotMoby_Metropolis(void *moby);               /* 0x4dff08 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);          /* 0x4b74c8 */

extern unsigned char *g_matchTeamControlTable; /* 0x34f4ec -- pointer */
extern int g_effect109aMaxChaseFrames;         /* 0x246ea4 */
extern float g_effect109aSpecialTargetRadiusSq; /* 0x246ea0 */

#define MOBY_POSITION          0x0010
#define MOBY_STATE             0x0020
#define MOBY_SCALE             0x002C
#define MOBY_MODE_BITS         0x0034
#define MOBY_ANIM_SEQUENCE     0x0043
#define MOBY_PVAR              0x0068
#define MOBY_TEAM_COLOR_BYTE   0x007E
#define MOBY_GUBER             0x0090
#define MOBY_PHASE_TYPE        0x0095
#define MOBY_COLL_DATA         0x0098

#define GUBER_UID              0x0000
#define GUBER_TARGET_MOBY      0x0018

#define PV_HEALTH              0x0030
#define PV_COLOR_PULSE         0x0160
#define PV_CHASE_ENABLE        0x0148
#define PV_TARGET_POSITION     0x0220
#define PV_RESOLVED_TARGET     0x0230
#define PV_TARGET_IN_RANGE     0x0234
#define PV_STATE_TIMER         0x0250
#define PV_ACTIVATION_DELAY    0x0256
#define PV_ACTIVATION_GATE     0x0258
#define PV_AVOIDANCE_POINT     0x0260
#define PV_DIRECT_TARGET       0x0270
#define PV_DIRECT_VECTOR       0x0280
#define PV_AVOIDANCE_AGE       0x02A4
#define PV_ACTOR_TARGET_MODE   0x02AC
#define PV_TARGET_TABLE_INDEX  0x02B8
#define PV_IDLE_BOB_PHASE      0x02BC
#define PV_HOME_POSITION       0x02C0
#define PV_GROUND_HEIGHT       0x02D0
#define PV_RISE_STEP           0x02D4
#define PV_RISE_TARGET         0x02D8
#define PV_CHASE_AGE           0x02DC

static void *effect109aSpawnControllerBurstChild(unsigned char *moby)
{
    /* Retail repeats this complete setup four times inside the controller. */
    return sharedEffectBurstCreate_Metropolis(
        0.8f, 3.0f, 2.0f, 2.0f,
        (const float *)(moby + MOBY_POSITION),
        0, 10, 4, 5, 5, 10, 0,
        0, 1, 0, 0, 1, 0, 1, 0,
        0x00388EF7, 0x000063F7, 0x00407FFF, 0x000020FF,
        0x00008FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
        0x003064FF, 0);
}

static void effect109aAttachBurstChild(unsigned char *moby)
{
    unsigned char *child = (unsigned char *)effect109aSpawnControllerBurstChild(moby);
    if (child != 0) *(void **)(child + 0xB8) = moby;
}

static void effect109aDisableControllerMoby(unsigned char *moby)
{
    mobySetStateAndRememberPrevious_Metropolis(moby, 0x25, -1);
    *(void **)(moby + MOBY_COLL_DATA) = 0;
    *(unsigned short *)(moby + MOBY_MODE_BITS) =
        (unsigned short)((*(unsigned short *)(moby + MOBY_MODE_BITS) | 0x0041) & 0xEFFF);
    soundStopHandlesForOwner_Metropolis(moby, 1);
}

/* effect109aUpdate  3124 bytes / 781 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: unlikely -- handwritten timer helper and four duplicated 30-input burst setups
 * risks    : phase byte names and the two chase-limit globals remain provisional
 *
 * ## PHASE TYPE AND MOBY STATE ARE INDEPENDENT CONTROLLERS
 *
 * Byte `moby+0x95` selects coarse phase 0/1/3/4. After that phase logic, state one performs
 * ground-relative idle bob and state three runs avoidance/chase termination. State 253/254 skip
 * both levels and go directly to the arena-bounds release check.
 *
 * ## RETAIL REPEATS THE SAME WIDE EFFECT SETUP FOUR TIMES
 *
 * Each chase/death termination supplies four floats, all eight integer registers, and eighteen
 * stack words to `sharedEffectBurstCreate`. The local-health arm even calls the latch twice and
 * branches to two byte-identical setups. The helper above centralizes that semantic call only;
 * a byte-matching reconstruction must restore all four inline copies. The controller likewise
 * inlines the same sound/full 18-input impact burst documented by `effect109aPlayReleaseBurst`.
 */
void effect109aUpdate_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p;
    unsigned char *guber;
    int actorUid;
    unsigned char state;
    if (moby == 0) return;
    p = *(unsigned char **)(moby + MOBY_PVAR);
    guber = *(unsigned char **)(moby + MOBY_GUBER);
    actorUid = *(int *)(guber + GUBER_UID);

    if (*(int *)(p + PV_TARGET_TABLE_INDEX) != -1) {
        int index = *(int *)(p + PV_TARGET_TABLE_INDEX);
        int targetMode = *(int *)(g_matchTeamControlTable + index * 4 + 0x88);
        *(int *)(p + PV_ACTOR_TARGET_MODE) = targetMode;
        *(int *)(guber + GUBER_TARGET_MOBY) = targetMode;
    }
    {
        unsigned int team = *(unsigned int *)(p + PV_ACTOR_TARGET_MODE);
        unsigned char color = moby[MOBY_TEAM_COLOR_BYTE];
        if (team > 1) team = 0;
        moby[MOBY_TEAM_COLOR_BYTE] =
            (unsigned char)((color & 0x8F) | 0x80 | (team << 4));
    }

    if (effect109aUpdateCore_Metropolis(actorUid, moby) != 0) goto bounds_check;
    state = moby[MOBY_STATE];
    if ((unsigned char)(state + 3) < 2) goto bounds_check; /* states 253 and 254 */

    switch (moby[MOBY_PHASE_TYPE]) {
    case 0:
        if (*(short *)(p + PV_TARGET_IN_RANGE) == 1) {
            if (moby[MOBY_ANIM_SEQUENCE] != 1)
                mobyAnimBlendToSequence_Metropolis(moby, 1, 0, 10);
            mobySetStateAndRememberPrevious_Metropolis(moby, 3, 2);
        } else if (*(int *)(p + PV_ACTIVATION_GATE) != 0 &&
                   vaFastDecTimeShort_Metropolis((short *)(p + PV_ACTIVATION_DELAY)) != 0) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, 1);
            *(int *)(p + PV_ACTIVATION_GATE) = 0;
            if (*(int *)(p + PV_STATE_TIMER) < 300)
                *(int *)(p + PV_STATE_TIMER) =
                    randomIntRangeInclusive_Metropolis(480, 600);
        }
        break;

    case 1:
        if (*(short *)(p + PV_TARGET_IN_RANGE) == 1) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 3, 2);
        } else if (*(int *)(p + PV_STATE_TIMER) == 0) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, 0);
        }
        break;

    case 3: {
        unsigned int motionResult = mobyUpdateEffectMotionAndDamagePulse_Metropolis(
            moby, p + PV_COLOR_PULSE);
        if (*(float *)(p + PV_HEALTH) <= 0.0f &&
            family2MobyGetLocalStateLatch_Metropolis(moby)) {
            effect109aPlayReleaseBurst_Metropolis(moby);
            /* Retail tests the latch again, but both arms are byte-identical burst calls. */
            (void)family2MobyGetLocalStateLatch_Metropolis(moby);
            effect109aAttachBurstChild(moby);
            family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
            effect109aDisableControllerMoby(moby);
            return;
        }
        if ((motionResult & 2) != 0) {
            if (*(short *)(p + PV_TARGET_IN_RANGE) == 1) {
                mobySetStateAndRememberPrevious_Metropolis(moby, 3, 2);
            } else {
                mobySetStateAndRememberPrevious_Metropolis(moby, 2, 1);
                *(int *)(p + PV_STATE_TIMER) =
                    randomIntRangeInclusive_Metropolis(580, 600);
            }
        }
        break;
    }

    case 4:
        *(float *)(moby + MOBY_SCALE) += *(float *)(p + PV_RISE_STEP);
        if (*(float *)(p + PV_RISE_TARGET) <= *(float *)(moby + MOBY_SCALE)) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, 0);
            *(Vec4 *)(p + PV_HOME_POSITION) = *(Vec4 *)(moby + MOBY_POSITION);
        }
        *(float *)(moby + MOBY_POSITION + 8) += 0.025000002f;
        break;
    }

    state = moby[MOBY_STATE];
    if (state == 1) {
        if (mobyConsumeStateEntryLatch_Metropolis(moby)) {
            float ground = collSampleRaisedPointLineHit_Metropolis(
                (const float *)(moby + MOBY_POSITION), 0, 0, 0.5f);
            *(float *)(p + PV_GROUND_HEIGHT) =
                (*(float *)(moby + MOBY_POSITION + 8) - ground) - 0.5f;
        }
        *(float *)(p + PV_IDLE_BOB_PHASE) = angleAddWrapPi_Metropolis(
            *(float *)(p + PV_IDLE_BOB_PHASE), 0.0087266462f);
        *(float *)(moby + MOBY_POSITION + 8) =
            *(float *)(p + PV_HOME_POSITION + 8) +
            *(float *)(p + PV_GROUND_HEIGHT) *
                vaFastSinf_Metropolis(*(float *)(p + PV_IDLE_BOB_PHASE));
    } else if (state == 3) {
        Vec4 targetSnapshot;
        if (mobyConsumeStateEntryLatch_Metropolis(moby)) {
            mobyAttitudeSetControllerTuning_Metropolis(
                moby, 0.0125f, 0.3166667f, 0.0069813174f, 0.20943953f);
            *(Vec4 *)(p + PV_DIRECT_VECTOR) = *(Vec4 *)(p + PV_TARGET_POSITION);
            *(Vec4 *)(p + PV_DIRECT_TARGET) = *(Vec4 *)(p + PV_TARGET_POSITION);
            *(Vec4 *)(p + PV_AVOIDANCE_POINT) = *(Vec4 *)(p + PV_TARGET_POSITION);
            effect109aFindMovementAvoidancePoint_Metropolis(moby);
        }
        effect109aRefreshDirectMovementTarget_Metropolis(moby);
        targetSnapshot = *(Vec4 *)(p + PV_TARGET_POSITION);
        if (vecDistance3_Metropolis(
                (const float *)(p + PV_DIRECT_VECTOR),
                (const float *)&targetSnapshot) > 1.0f) {
            *(Vec4 *)(p + PV_DIRECT_VECTOR) = targetSnapshot;
            *(Vec4 *)(p + PV_AVOIDANCE_POINT) = targetSnapshot;
            effect109aFindMovementAvoidancePoint_Metropolis(moby);
            *(int *)(p + PV_AVOIDANCE_AGE) = 0;
        }
        *(Vec4 *)(p + PV_DIRECT_TARGET) = targetSnapshot;
        if (*(int *)(p + PV_AVOIDANCE_AGE) > 5) {
            *(Vec4 *)(p + PV_DIRECT_VECTOR) = targetSnapshot;
            *(Vec4 *)(p + PV_AVOIDANCE_POINT) = targetSnapshot;
            effect109aFindMovementAvoidancePoint_Metropolis(moby);
            *(int *)(p + PV_AVOIDANCE_AGE) = 0;
        }
        mobyAttitudeUpdateTowardPoint_Metropolis(
            moby, (const float *)(p + PV_AVOIDANCE_POINT));
        ++*(int *)(p + PV_CHASE_AGE);

        if (family2MobyGetLocalStateLatch_Metropolis(moby)) {
            float distance = vecDistance3_Metropolis(
                (const float *)(moby + MOBY_POSITION),
                (const float *)(p + PV_TARGET_POSITION));
            if (distance <= 1.4f ||
                *(float *)(p + PV_HOME_POSITION + 8) + 6.0f <=
                    *(float *)(moby + MOBY_POSITION + 8) ||
                g_effect109aMaxChaseFrames < *(int *)(p + PV_CHASE_AGE) ||
                *(int *)(p + PV_CHASE_ENABLE) == 0) {
                effect109aAttachBurstChild(moby);
                effect109aPlayReleaseBurst_Metropolis(moby);
                family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
                effect109aDisableControllerMoby(moby);
                return;
            }
            {
                Vec4 unusedRaisedPosition = *(Vec4 *)(moby + MOBY_POSITION);
                unsigned char *resolved = *(unsigned char **)(p + PV_RESOLVED_TARGET);
                unusedRaisedPosition.z += 0.5f; /* computed by retail, never consumed */
                (void)unusedRaisedPosition;
                if (resolved != 0 &&
                    (*(short *)(resolved + 0xAA) == 0x107C ||
                     *(short *)(resolved + 0xAA) == 0x107E) &&
                    vecDistance3Squared_Metropolis(
                        (const float *)(moby + MOBY_POSITION),
                        (const float *)(resolved + MOBY_POSITION)) <
                        g_effect109aSpecialTargetRadiusSq) {
                    effect109aAttachBurstChild(moby);
                    effect109aPlayReleaseBurst_Metropolis(moby);
                    mobyUnregisterTrackedSlotMoby_Metropolis(moby);
                    family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
                    effect109aDisableControllerMoby(moby);
                    return;
                }
            }
        } else {
            float distance = vecDistance3_Metropolis(
                (const float *)(moby + MOBY_POSITION),
                (const float *)(p + PV_TARGET_POSITION));
            if (distance <= 1.1f ||
                *(float *)(p + PV_HOME_POSITION + 8) + 6.0f <=
                    *(float *)(moby + MOBY_POSITION + 8) ||
                (float)g_effect109aMaxChaseFrames * 1.5f <
                    (float)*(int *)(p + PV_CHASE_AGE)) {
                effect109aAttachBurstChild(moby);
                effect109aPlayReleaseBurst_Metropolis(moby);
                family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
                family2ObjectQueueReleasePacket_Metropolis(actorUid);
                effect109aDisableControllerMoby(moby);
                return;
            }
        }
    }

    effect109aTickTimers_Metropolis(moby);

bounds_check:
    if (*(float *)(moby + MOBY_POSITION + 0) < 2.0f ||
        *(float *)(moby + MOBY_POSITION + 0) > 1021.0f ||
        *(float *)(moby + MOBY_POSITION + 4) < 2.0f ||
        *(float *)(moby + MOBY_POSITION + 4) > 1021.0f ||
        *(float *)(moby + MOBY_POSITION + 8) < 2.0f ||
        *(float *)(moby + MOBY_POSITION + 8) > 1021.0f) {
        family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
        family2ObjectQueueReleasePacket_Metropolis(actorUid);
        effect109aDisableControllerMoby(moby);
    }
}
