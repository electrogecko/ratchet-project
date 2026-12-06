/* Turbo-slider four-handle sound state machine and motion feedback.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"
#include <math.h>

extern unsigned char g_soundHandleRecords_Metropolis[]; /* 0x1fe1a0 */

extern int turboSliderHasActivePilot_Metropolis(Moby *moby);
extern void soundStopHandle_Metropolis(int handle);
extern int vaSoundMobyPlayFunc_Metropolis(
    int sound, int flags, Moby *moby);
extern int soundSetHandleVolume_Metropolis(int handle, int volume);
extern int soundSetHandlePitch_Metropolis(int handle, int pitch);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern float vecLength_Metropolis(const float *vector);
extern float angleAddWrapPi_Metropolis(float lhs, float rhs);
extern void vecFromSphericalAngles_Metropolis(
    float radius, float azimuth, float elevation, float *out);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);
extern float vecDot3_Metropolis(const float *first, const float *second);

#define TSS_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define TSS_S16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define TSS_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define TSS_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define TSS_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

static int turboSliderSoundHandleIsLiveFor(int handle, const Moby *moby)
{
    unsigned char *record;

    if (handle == -1)
        return 0;
    record = g_soundHandleRecords_Metropolis + handle * 0x80;
    return *(const Moby **)(record + 0xDC) == moby && record[0xD0] != 0;
}

static void turboSliderStopOwnedHandle(
    unsigned char *pvars, int offset, Moby *moby)
{
    int handle = TSS_I32(pvars, offset);

    if (turboSliderSoundHandleIsLiveFor(handle, moby))
        soundStopHandle_Metropolis(handle);
    TSS_I32(pvars, offset) = -1;
}

static int turboSliderEnsureOwnedHandle(
    unsigned char *pvars, int offset, int sound, Moby *moby)
{
    int handle = TSS_I32(pvars, offset);

    if (!turboSliderSoundHandleIsLiveFor(handle, moby)) {
        handle = vaSoundMobyPlayFunc_Metropolis(sound, 4, moby);
        TSS_I32(pvars, offset) = handle;
    }
    return handle;
}

static void turboSliderShutdownSounds(
    unsigned char *pvars, Moby *moby)
{
    vaSoundMobyPlayFunc_Metropolis(9, 0, moby);
    turboSliderStopOwnedHandle(pvars, 0x778, moby);
    turboSliderStopOwnedHandle(pvars, 0x77C, moby);
    turboSliderStopOwnedHandle(pvars, 0x780, moby);
    turboSliderStopOwnedHandle(pvars, 0x784, moby);
    TSS_I32(pvars, 0x788) = 2;
}

/* turboSliderUpdateSoundEffects_Metropolis  533 instructions
 * contract : transition four owner-validated slider sound handles, modulate
 *            engine/rolling/skid loops, and emit pose-change one-shots
 * confidence: high
 * matchable: NO -- retail copies the four-float feedback snapshot with lq/sq
 * risks    : child, sound table, handles, timers, and pvar motion fields are
 *            trusted; stale foreign handles are cleared without being stopped
 *
 * Modes 2->1 and 1->0 are deliberately one-frame transitions. In active mode
 * zero, +0x78c drives sound seven quadratically, child velocity drives sound
 * six, and a sideways normalized velocity starts sound eight at pitch -1016.
 */
