/* Ambient line-emitter record update
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern unsigned char g_soundHandleRecords_Metropolis[];      /* 0x1fe1a0 */
extern float vaGAME_CAMERA_Metropolis[4];                    /* 0x24a040 */

extern int vaSoundMobyPlayFunc_Metropolis(
    int soundId, int flags, unsigned int owner);
extern int vaSoundPlayByOClassFunc_Metropolis(
    int soundId, int flags, unsigned int owner, int oClass);
extern void vecProjectPointOntoLineSegment_Metropolis(
    float *out, const float *start, const float *end, const float *point);
extern float vecDistanceSquared_Metropolis(
    const float *a, const float *b);
extern void soundStopHandle_Metropolis(int handle);
extern int soundSetHandleVolume_Metropolis(int handle, int volume);

static unsigned char *ambientSoundHandleRecord(int handle)
{
    return g_soundHandleRecords_Metropolis + handle * 0x80;
}

static int ambientSoundHandleIsLiveForOwner(
    int handle, unsigned int owner)
{
    unsigned char *handleRecord = ambientSoundHandleRecord(handle);

    return *(unsigned int *)(handleRecord + 0xDC) == owner &&
           handleRecord[0xD0] != 0;
}

static void ambientCopySpatialQword(
    unsigned char *handleRecord, const float *position)
{
    float *destination = (float *)(handleRecord + 0xE0);
    int component;

    /* Retail transfers the entire vector with one EE lq/sq pair. */
    for (component = 0; component < 4; ++component)
        destination[component] = position[component];
}

/* soundUpdateAmbientEmitterRecord_Metropolis  173 instructions
 * contract : maintain three line-emitter handles, attenuate them, and assign
 *            projected/start/end spatial positions while the listener is in range
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : signed handle bytes trust every value except -1; retail spatial
 *            updates use EE qword loads/stores and volume obeys live FCSR rounding
 *
 * ## REFRESHES ONE THREE-HANDLE AMBIENT LINE EMITTER AGAINST THE CAMERA
 */
void soundUpdateAmbientEmitterRecord_Metropolis(void *recordPointer)
{
    unsigned char *record = (unsigned char *)recordPointer;
    signed char *handles = (signed char *)(record + 1);
    unsigned int owner = *(unsigned int *)(record + 0x14);
    float projected[4];
    float distanceSquared;
    float radius;
    float normalizedDistance;
    float attenuation;
    int volume;
    int index;

    for (index = 0; index < 3; ++index) {
        int handle = handles[index];

        if (handle == -1 ||
            !ambientSoundHandleIsLiveForOwner(handle, owner)) {
            int soundId = *(int *)(record + 0x10);
            int oClass = *(int *)(record + 0x18);

            if (oClass == -1)
                handle = vaSoundMobyPlayFunc_Metropolis(
                    soundId, 0x1C, owner);
            else
                handle = vaSoundPlayByOClassFunc_Metropolis(
                    soundId, 0x1C, owner, oClass);
            handles[index] = (signed char)handle;
        }
    }

    vecProjectPointOntoLineSegment_Metropolis(
        projected, (const float *)(record + 0x40),
        (const float *)(record + 0x50), vaGAME_CAMERA_Metropolis);
    distanceSquared = vecDistanceSquared_Metropolis(
        projected, vaGAME_CAMERA_Metropolis);
    radius = *(float *)(record + 8);

    if (radius * radius < distanceSquared) {
        for (index = 0; index < 3; ++index) {
            int handle = handles[index];

            if (handle != -1 &&
                ambientSoundHandleIsLiveForOwner(handle, owner))
                soundStopHandle_Metropolis(handle);
            handles[index] = -1;
        }
        return;
    }

    attenuation = 0.0f;
    normalizedDistance = sqrtf(distanceSquared) * (1.0f / radius);
    if (normalizedDistance < 1.0f)
        attenuation = 1.0f - normalizedDistance;
    volume = (int)lrintf(attenuation * 1024.0f);

    if (handles[0] != -1 &&
        ambientSoundHandleIsLiveForOwner(handles[0], owner)) {
        soundSetHandleVolume_Metropolis(handles[0], volume);
        ambientCopySpatialQword(
            ambientSoundHandleRecord(handles[0]), projected);
    }

    if (handles[1] != -1 &&
        ambientSoundHandleIsLiveForOwner(handles[1], owner)) {
        soundSetHandleVolume_Metropolis(handles[1], volume);
        ambientCopySpatialQword(
            ambientSoundHandleRecord(handles[1]),
            (const float *)(record + 0x40));
    }

    if (handles[2] != -1 &&
        ambientSoundHandleIsLiveForOwner(handles[2], owner)) {
        soundSetHandleVolume_Metropolis(handles[2], volume);
        ambientCopySpatialQword(
            ambientSoundHandleRecord(handles[2]),
            (const float *)(record + 0x50));
    }
}
