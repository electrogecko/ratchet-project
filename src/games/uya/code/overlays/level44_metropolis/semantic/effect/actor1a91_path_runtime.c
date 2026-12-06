/* 1a91 path-motion initialization and per-frame state machine
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void family2ObjectRegisterActiveActorTarget_Metropolis(int actorUid, int mode); /* 0x52f7c0 */
extern float collSampleRaisedPointLineHit_Metropolis(
    const float *point, int a, int b, float raise);                              /* 0x476108 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previous);                                         /* 0x475180 */
extern int family2ActorUpdateDamagePulseState_Metropolis(
    void *moby, void *pulse, int mode);                                            /* 0x531528 */
extern int family2MobyGetLocalStateLatch_Metropolis(void *moby);                  /* 0x530cf0 */
extern void family2ObjectQueueReleasePacket_Metropolis(int actorUid);             /* 0x531470 */
extern void effect1a91ProcessActorEvents_Metropolis(int actorUid, void *moby);     /* 0x4162e8 */
extern void effect1a91EmitPathParticles_Metropolis(void *moby, void *pvars);       /* 0x415a20, VU */
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);        /* 0x4520d0 */
extern void mobyRefreshEffectFacingVector_Metropolis(void *moby);                 /* 0x476ed8 */
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(void *moby);     /* 0x5313b8 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);            /* 0x4b74c8 */
extern int mobyConsumeStateEntryLatch_Metropolis(void *moby);                     /* 0x483030 */
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out); /* 0x46bb60 */
extern void *effect1a91SpawnOClass1c5eChild_Metropolis(
    void *source, const Vec4 *v0, const Vec4 *v1, const Vec4 *v2,
    const Vec4 *v3, const Vec4 *ignoredRotation, int divisor,
    int ignoredRegisterWord, int ignoredStackWord);                               /* 0x416f98 */
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int sequence,
                                                int a, int b);                     /* 0x474e40 */
extern float vaFastArcTan_Metropolis(float x, float y);                           /* 0x452570 */
extern void mobyAngleSpringDamperWithState_Metropolis(
    void *moby, void *state, float target, float stiffnessA,
    float stiffnessB, float limit);                                                /* 0x475750 */
extern float randomAngleRadians_Metropolis(void);                                 /* 0x474840 */
extern float vaFastSinf_Metropolis(float angle);                                  /* 0x4524c0 */
extern float vaFastCosf_Metropolis(float angle);                                  /* 0x4524a8 */
extern void mobyAttitudeUpdateTowardPoint_Metropolis(void *moby, const float *point); /* 0x4845c8 */
extern unsigned int mobyUpdateEffectMotionAndDamagePulse_Metropolis(
    void *moby, void *pulse);                                                       /* 0x4811e8 */
extern int vaSoundMobyPlayFunc_Metropolis(int sound, int flags, void *moby);      /* 0x4b78b0 */

extern unsigned char *g_matchTeamControlTable;        /* 0x34f4ec -- pointer */
extern unsigned short *g_effectPathLists[];            /* 0x28eaa0 */
extern int g_effectPathListMaxIndex;                   /* 0x248618 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;    /* 0x2485dc -- pointer */
extern unsigned char *g_effectActorPaths[];            /* 0x28fe00 */
extern Vec4 g_vaGameCamera;                             /* 0x24a040 */
extern unsigned char g_soundHandleRecords[];           /* 0x1fe1a0, stride 0x80 */
extern int g_effect1a91JointIndex;                      /* 0x247818 */
extern float g_effect1a91VerticalAmplitude;             /* 0x247884 */
extern float g_effect1a91AimStepDegrees;                /* 0x247888 */
extern int g_effect1a91ChildDivisor;                    /* 0x24788c */

#define MOBY_POSITION       0x0010
#define MOBY_CLASS          0x0024
#define MOBY_STATE          0x0020
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_DRAWN          0x0031
#define MOBY_MODE_BITS      0x0034
#define MOBY_ANIM_SEQUENCE  0x0043
#define MOBY_PVAR           0x0068
#define MOBY_SHADOW_INDEX   0x006F
#define MOBY_GUBER          0x0090
#define MOBY_COLL_DATA      0x0098
#define MOBY_ROTATION       0x00F0

#define CLASS_COLLISION     0x0010
#define CLASS_MODE_BITS     0x0044

#define GUBER_UID           0x0000
#define GUBER_TARGET_MOBY   0x0018

