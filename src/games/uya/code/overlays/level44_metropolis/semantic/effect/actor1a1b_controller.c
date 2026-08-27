/* 1a1b top-level controller and state machine
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void mobySetPackedColorRgb_Metropolis(void *moby, unsigned int color);    /* 0x47cbd0 */
extern void mobySetUniformScaleManipulator_Metropolis(
    void *moby, int slot, void *manipulator, float scale);                       /* 0x47f7d8 */
extern void family2ObjectQueueReleasePacket_Metropolis(int actorUid);            /* 0x531470 */
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(void *moby);    /* 0x5313b8 */
extern void effect1a1bUpdateCore_Metropolis(void *moby);                         /* 0x3e9f20 */
extern float randomAngleRadians_Metropolis(void);                               /* 0x474840 */
extern float collSampleRaisedPointLineHit_Metropolis(
    const float *point, int a, int b, float raise);                              /* 0x476108 */
extern void family2ObjectRegisterActiveActorTarget_Metropolis(int uid, int mode); /* 0x52f7c0 */
extern float vaFastArcTan_Metropolis(float x, float y);                          /* 0x452570 */
extern void mobyAngleSpringDamperWithState_Metropolis(
    float *angle, void *state, int mode, float target,
    float stiffnessA, float stiffnessB, float limit);                            /* 0x478318 */
extern float angleAbsDelta_Metropolis(float angle, float target);                /* 0x452ff0 */
extern float vaFastCosf_Metropolis(float angle);                                /* 0x4524a8 */
extern float vaFastSinf_Metropolis(float angle);                                /* 0x4524c0 */
extern float vecDistance3_Metropolis(const float *a, const float *b);            /* 0x4520a0 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previous);                                        /* 0x475180 */
extern void mobyAnimBlendToSequence_Metropolis(
    void *moby, int sequence, int a, int ticks);                                 /* 0x474e40 */
extern int vaSoundMobyPlayFunc_Metropolis(int sound, int flags, void *moby);     /* 0x4b78b0 */
extern int mobyConsumeStateEntryLatch_Metropolis(void *moby);                   /* 0x483030 */
extern float mobyAnimGetScaledFrameTime_Metropolis(void *moby);                 /* 0x46aa90 */
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out); /* 0x46bb60 */
extern void *effect109dGroupCreateOClass1b3aChild_Metropolis(
    const Vec4 *position, void *parent, void *unused, const Vec4 *vector,
    int modeWord, float pvarFloat0c);                                             /* 0x421d18 */
extern int mobyAnimCrossedScaledFrameTime_Metropolis(void *moby, float frame);   /* 0x47c578 */
extern void effectEmitDirectionalParticleBurst_Metropolis(
    float a, float b, float c, float d, float e, float f, float g,
    void *moby, const float *direction, const float *position,
    int h, int i, int j, int k, int l,
    int stack0, int stack1, int stack2, int stack3);                             /* 0x47a9b8 */
extern void soundStopHandle_Metropolis(int handle);                             /* 0x4b7558 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);          /* 0x4b74c8 */
extern void effect1a1bUpdateMotionVector_Metropolis(void *moby);                /* 0x3ea060, VU */
extern unsigned int vaColorLerpFunc_Metropolis(
    unsigned int current, unsigned int target, float amount);                    /* 0x453028 */
extern void vaRegisterDrawFunction_Metropolis(void (*draw)(void *), void *moby); /* 0x44b988 */
extern void oClass0cbeVuInstructionFragment_Metropolis(void *moby);              /* 0x3ea5e8, VU */

extern unsigned char *g_matchTeamControlTable; /* 0x34f4ec -- pointer */
extern unsigned char g_soundHandleRecords[];   /* 0x1fe1a0, stride 0x80 */
extern float g_effect1a1bState2ArrivalRadius;   /* 0x24704c */

#define MOBY_POSITION        0x0010
#define MOBY_STATE           0x0020
#define MOBY_MODE_BITS       0x0034
#define MOBY_ANIM_COUNTER    0x0042
#define MOBY_ANIM_SEQUENCE   0x0043
#define MOBY_ANIM_SPEED      0x0048
#define MOBY_PVAR            0x0068
#define MOBY_COLOR           0x0078
#define MOBY_GUBER           0x0090
#define MOBY_COLL_DATA       0x0098
#define MOBY_ROTATION        0x00F0

#define GUBER_UID            0x0000
#define GUBER_TARGET_MOBY    0x0018

