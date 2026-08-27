/* Hovership four-handle sound transition and modulation state machine
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern unsigned char g_soundHandleRecords_Metropolis[]; /* 0x1fe1a0 */
extern int hovershipHasActivePrimaryPilot_Metropolis(const Moby *moby); /* 0x3f31f0 */
extern void soundStopHandle_Metropolis(int handle);       /* 0x4b7558 */
extern int vaSoundMobyPlayFunc_Metropolis(
    int sound, int flags, Moby *moby);                    /* 0x4b78b0 */
extern int soundSetHandleVolume_Metropolis(
    int handle, int volume);                             /* 0x4b7cd8 */
extern int soundSetHandlePitch_Metropolis(
    int handle, int pitch);                              /* 0x4b7d00 */
extern float vecLength_Metropolis(const float *vector);  /* 0x451ff0 */
extern float angleAddWrapPi_Metropolis(float lhs, float rhs); /* 0x452f08 */
extern float vaFastSinf_Metropolis(float angle);         /* 0x4524c0 */
extern int lerpIntRound_Metropolis(float t, int start, int end); /* 0x477bb0 */

static unsigned char *hovershipSoundRecord(signed char handle)
{
    return g_soundHandleRecords_Metropolis + (int)handle * 0x80;
}

static int hovershipSoundHandleIsLiveFor(
    signed char handle, const Moby *moby)
{
    unsigned char *record;

    if (handle == -1)
        return 0;
    record = hovershipSoundRecord(handle);
    return *(const Moby **)(record + 0xDC) == moby && record[0xD0] != 0;
}

static void hovershipStopOwnedHandle(
    signed char *handle, const Moby *moby)
{
    if (hovershipSoundHandleIsLiveFor(*handle, moby))
        soundStopHandle_Metropolis(*handle);
    *handle = -1;
}

/* hovershipUpdateSoundState_Metropolis  452 instructions
 * contract : transition four owner-validated sound handles and modulate three active loops
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : sound meanings are inferred from control inputs; handle table and child pointers are trusted
 *
 * ## MODES TWO, ONE, AND ZERO DELIBERATELY TAKE MULTIPLE FRAMES TO TRANSITION
 *
 * Mode two changes to one only outside substates 10, 7, and 8, then returns. Mode one maintains
 * sound three while there is no active primary pilot; pilot arrival stops it, changes to mode zero,
 * and returns before starting engine loops. Mode zero similarly stops handles 2/0/3 and changes to
 * mode one on pilot loss without starting sound three until the next call. Any other mode returns.
 *
 * Substate ten shuts down handles 2/0/3 (and handle 1 when coming from mode one), plays one-shot
 * sound zero with flags zero, and enters mode two. Mode two itself does nothing while substate ten.
 *
 * ## EVERY HANDLE IS A SIGNED BYTE AND VALIDATION IS OWNER PLUS NONZERO STATE
 *
 * Handles at pvar +0x430..+0x433 are loaded with `lb`; only -1 is rejected before the signed
 * `handle*0x80` table index. Retail then requires record owner +0xdc to equal this moby and merely
 * requires state byte +0xd0 nonzero—not the narrower 1/2/7 active-state predicate used elsewhere.
 * A stale, foreign, or zero-state handle is replaced only on ensure paths and is stopped only when
 * both tests pass.
 *
 * ## HANDLE THREE GATES HANDLE ZERO'S ENGINE MODULATION
 *
 * After ensuring engine handle zero (sound two), retail tests movement handle three before updating
 * handle zero. Only a live owner-matched handle three advances throttle +0x438 by pi/40, samples sine,
 * and writes handle-zero pitch `lerp(length,-381,1143) + trunc(sine*40)` plus volume 768. This is not
 * a decompiler mix-up: objdump loads +0x433 for the gate and +0x430 for both setters.
 *
 * ## MOVEMENT AND PILOT INPUT DRIVE THE OTHER TWO LOOPS
 *
 * Absolute +0x2b0 above 1e-5 ensures sound five on handle three, scales by 3.3333333, then maps
 * volume 650..840 and pitch 0..762. Otherwise that handle is stopped and cleared. Pilot +0x114,
 * suppressed by a positive +0x320 short, must be ordered-greater than 1e-4 to sustain sound four on
 * handle two; its volume maps 0..512 and pitch -254..254. NaN fails both ordered threshold tests.
 */