#define PV_LIFECYCLE_STATE      0x003E
#define PV_PATH_PROGRESS        0x0030
#define PV_COLOR_PULSE          0x00E0
#define PV_PATH_FLAGS           0x0118
#define PV_PATH_BYTE_128        0x0128
#define PV_PATH_SCALAR_138      0x0138
#define PV_PATH_SCALAR_13C      0x013C
#define PV_FIELD_230            0x0230
#define PV_TEAM_CONTROL_SLOT    0x0290
#define PV_ACTIVE_MARKER        0x0298
#define PV_SOUND_HANDLE         0x02AC
#define PV_INITIAL_PROGRESS     0x02B4
#define PV_TARGET_POSITION      0x02D0
#define PV_STATE2_X0            0x02F4
#define PV_STATE2_Y0            0x02F8
#define PV_STATE2_WINDOW_A      0x02FC
#define PV_STATE2_X1            0x0304
#define PV_STATE2_Y1            0x0308
#define PV_STATE2_WINDOW_B      0x030C
#define PV_LINKED_MOBIES        0x0310
#define PV_LINKED_HANDLES       0x0328
#define PV_AIM_ANGLE_DEGREES    0x0348
#define PV_ACTOR_PATH_POINT     0x0450
#define PV_SOURCE_ACTOR_INDEX   0x0454
#define PV_TURN_STATE           0x0458
#define PV_STATE2_DURATION      0x0460
#define PV_PATH_LIST_INDEX      0x0464

#define PV_PATH_MODE_0          0x00F0
#define PV_PATH_MODE_1          0x00F1
#define PV_PATH_MODE_2          0x00F2

/* effect1a91InitOrUpdatePathMotion  736 bytes / 184 instructions
 * contract : (void *moby, void *pvars, int actorUid) -> void
 * confidence: high
 * matchable: unknown
 * risks    : the path-list terminator convention remains structural rather than named
 *
 * ## STATE ZERO INITIALIZES, BUT EVERY STATE RUNS DAMAGE/EVENT/VISUAL UPKEEP
 *
 * Initialization registers the team target, seeds path modes/scalars, ground-snaps from a probe
 * one unit above the moby, links at most six path children, and re-enables collision/class mode
 * on every traversed child even after the six-slot array is full. It then transitions to state 1.
 *
 * ## THE PATH LIST'S NEGATIVE PREDECESSOR IS ONLY ACCEPTED AT THE BASE
 *
 * Each entry is processed when `entry[-1] >= 0`; a negative predecessor is accepted only when
 * the cursor still equals the table's original base. Low-byte path index `0xff`, index above the
 * global maximum, null list, null child, or a later negative predecessor ends traversal.
 *
 * A changed path-progress float plays sound 1. Result 4 or negative progress enters a second
 * gate; negative progress alone bypasses a false local-state latch and still queues release.
 */