#define PV_LIFECYCLE_STATE   0x003E
#define PV_PATH_SCALAR       0x0030
#define PV_TRAIL_BYTE_0      0x0058
#define PV_TRAIL_BYTE_1      0x005A
#define PV_HOME_POSITION     0x01F0
#define PV_WINDOW_X0         0x0204
#define PV_WINDOW_Y0         0x0208
#define PV_WINDOW_A          0x020C
#define PV_WINDOW_X1         0x0214
#define PV_WINDOW_Y1         0x0218
#define PV_WINDOW_B          0x021C
#define PV_EVENT_POSITION    0x0220
#define PV_VERTICAL_OFFSET   0x0230
#define PV_BOB_ANGLE         0x0234
#define PV_VERTICAL_SCALE    0x0238
#define PV_BOB_STEP          0x023C
#define PV_TURN_STATE        0x0240
#define PV_GROUND_VALID      0x0246
#define PV_DRAW_JOINT        0x0250
#define PV_SCALE_MANIPULATOR 0x0260
#define PV_TEAM_CONTROL_SLOT 0x02AC
#define PV_MOTION_VECTOR     0x02B0
#define PV_STATE4_ONCE       0x02C8
#define PV_SOUND_HANDLE      0x02CC
#define PV_TARGET_POSITION   0x02D0
#define PV_INITIAL_SCALAR    0x0300
#define PV_CHILD_SCALAR      0x0304

static int effect1a1bSoundHandleIsLive(int handle, void *moby)
{
    unsigned char *record;
    if (handle == -1) return 0;
    record = g_soundHandleRecords + handle * 0x80;
    return *(void **)(record + 0xDC) == moby && record[0xD0] != 0;
}

static void effect1a1bSteerToward(
    unsigned char *moby, unsigned char *p, const float *target, float acceleration)
{
    float yaw = vaFastArcTan_Metropolis(
        target[0] - *(float *)(moby + MOBY_POSITION + 0),
        target[1] - *(float *)(moby + MOBY_POSITION + 4));
    mobyAngleSpringDamperWithState_Metropolis(
        (float *)(moby + MOBY_ROTATION + 8), p + PV_TURN_STATE, 0,
        yaw, 0.0069813174f, 0.0069813174f, 0.29088822f);
    if (acceleration != 0.0f && angleAbsDelta_Metropolis(
            *(float *)(moby + MOBY_ROTATION + 8), yaw) < 0.7853982f) {
        *(float *)(p + PV_MOTION_VECTOR + 0) +=
            vaFastCosf_Metropolis(*(float *)(moby + MOBY_ROTATION + 8)) * acceleration;
        *(float *)(p + PV_MOTION_VECTOR + 4) +=
            vaFastSinf_Metropolis(*(float *)(moby + MOBY_ROTATION + 8)) * acceleration;
    }
}

/* effect1a1bUpdate  2540 bytes / 635 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: unlikely -- mixed-register float calls and the state-99 burst are hand-shaped
 * risks    : state names and the global state-two arrival radius remain provisional
 *
 * ## THREE TARGET STATES USE REAL ATAN2 AND TWO-INPUT ANGULAR DELTA
 *
 * States 2, 3 and 7 load target X/Y deltas into `$f12/$f13`. The export drops Y from atan2 and
 * the target angle from `angleAbsDelta`. Their spring call likewise has four float lanes plus
 * `(rotation.z,pvars+0x240,0)` in integer registers.
 *
 * ## STATE 3 HAS AN ODD ARRIVAL TEST; STATE 7 DOES NOT
 *
 * State 3 returns to idle only when its distance test succeeds AND absolute vertical delta is at
 * least 3.9. This looks inverted, but the assembly's `c.le.s 3.9,absDelta` and branch-likely are
 * unambiguous. State 7 only uses its 0.5 distance test. State 4 creates one 1b3a child during
 * animation frames 9..14 and forwards hidden `$8=1` plus pvar float `+0x304` in `$f12`.
 */
