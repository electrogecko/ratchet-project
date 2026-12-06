/* Turbo-slider lifecycle, rig initialization, and camera-angle tweening.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern int *g_playerCount;                       /* 0x2412a0 */
extern int g_levelId_Metropolis;                 /* 0x24145c */
extern unsigned char *g_mobyPoolBase;            /* vaBEGIN_MOBY_PTR */
extern float g_turboSliderDurationLevel18;       /* 0x246c04 */
extern float g_turboSliderDurationDefault;       /* 0x246c00 */
extern unsigned char g_turboSliderRigTableA[];   /* 0x3982c0 */
extern unsigned char g_turboSliderRigTableB[];   /* 0x39834c */
extern unsigned char *g_matchRules;              /* 0x2417c0 */
extern float vaGAME_CAMERA_Metropolis[];         /* 0x25a040 */

extern void vaMobyDeleteFunc_Metropolis(Moby *moby);
extern void mobyRegisterTrackedMoby_Metropolis(Moby *moby, int owner);
extern void vehicleChildSnapSpawnPosition_Metropolis(
    float scale, Moby *moby, const float *position);
extern void vehicleChildRegisterCallbacks_Metropolis(
    int type, void (*init)(Moby *), void (*updateControl)(void *),
    void (*updateTarget)(void *));
extern void *vehicleChildSpawn_Metropolis(
    float scale, int type, Moby *moby, int owner, int flags);
extern void turboSliderInitRig_Metropolis(Moby *moby);
extern void turboSliderChildUpdateControl_Metropolis(void *child);
extern void turboSliderChildUpdateTargetVector_Metropolis(void *child);
extern void turboSliderUpdatePoseVectors_Metropolis(Moby *moby);
extern void mobyAttachManipulator_Metropolis(
    Moby *moby, int sequence, void *manipulator);
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previous);
extern void cameraSetPlayerModeRequest_Metropolis(int playerIndex, int mode);
extern float angleSubWrapPi_Metropolis(float angle, float reference);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern void quatFromAxisAngle_Metropolis(float angle, float *out, int axis);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
extern void mobyRefreshEffectFacingVector_Metropolis(Moby *moby);
extern void turboSliderUpdateSoundEffects_Metropolis(Moby *moby);

#define TS_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define TS_I16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define TS_U16(base, offset) \
    (*(unsigned short *)((unsigned char *)(base) + (offset)))
#define TS_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define TS_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define TS_PTR(base, offset) \
    (*(unsigned char **)((unsigned char *)(base) + (offset)))

static void turboSliderCopyQword(void *destination, const void *source)
{
    unsigned int *out = (unsigned int *)destination;
    const unsigned int *in = (const unsigned int *)source;
    out[0] = in[0]; out[1] = in[1]; out[2] = in[2]; out[3] = in[3];
}

static float turboSliderStepTowardZero(float value, float step)
{
    float next;
    if (value == 0.0f)
        return value;
    next = value - step;
    if ((value > 0.0f && next < 0.0f) ||
        (value < 0.0f && next > 0.0f))
        next = 0.0f;
    return next;
}

/* turboSliderUpdate_Metropolis  327 instructions
 * contract : initialize the slider/vehicle-child rig, attach live animation
 *            manipulators, tween camera/pose angles, and maintain near effects
 * confidence: high
 * matchable: NO -- retail copies child transforms and a quaternion with lq/sq
 * risks    : seven moby indices, seventeen manipulator-presence bytes, spawned
 *            child state, and the optional match-rules pointer are trusted
 */
void turboSliderUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *child = TS_PTR(pvars, 0x6D0);
    unsigned char drawn;
    int i;

    if (TS_U8(pvars, 0x62) == 1) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }
    if (*g_playerCount > 1)
        TS_U8(moby, 0x62) = 0;

    if (moby->state == 0) {
        for (i = 0; i < 7; ++i) {
            int index = TS_I32(pvars, 0x7B4 + i * 4);
            if (index != -1) {
                unsigned char *part = g_mobyPoolBase + index * 0x100;
                TS_I32(part, 0x98) = 0;
                TS_U16(part, 0x34) |= 0x41u;
            }
        }
        TS_PTR(pvars, 0x00) = pvars + 0x30;
        TS_U16(moby, 0x34) |= 0x5020u;
        if (g_levelId_Metropolis == 0x14) {
            TS_F32(pvars, 0x30) = 200.0f;
            TS_I16(pvars, 0x34) = 200;
        } else {
            float duration = g_levelId_Metropolis == 0x12 ?
                g_turboSliderDurationLevel18 : g_turboSliderDurationDefault;
            TS_F32(pvars, 0x30) = duration;
            TS_I16(pvars, 0x34) = (short)(int)duration;
        }
        TS_U8(pvars, 0x3E) = 3;
        TS_F32(pvars, 0x40) = 0.95f;
        TS_U16(moby, 0x54) = 0x1FFu;
        TS_U8(moby, 0x56) = 0xFFu;
        TS_U8(moby, 0x52) &= 0xE7u;
        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        vehicleChildSnapSpawnPosition_Metropolis(1.5f, moby, moby->position);
        vehicleChildRegisterCallbacks_Metropolis(
            0, turboSliderInitRig_Metropolis,
            turboSliderChildUpdateControl_Metropolis,
            turboSliderChildUpdateTargetVector_Metropolis);
        child = (unsigned char *)vehicleChildSpawn_Metropolis(
            1.5f, 0, moby, -1, 0xE10);
        TS_PTR(pvars, 0x6D0) = child;
        moby->guberMoby = child;
        TS_I32(pvars, 0x784) = -1;
        TS_I32(pvars, 0x788) = 2;
        TS_I32(pvars, 0x778) = -1;
        TS_I32(pvars, 0x77C) = -1;
        TS_I32(pvars, 0x780) = -1;
        for (i = 0; i < 4; ++i)
            TS_I32(pvars, 0x790 + i * 4) = 0;
        TS_I32(pvars, 0x75C) = 0;
        TS_F32(pvars, 0x6DC) = moby->position[2];
        if (g_levelId_Metropolis == 0x15CC ||
            g_levelId_Metropolis == 0xBC2 ||
            g_levelId_Metropolis == 0x18) {
            TS_U8(pvars, 0x715) = 0;
            TS_PTR(pvars, 0x720) = g_turboSliderRigTableA;
        } else {
            TS_U8(pvars, 0x715) = 1;
            TS_PTR(pvars, 0x720) = g_turboSliderRigTableB;
        }
        turboSliderInitRig_Metropolis(moby);
        turboSliderUpdatePoseVectors_Metropolis(moby);
        turboSliderCopyQword(child + 0x290, moby->position);
        turboSliderCopyQword(child + 0x2A0, moby->rotation);
        moby->scale =
            *(float *)((unsigned char *)moby->pClass + 0x24) * 0.75f;
        for (i = 0; i < 17; ++i) {
            if (TS_U8(pvars, 0x781 + i * 0x40) == 0)
                mobyAttachManipulator_Metropolis(
                    moby, i, pvars + 0x1E0 + i * 0x40);
        }
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        if (TS_I32(pvars, 0x748) != 0) {
            if (TS_U8(g_matchRules, 0x188) == 0)
                TS_I32(pvars, 0x748) = 0;
            if (TS_I32(pvars, 0x748) != 0) {
                drawn = TS_U8(moby, 0x31);
                goto turbo_slider_draw_effect;
            }
        }
        TS_U8(moby, 0xBC) = 8;
        drawn = TS_U8(moby, 0x31);
    } else if (moby->state == 1) {
        if (TS_I32(child, 0x2DC) == 0) {
            int request = TS_I32(pvars, 0x72C);
            if (request >= 0) {
                float delta;
                int ticks;
                if (request != 99)
                    cameraSetPlayerModeRequest_Metropolis(request, 0);
                delta = angleSubWrapPi_Metropolis(
                    TS_F32(pvars, 0x724), moby->rotation[2]);
                ticks = (int)(delta < 0.0f ? -delta : delta);
                TS_F32(pvars, 0x738) = delta;
                TS_I32(pvars, 0x72C) = -1;
                TS_I32(pvars, 0x730) = ticks;
                TS_F32(pvars, 0x73C) =
                    (delta < 0.0f ? -delta : delta) / (float)ticks;
                TS_F32(pvars, 0x734) = TS_F32(pvars, 0x728) / (float)ticks;
            }
        }
        if (TS_I32(pvars, 0x730) >= 0) {
            TS_I32(pvars, 0x730)--;
            TS_F32(pvars, 0x728) = turboSliderStepTowardZero(
                TS_F32(pvars, 0x728), TS_F32(pvars, 0x734));
            quatFromAxisAngle_Metropolis(
                TS_F32(pvars, 0x728), (float *)(pvars + 0x5B0), 1);
            turboSliderCopyQword(pvars + 0x5F0, pvars + 0x5B0);
            TS_F32(pvars, 0x724) = angleAddWrapPi_Metropolis(
                moby->rotation[2], TS_F32(pvars, 0x738));
            TS_F32(pvars, 0x738) = turboSliderStepTowardZero(
                TS_F32(pvars, 0x738),
                TS_F32(pvars, 0x738) < 0.0f ?
                    -TS_F32(pvars, 0x73C) : TS_F32(pvars, 0x73C));
            quatFromAxisAngle_Metropolis(
                angleSubWrapPi_Metropolis(
                    TS_F32(pvars, 0x724), moby->rotation[2]),
                (float *)(pvars + 0x570), 2);
        }
        drawn = TS_U8(moby, 0x31);
    } else {
        drawn = TS_U8(moby, 0x31);
    }

turbo_slider_draw_effect:
    if (drawn != 0 &&
        vecDistanceSquared_Metropolis(vaGAME_CAMERA_Metropolis, moby->position) < 484.0f) {
        mobyRefreshEffectFacingVector_Metropolis(moby);
        TS_U8(moby, 0x6F) = 0x14;
    }
    turboSliderUpdateSoundEffects_Metropolis(moby);
}