void turboSliderUpdateSoundEffects_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int mode = TSS_I32(pvars, 0x788);

    if (mode == 2) {
        unsigned int substate = TSS_U8(moby, 0x54);

        if (substate != 10 && substate != 7 && substate != 8)
            TSS_I32(pvars, 0x788) = 1;
        return;
    }
    if (mode != 0 && mode != 1)
        return;

    if (mode == 1) {
        if (turboSliderHasActivePilot_Metropolis(moby) != 0) {
            vaSoundMobyPlayFunc_Metropolis(4, 0, moby);
            turboSliderStopOwnedHandle(pvars, 0x77C, moby);
            TSS_I32(pvars, 0x788) = 0;
            return;
        }
        if (TSS_U8(moby, 0x54) == 10) {
            turboSliderShutdownSounds(pvars, moby);
            return;
        }

        turboSliderEnsureOwnedHandle(pvars, 0x780, 5, moby);
        if (vaFastDecTimeShort_Metropolis(
                (short *)(pvars + 0x7A2)) == 0) {
            float t = (float)TSS_S16(pvars, 0x7A2) * (1.0f / 60.0f);
            int pitch = (int)(t * (float)(TSS_S16(pvars, 0x7A0) + 381)) - 381;
            int volume = (int)(t * 1024.0f);
            int oldHandle = TSS_I32(pvars, 0x77C);
            int newHandle = TSS_I32(pvars, 0x780);

            if (turboSliderSoundHandleIsLiveFor(oldHandle, moby)) {
                soundSetHandlePitch_Metropolis(oldHandle, pitch);
                soundSetHandleVolume_Metropolis(oldHandle, volume);
            }
            if (turboSliderSoundHandleIsLiveFor(newHandle, moby))
                soundSetHandleVolume_Metropolis(newHandle, 1024 - volume);
        } else {
            turboSliderStopOwnedHandle(pvars, 0x77C, moby);
        }
        return;
    }

    if (turboSliderHasActivePilot_Metropolis(moby) == 0) {
        TSS_S16(pvars, 0x7A2) = 60;
        turboSliderStopOwnedHandle(pvars, 0x778, moby);
        turboSliderStopOwnedHandle(pvars, 0x784, moby);
        TSS_I32(pvars, 0x788) = 1;
        return;
    }
    if (TSS_U8(moby, 0x54) == 10) {
        turboSliderShutdownSounds(pvars, moby);
        return;
    }

    turboSliderStopOwnedHandle(pvars, 0x780, moby);
    if (TSS_S16(pvars, 0x78C) > 20)
        TSS_S16(pvars, 0x78C) = 20;
    if (TSS_S16(pvars, 0x78C) < 0)
        TSS_S16(pvars, 0x78C) = 0;

    if (TSS_S16(pvars, 0x78C) == 0) {
        turboSliderStopOwnedHandle(pvars, 0x778, moby);
    } else {
        float intensity = (float)TSS_S16(pvars, 0x78C) * 0.05f;
        int pitch = (int)(intensity * intensity * 1016.0f) - 254;
        int handle = turboSliderEnsureOwnedHandle(pvars, 0x778, 7, moby);

        if (turboSliderSoundHandleIsLiveFor(handle, moby)) {
            soundSetHandlePitch_Metropolis(handle, pitch);
            soundSetHandleVolume_Metropolis(handle, 400);
        }
    }

    {
        unsigned char *child = (unsigned char *)TSS_PTR(pvars, 0x6D0);
        const float *velocity = (const float *)(child + 0x270);
        float speed = vecLength_Metropolis(velocity);
        int rolling = turboSliderEnsureOwnedHandle(pvars, 0x77C, 6, moby);
        float forward[4];
        float normalizedVelocity[4];
        float heading;
        float alignment;

        if (TSS_U8(child, 0x300) == 0)
            TSS_S16(pvars, 0x7A0) =
                (short)((int)(speed * 3429.0f) - 381);
        if (turboSliderSoundHandleIsLiveFor(rolling, moby))
            soundSetHandlePitch_Metropolis(
                rolling, TSS_S16(pvars, 0x7A0));

        heading = angleAddWrapPi_Metropolis(
            moby->rotation[2], TSS_F32(pvars, 0x74C));
        vecFromSphericalAngles_Metropolis(1.0f, heading, 0.0f, forward);
        vecNormalizeToLength_Metropolis(
            1.0f, normalizedVelocity, velocity);
        alignment = vecDot3_Metropolis(forward, normalizedVelocity);

        if (speed > 0.1f && TSS_U8(child, 0x300) == 0 &&
            fabsf(alignment) < 0.5f) {
            int skid = turboSliderEnsureOwnedHandle(pvars, 0x784, 8, moby);

            if (turboSliderSoundHandleIsLiveFor(skid, moby))
                soundSetHandlePitch_Metropolis(skid, -1016);
        } else {
            turboSliderStopOwnedHandle(pvars, 0x784, moby);
        }
    }

    {
        int changed = 0;
        int i;

        for (i = 0; i < 4; ++i) {
            if (fabsf(TSS_F32(pvars, 0x6B0 + i * 4) -
                      TSS_F32(pvars, 0x790 + i * 4)) > 0.25f) {
                changed = 1;
                break;
            }
        }
        if (changed)
            vaSoundMobyPlayFunc_Metropolis(1, 0, moby);
        __builtin_memcpy(pvars + 0x790, pvars + 0x6B0, 16);
    }
}