void effect1a91InitOrUpdatePathMotion_Metropolis(
    void *mobyPtr, void *pvarsPtr, int actorUid)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = (unsigned char *)pvarsPtr;
    float oldProgress;
    int pulseResult;

    if (moby[MOBY_STATE] == 0) {
        int teamSlot = *(int *)(pvars + PV_TEAM_CONTROL_SLOT);
        int targetMode = *(int *)(g_matchTeamControlTable + teamSlot * 4 + 0x88);
        Vec4 probe = *(Vec4 *)(moby + MOBY_POSITION);
        int linkedCount = 0;
        int pathIndex;
        unsigned short *entry;
        family2ObjectRegisterActiveActorTarget_Metropolis(actorUid, targetMode);
        *(unsigned short *)(pvars + PV_PATH_FLAGS) &= 0xFFFC;
        pvars[PV_PATH_MODE_0] = 3;
        *(float *)(pvars + PV_PATH_SCALAR_13C) = 0.000500000024f;
        pvars[PV_LIFECYCLE_STATE] = 1;
        pvars[PV_PATH_MODE_2] = 0xFF;
        *(float *)(pvars + PV_PATH_SCALAR_138) = 0.0000999999975f;
        *(float *)(pvars + PV_PATH_PROGRESS) = *(float *)(pvars + PV_INITIAL_PROGRESS);
        pvars[PV_PATH_BYTE_128] = 0xFF;
        pvars[PV_PATH_MODE_1] = 0xFF;
        *(int *)(pvars + PV_ACTIVE_MARKER) = 0;

        probe.z += 1.0f;
        *(float *)(moby + MOBY_POSITION + 8) =
            collSampleRaisedPointLineHit_Metropolis((const float *)&probe, 0, 0, 0.5f);

        pathIndex = *(int *)(pvars + PV_PATH_LIST_INDEX);
        entry = g_effectPathLists[pathIndex];
        while ((pathIndex & 0xFF) != 0xFF && pathIndex <= g_effectPathListMaxIndex &&
               entry != 0) {
            unsigned short encoded;
            unsigned char *child;
            unsigned char *pclass;
            unsigned short mode;
            if ((short)entry[-1] < 0 && entry != g_effectPathLists[pathIndex]) break;
            encoded = *entry;
            child = vaBEGIN_MOBY_PTR_Metropolis + ((encoded & 0x7FFF) << 8);
            if (child == 0) break;
            if (linkedCount < 6) {
                *(unsigned int *)(pvars + PV_LINKED_MOBIES + linkedCount * 4) =
                    (unsigned int)(unsigned long)child;
                *(int *)(pvars + PV_LINKED_HANDLES + linkedCount * 4) = 0;
                linkedCount++;
            }
            pclass = *(unsigned char **)(child + MOBY_CLASS);
            mode = *(unsigned short *)(child + MOBY_MODE_BITS);
            mode = (unsigned short)(mode & 0xFFBE);
            *(unsigned short *)(child + MOBY_MODE_BITS) = mode;
            mode = (unsigned short)(mode |
                (*(unsigned short *)(pclass + CLASS_MODE_BITS) & 0x1000));
            *(unsigned short *)(child + MOBY_MODE_BITS) = mode;
            *(void **)(child + MOBY_COLL_DATA) = *(void **)(pclass + CLASS_COLLISION);
            entry++;
            pathIndex = *(int *)(pvars + PV_PATH_LIST_INDEX);
        }
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    }

    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x1000;
    oldProgress = *(float *)(pvars + PV_PATH_PROGRESS);
    pulseResult = family2ActorUpdateDamagePulseState_Metropolis(
        moby, pvars + PV_COLOR_PULSE, 0);
    if (oldProgress != *(float *)(pvars + PV_PATH_PROGRESS))
        vaSoundMobyPlayFunc_Metropolis(1, 0, moby);

    if ((pulseResult == 4 || *(float *)(pvars + PV_PATH_PROGRESS) < 0.0f) &&
        (family2MobyGetLocalStateLatch_Metropolis(moby) ||
         *(float *)(pvars + PV_PATH_PROGRESS) < 0.0f)) {
        family2ObjectQueueReleasePacket_Metropolis(actorUid);
    }
    effect1a91ProcessActorEvents_Metropolis(actorUid, moby);
    effect1a91EmitPathParticles_Metropolis(moby, pvars);
    if (moby[MOBY_DRAWN] != 0 &&
        vecDistanceSquared_Metropolis((const float *)&g_vaGameCamera,
                                      (const float *)(moby + MOBY_POSITION)) < 256.0f) {
        mobyRefreshEffectFacingVector_Metropolis(moby);
        moby[MOBY_SHADOW_INDEX] = 15;
    }
}

/* effect1a91Update  960 bytes / 240 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: unknown
 * risks    : the four state-two oscillation fields remain semantically unnamed
 *
 * ## GHIDRA LOSES THE SECOND ATAN2 INPUT AND MIS-SHAPES THE SPRING CALL
 *
 * Target yaw is `vaFastArcTan(target.x-moby.x,target.y-moby.y)` in `$f12/$f13`. The following
 * spring helper receives `(moby,pvars+0x458)` in `$4/$5` plus target and three tuning floats in
 * `$f12..$f15`. No float travels through an integer lane.
 *
 * State 2 optionally creates a 1c5e child on entry, aims toward its target, computes two window
 * fractions, and writes two independently re-evaluated sine/cosine pairs. It transitions after
 * the old duration reaches 101. State 1 maintains looping sound/animation and vertical bob;
 * state 3 waits for motion result bit 1. Lifecycle byte 2 bypasses the state switch and releases.
 */