void hovershipUpdateSoundState_Metropolis(Moby *moby)
{
    unsigned char *mobyBytes = (unsigned char *)moby;
    unsigned char *pvars = (unsigned char *)moby->pVar;
    signed char *handles = (signed char *)(pvars + 0x430);
    int mode = *(int *)(pvars + 0x434);

    if (mode == 2) {
        unsigned int substate = mobyBytes[0xBC];

        if (substate != 10 && substate != 7 && substate != 8)
            *(int *)(pvars + 0x434) = 1;
        return;
    }
    if (mode != 0 && mode != 1)
        return;

    if (mode == 1) {
        if (hovershipHasActivePrimaryPilot_Metropolis(moby) == 1) {
            hovershipStopOwnedHandle(&handles[1], moby);
            *(int *)(pvars + 0x434) = 0;
            return;
        }

        if (mobyBytes[0xBC] != 10) {
            if (!hovershipSoundHandleIsLiveFor(handles[1], moby))
                handles[1] = (signed char)vaSoundMobyPlayFunc_Metropolis(
                    3, 4, moby);
            if (hovershipSoundHandleIsLiveFor(handles[1], moby))
                soundSetHandleVolume_Metropolis(handles[1], 0x300);
            return;
        }

        hovershipStopOwnedHandle(&handles[1], moby);
        goto shutdown;
    }

    if (hovershipHasActivePrimaryPilot_Metropolis(moby) == 0) {
        hovershipStopOwnedHandle(&handles[2], moby);
        hovershipStopOwnedHandle(&handles[0], moby);
        hovershipStopOwnedHandle(&handles[3], moby);
        *(int *)(pvars + 0x434) = 1;
        return;
    }

    if (mobyBytes[0xBC] == 10)
        goto shutdown;

    if (!hovershipSoundHandleIsLiveFor(handles[0], moby))
        handles[0] = (signed char)vaSoundMobyPlayFunc_Metropolis(
            2, 4, moby);

    /* Retail gates handle-zero modulation with handle three, not handle zero. */
    if (hovershipSoundHandleIsLiveFor(handles[3], moby)) {
        float controlLength = vecLength_Metropolis((float *)(pvars + 0x290));
        float throttle = angleAddWrapPi_Metropolis(
            *(float *)(pvars + 0x438), 0.07853982f);
        float sine;
        int pitch;

        *(float *)(pvars + 0x438) = throttle;
        sine = vaFastSinf_Metropolis(throttle);
        pitch = lerpIntRound_Metropolis(controlLength, -381, 1143);
        pitch += (int)(sine * 40.0f);
        soundSetHandlePitch_Metropolis(handles[0], pitch);
        soundSetHandleVolume_Metropolis(handles[0], 0x300);
    }

    {
        float speedMagnitude = fabsf(*(float *)(pvars + 0x2B0));

        if (0.00001f < speedMagnitude) {
            float normalized;
            int volume;

            if (!hovershipSoundHandleIsLiveFor(handles[3], moby))
                handles[3] = (signed char)vaSoundMobyPlayFunc_Metropolis(
                    5, 4, moby);
            normalized = speedMagnitude * 3.3333333f;
            volume = lerpIntRound_Metropolis(normalized, 650, 840);
            if (hovershipSoundHandleIsLiveFor(handles[3], moby)) {
                soundSetHandleVolume_Metropolis(handles[3], volume);
                soundSetHandlePitch_Metropolis(
                    handles[3],
                    lerpIntRound_Metropolis(normalized, 0, 762));
            }
        } else {
            hovershipStopOwnedHandle(&handles[3], moby);
        }
    }

    {
        unsigned char *child = *(unsigned char **)(pvars + 0x384);
        unsigned char *pilot = *(unsigned char **)(child + 0x2D8);
        float pilotInput = 0.0f;

        if (pilot != 0) {
            pilotInput = *(float *)(pilot + 0x114);
            if (*(short *)(pilot + 0x320) > 0)
                pilotInput = 0.0f;
        }

        if (!(0.0001f < pilotInput)) {
            hovershipStopOwnedHandle(&handles[2], moby);
            return;
        }
        if (!hovershipSoundHandleIsLiveFor(handles[2], moby))
            handles[2] = (signed char)vaSoundMobyPlayFunc_Metropolis(
                4, 4, moby);
        if (hovershipSoundHandleIsLiveFor(handles[2], moby)) {
            int volume = lerpIntRound_Metropolis(pilotInput, 0, 512);
            int pitch = lerpIntRound_Metropolis(pilotInput, -254, 254);

            soundSetHandleVolume_Metropolis(handles[2], volume);
            soundSetHandlePitch_Metropolis(handles[2], pitch);
        }
        return;
    }

shutdown:
    hovershipStopOwnedHandle(&handles[2], moby);
    hovershipStopOwnedHandle(&handles[0], moby);
    hovershipStopOwnedHandle(&handles[3], moby);
    (void)vaSoundMobyPlayFunc_Metropolis(0, 0, moby);
    *(int *)(pvars + 0x434) = 2;
}