void effect1a1bUpdate_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    int uid = *(int *)(guber + GUBER_UID);
    int teamSlot = *(int *)(p + PV_TEAM_CONTROL_SLOT);
    int targetMode = *(int *)(g_matchTeamControlTable + teamSlot * 4 + 0x88);
    unsigned char state;

    *(int *)(guber + GUBER_TARGET_MOBY) = targetMode;
    if (targetMode == 0) mobySetPackedColorRgb_Metropolis(moby, 0xFF4F0000u);
    else if (targetMode == 1) mobySetPackedColorRgb_Metropolis(moby, 0xFF00004Fu);
    mobySetUniformScaleManipulator_Metropolis(
        moby, 2, p + PV_SCALE_MANIPULATOR, 3.6f);

    if (p[PV_LIFECYCLE_STATE] == 2) {
        family2ObjectQueueReleasePacket_Metropolis(uid);
        family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
        goto release;
    }

    effect1a1bUpdateCore_Metropolis(moby);
    state = moby[MOBY_STATE];
    if (state == 0) {
        Vec4 probe;
        float ground;
        *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x1000;
        *(float *)(p + PV_VERTICAL_OFFSET) = 0.8f;
        *(float *)(p + PV_BOB_ANGLE) = randomAngleRadians_Metropolis();
        *(Vec4 *)(p + PV_MOTION_VECTOR) = (Vec4){0, 0, 0, 0};
        *(float *)(p + PV_BOB_STEP) = 0.03490659f;
        *(float *)(p + PV_PATH_SCALAR) = *(float *)(p + PV_INITIAL_SCALAR);
        p[PV_TRAIL_BYTE_0] = 15;
        p[PV_TRAIL_BYTE_1] = 9;
        *(float *)(p + PV_VERTICAL_SCALE) = 0.5f;
        if (moby[MOBY_ANIM_SEQUENCE] != 0)
            mobyAnimBlendToSequence_Metropolis(moby, 0, 0, 0);
        moby[MOBY_STATE] = 1;
        *(Vec4 *)(p + PV_HOME_POSITION) = *(Vec4 *)(moby + MOBY_POSITION);
        probe = *(Vec4 *)(moby + MOBY_POSITION);
        ground = collSampleRaisedPointLineHit_Metropolis(
            (const float *)&probe, 0, 0, 0.5f);
        if (*(float *)(moby + MOBY_POSITION + 8) - 10.0f < ground) {
            /* Retail samples the identical point a second time instead of reusing `ground`. */
            *(float *)(p + PV_HOME_POSITION + 8) = collSampleRaisedPointLineHit_Metropolis(
                (const float *)&probe, 0, 0, 0.5f);
            *(short *)(p + PV_GROUND_VALID) = 1;
        } else {
            *(float *)(p + PV_HOME_POSITION + 8) =
                *(float *)(moby + MOBY_POSITION + 8);
            *(short *)(p + PV_GROUND_VALID) = 0;
        }
        p[0x39] = 0;
        *(Vec4 *)(p + PV_EVENT_POSITION) = *(Vec4 *)(p + PV_HOME_POSITION);
        family2ObjectRegisterActiveActorTarget_Metropolis(uid, targetMode);
        *(int *)(p + PV_SOUND_HANDLE) = -1;
    } else if (state == 2) {
        effect1a1bSteerToward(moby, p, (const float *)(p + PV_TARGET_POSITION),
                             0.0055555557f);
        if (vecDistance3_Metropolis((const float *)(moby + MOBY_POSITION),
                                    (const float *)(p + PV_TARGET_POSITION)) <
            g_effect1a1bState2ArrivalRadius) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
            if (moby[MOBY_ANIM_SEQUENCE] != 3)
                mobyAnimBlendToSequence_Metropolis(moby, 3, 0, 3);
        }
        goto ensure_sound;
    } else if (state == 3 || state == 7) {
        const float *target = (const float *)(p +
            (state == 3 ? PV_HOME_POSITION : PV_EVENT_POSITION));
        if (state == 3) {
            *(float *)(p + PV_VERTICAL_SCALE) = 0.5f;
            *(float *)(p + PV_VERTICAL_OFFSET) = 0.8f;
        }
        effect1a1bSteerToward(moby, p, target,
                             state == 3 ? 0.0055555557f : 0.0033333334f);
        if (vecDistance3_Metropolis((const float *)(moby + MOBY_POSITION), target) <
                (state == 3 ? 1.0f : 0.5f) &&
            (state == 7 || 3.9f <= __builtin_fabsf(
                target[2] - *(float *)(moby + MOBY_POSITION + 8)))) {
            if (moby[MOBY_ANIM_SEQUENCE] != 0)
                mobyAnimBlendToSequence_Metropolis(moby, 0, 0, 3);
            moby[MOBY_STATE] = 1;
        }
        goto ensure_sound;
    } else if (state == 4) {
        float frame;
        if (mobyConsumeStateEntryLatch_Metropolis(moby))
            *(int *)(p + PV_STATE4_ONCE) = 1;
        effect1a1bSteerToward(moby, p, (const float *)(p + PV_TARGET_POSITION), 0.0f);
        frame = mobyAnimGetScaledFrameTime_Metropolis(moby);
        if (moby[MOBY_ANIM_COUNTER] != moby[MOBY_ANIM_SEQUENCE] ||
            frame < 9.0f || 14.0f < frame) {
            *(float *)(moby + MOBY_ANIM_SPEED) = 1.0f;
        } else {
            if (*(int *)(p + PV_STATE4_ONCE) != 0) {
                *(int *)(p + PV_STATE4_ONCE) = 0;
                if (__builtin_fabsf(*(float *)(moby + MOBY_POSITION + 8) -
                                    *(float *)(p + PV_TARGET_POSITION + 8)) < 5.0f) {
                    Vec4 joint;
                    mobyGetJointWorldPosition_Metropolis(moby, 3, (float *)&joint);
                    effect109dGroupCreateOClass1b3aChild_Metropolis(
                        &joint, moby, 0, (const Vec4 *)(p + PV_TARGET_POSITION),
                        1, *(float *)(p + PV_CHILD_SCALAR));
                }
            }
            *(float *)(moby + MOBY_ANIM_SPEED) = 0.6f;
            {
                float progress = (frame - 9.0f) / 5.0f;
                float angle;
                *(float *)(p + PV_WINDOW_A) = progress / 3.0f;
                *(float *)(p + PV_WINDOW_B) = (progress + progress) / 3.0f;
                angle = randomAngleRadians_Metropolis();
                *(float *)(p + PV_WINDOW_X0) = vaFastSinf_Metropolis(angle) * 0.25f * progress;
                *(float *)(p + PV_WINDOW_Y0) = vaFastCosf_Metropolis(angle) * 0.25f * progress;
                *(float *)(p + PV_WINDOW_X1) = vaFastSinf_Metropolis(angle) * 0.25f * progress;
                *(float *)(p + PV_WINDOW_Y1) = vaFastCosf_Metropolis(angle) * 0.25f * progress;
            }
        }
        if (mobyAnimCrossedScaledFrameTime_Metropolis(moby, 14.0f)) {
            *(float *)(p + PV_VERTICAL_OFFSET) = 0.8f;
            *(float *)(p + PV_VERTICAL_SCALE) = 0.5f;
            if (moby[MOBY_ANIM_SEQUENCE] != 2)
                mobyAnimBlendToSequence_Metropolis(moby, 2, 0, 3);
            moby[MOBY_STATE] = 3;
        }
    } else if (state == 99) {
        Vec4 burstPosition = *(Vec4 *)(moby + MOBY_POSITION);
        int handle;
        burstPosition.z += 1.0f;
        vaSoundMobyPlayFunc_Metropolis(1, 0, moby);
        effectEmitDirectionalParticleBurst_Metropolis(
            2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, 0.0f,
            moby, (const float *)(p + PV_MOTION_VECTOR), (const float *)&burstPosition,
            5, 2, 4, -1, 0, 1, -1, 0, 0x01010001);
        handle = *(int *)(p + PV_SOUND_HANDLE);
        if (effect1a1bSoundHandleIsLive(handle, moby)) soundStopHandle_Metropolis(handle);
        *(int *)(p + PV_SOUND_HANDLE) = -1;
        goto release;
    } else if (state == 1) {
ensure_sound:
        if (!effect1a1bSoundHandleIsLive(*(int *)(p + PV_SOUND_HANDLE), moby))
            *(int *)(p + PV_SOUND_HANDLE) = vaSoundMobyPlayFunc_Metropolis(0, 4, moby);
    }

    effect1a1bUpdateMotionVector_Metropolis(moby);
    state = moby[MOBY_STATE];
    if (state != 5 && (signed char)state >= 0) {
        unsigned int targetColor =
            (state == 4 || state == 6) ? 0x7F2828A0u : 0x7F20FF20u;
        *(unsigned int *)(moby + MOBY_COLOR) = vaColorLerpFunc_Metropolis(
            *(unsigned int *)(moby + MOBY_COLOR), targetColor, 0.1f);
        mobyGetJointWorldPosition_Metropolis(moby, 3, (float *)(p + PV_DRAW_JOINT));
        vaRegisterDrawFunction_Metropolis(oClass0cbeVuInstructionFragment_Metropolis, moby);
    }
    return;

release:
    mobySetStateAndRememberPrevious_Metropolis(moby, 0x25, -1);
    *(void **)(moby + MOBY_COLL_DATA) = 0;
    *(unsigned short *)(moby + MOBY_MODE_BITS) =
        (unsigned short)((*(unsigned short *)(moby + MOBY_MODE_BITS) | 0x0041) & 0xEFFF);
    soundStopHandlesForOwner_Metropolis(moby, 1);
}