void effect1a91Update_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    int actorUid = *(int *)(guber + GUBER_UID);
    int teamSlot = *(int *)(pvars + PV_TEAM_CONTROL_SLOT);
    *(unsigned int *)(guber + GUBER_TARGET_MOBY) =
        *(unsigned int *)(g_matchTeamControlTable + teamSlot * 4 + 0x88);

    if (pvars[PV_LIFECYCLE_STATE] == 2) {
        unsigned short mode;
        family2ObjectQueueReleasePacket_Metropolis(actorUid);
        family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
        *(void **)(moby + MOBY_COLL_DATA) = 0;
        mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
        mode = (unsigned short)(mode | 0x0041);
        mode = (unsigned short)(mode & 0xEFFF);
        *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
        soundStopHandlesForOwner_Metropolis(moby, 1);
        mobySetStateAndRememberPrevious_Metropolis(moby, 0x25, -1);
        return;
    }

    effect1a91InitOrUpdatePathMotion_Metropolis(moby, pvars, actorUid);
    if (moby[MOBY_STATE] == 2) {
        if (mobyConsumeStateEntryLatch_Metropolis(moby)) {
            Vec4 jointPosition;
            Vec4 zero = {0.0f, 0.0f, 0.0f, 0.0f};
            mobyGetJointWorldPosition_Metropolis(
                moby, g_effect1a91JointIndex, (float *)&jointPosition);
            effect1a91SpawnOClass1c5eChild_Metropolis(
                moby, &jointPosition, &zero, (const Vec4 *)(pvars + PV_TARGET_POSITION),
                &zero, (const Vec4 *)(moby + MOBY_ROTATION), g_effect1a91ChildDivisor, 0, 0);
        }
        if (moby[MOBY_ANIM_SEQUENCE] != 2)
            mobyAnimBlendToSequence_Metropolis(moby, 2, 0, 10);
        {
            float yaw = vaFastArcTan_Metropolis(
                *(float *)(pvars + PV_TARGET_POSITION + 0) -
                    *(float *)(moby + MOBY_POSITION + 0),
                *(float *)(pvars + PV_TARGET_POSITION + 4) -
                    *(float *)(moby + MOBY_POSITION + 4));
            float progress;
            float angle;
            int oldDuration;
            mobyAngleSpringDamperWithState_Metropolis(
                moby, pvars + PV_TURN_STATE, yaw,
                0.00174532935f, 0.00174532935f, 0.104719765f);
            progress = (float)*(int *)(pvars + PV_STATE2_DURATION) / 100.0f;
            *(float *)(pvars + PV_STATE2_WINDOW_A) = progress / 3.0f;
            *(float *)(pvars + PV_STATE2_WINDOW_B) = (progress + progress) / 3.0f;
            angle = randomAngleRadians_Metropolis();
            *(float *)(pvars + PV_STATE2_X0) =
                vaFastSinf_Metropolis(angle) * 0.25f * progress;
            *(float *)(pvars + PV_STATE2_Y0) =
                vaFastCosf_Metropolis(angle) * 0.25f * progress;
            *(float *)(pvars + PV_STATE2_X1) =
                vaFastSinf_Metropolis(angle) * 0.25f * progress;
            *(float *)(pvars + PV_STATE2_Y1) =
                vaFastCosf_Metropolis(angle) * 0.25f * progress;
            oldDuration = *(int *)(pvars + PV_STATE2_DURATION);
            *(int *)(pvars + PV_STATE2_DURATION) = oldDuration + 1;
            if (oldDuration >= 101)
                mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        }
        return;
    }

    if (moby[MOBY_STATE] == 1) {
        int handle;
        unsigned char *record;
        float angle;
        float vertical;
        mobyConsumeStateEntryLatch_Metropolis(moby);
        handle = *(int *)(pvars + PV_SOUND_HANDLE);
        if (handle == -1 ||
            (record = g_soundHandleRecords + handle * 0x80,
             *(void **)(record + 0xDC) != moby || record[0xD0] == 0)) {
            *(int *)(pvars + PV_SOUND_HANDLE) = vaSoundMobyPlayFunc_Metropolis(3, 4, moby);
        }
        if (moby[MOBY_ANIM_SEQUENCE] != 1)
            mobyAnimBlendToSequence_Metropolis(moby, 1, 0, 10);
        mobyAttitudeUpdateTowardPoint_Metropolis(
            moby, (const float *)(g_effectActorPaths[*(int *)(pvars + PV_SOURCE_ACTOR_INDEX)] +
                                  *(int *)(pvars + PV_ACTOR_PATH_POINT) * 0x10 + 0x10));
        angle = *(float *)(pvars + PV_AIM_ANGLE_DEGREES);
        vertical = g_effect1a91VerticalAmplitude *
                   vaFastSinf_Metropolis(angle * 0.0174532924f);
        angle += g_effect1a91AimStepDegrees;
        *(float *)(pvars + PV_AIM_ANGLE_DEGREES) = angle;
        if (360.0f <= angle) *(float *)(pvars + PV_AIM_ANGLE_DEGREES) = 0.0f;
        *(float *)(moby + MOBY_POSITION + 8) =
            *(float *)(pvars + PV_FIELD_230) + 0.600000024f + vertical;
        *(int *)(pvars + PV_STATE2_DURATION) = 0;
        return;
    }

    if (moby[MOBY_STATE] == 3) {
        mobyConsumeStateEntryLatch_Metropolis(moby);
        if ((mobyUpdateEffectMotionAndDamagePulse_Metropolis(
                 moby, pvars + PV_COLOR_PULSE) & 2) != 0)
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    }
}
