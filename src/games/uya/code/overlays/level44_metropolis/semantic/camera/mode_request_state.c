/* Per-frame camera-mode requests, activity fades, and nearby-moby state
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern int cameraApplyHighestPriorityModifier_Metropolis(int playerIndex); /* 0x439728 */
extern int vaFastDecTimeInt_Metropolis(int *timer);                       /* 0x451b78 */
extern int vaFastDecTimeShort_Metropolis(short *timer);                   /* 0x451ba8 */
extern float angleAddWrapPi_Metropolis(float angle, float delta);         /* 0x452f08 */
extern float angleAbsDelta_Metropolis(float a, float b);                  /* 0x452ff0 */
extern float vaFastCosf_Metropolis(float angle);                          /* 0x4524a8 */
extern float vaFastSinf_Metropolis(float angle);                          /* 0x4524c0 */
extern void cameraSetFollowModeShort_Metropolis(int playerIndex, short mode); /* 0x42ef28 */
extern void cameraSetModeBlendRates_Metropolis(
    int playerIndex, float rate0, float rate1);                           /* 0x42ef60 */
extern void cameraSetModeTargetRates_Metropolis(
    int playerIndex, float rate0, float rate1);                           /* 0x42efb8 */
extern void cameraRequestCollisionDistanceReset_Metropolis(int playerIndex); /* 0x42f018 */
extern void cameraMarkSmoothingRequestDirty_Metropolis(int playerIndex);  /* 0x42f050 */
extern void cameraRequestDistanceSpring_Metropolis(
    int playerIndex, int copyToHold, float target, float rate);           /* 0x42ed78 */
extern void cameraRequestDistanceOffset_Metropolis(
    int playerIndex, float target, float rate);                           /* 0x42edd0 */
extern void cameraSetDistanceClampVector_Metropolis(
    int playerIndex, float x, float y, float z);                          /* 0x42f0c8 */
extern void cameraRequestForwardProjection_Metropolis(
    int playerIndex, const Vec4 *delta, float requestScale,
    float maximumAngle);                                                  /* 0x42f3f8 */
extern void metropolisRecoveredDirectCall_0042f090(
    int playerIndex, int duration);
extern void metropolisRecoveredDirectCall_0042f458(
    int playerIndex, const Vec4 *target, float angle, float extra);
extern int vaCollMobysSphereFix_Metropolis(
    float radius, const float *centre, int mode, void *ignore, int flags); /* 0x444898 */
extern void *mobyGetPVarStateObject_Metropolis(void *moby);               /* 0x4745f0 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern float g_cameraTargetRateBase;         /* 0x247d40 */
extern int g_cameraMode5Disable;             /* 0x242b3c */
extern int g_cameraRotationActivityEnabled;  /* 0x247d5c */
extern int g_cameraCollisionMaskByPlayer[];  /* 0x247ed8 */
extern float g_cameraDistanceScaleByPlayer[]; /* 0x242508 */
extern void *vaCollMobyList_Metropolis[];     /* 0x25fa80 */

/* cameraUpdateModeRequestState  560 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : recovered calls at 0x42f090/0x42f458 and several state-field names remain semantic
 *
 * ## GHIDRA INVENTED AN INPUT AND DROPPED MANY REAL LANES
 *
 * Assembly consumes only `$4=cameraCtx`; Ghidra's leading float parameter does not exist.
 * Request setters receive player index in `$4`, optional pointers/flags in integer lanes, and
 * rates in independent `$f12..$f14` lanes. This matters for every mode-specific request below,
 * especially the three-component clamp and the forward-projection maximum-angle argument.
 *
 * A block override at `+0x26c` freezes the dynamic target rate only after state timer `+0x174`
 * drains. With no override, retail reloads that timer to 15 every frame. Modes 17, 5, 16, 0x83,
 * and 0x7d install distinct distance/projection policies; mode 5 records a local flag which
 * suppresses only the later 2.75 distance-offset fallback, not its 6.75 distance spring.
 *
 * ## THE MOTION METRIC USES FOUR OVERLAPPING ANGLE PAIRS
 *
 * When global `0x247d5c` is enabled, retail calls the two-input angle-delta helper on
 * `(block+0x10c,+0x110)`, `(+0x110,+0x114)`, `(+0x114,+0x118)`, and
 * `(+0x118,+0x11c)`. Ghidra dropped each second float and made this look like four absolute
 * angles. Five times the mean delta drives a 32-tick activity hold, a 30-frame blend-rate ramp,
 * and a 45-frame return of `0x242508[player]` from zero to 0.85.
 *
 * The tracked-moby timer has a two-phase shape: values at least 401 count down without issuing
 * interpolation, and the 401-to-400 step clears directly to zero. Values below 401 count upward,
 * clamp at 400, and feed a zero-to-pi/2 recovered call. Input magnitude can reset it to 640.
 * Finally, a radius-15 moby query rewrites state word `+0x270`; retail converts pvar byte `+0x0d`
 * to float before comparing it with zero.
 */
void cameraUpdateModeRequestState_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + 0x94);
    unsigned char *state = *(unsigned char **)(cameraCtx + 0x70);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    int selectedModifier;
    int mode5DistanceInstalled = 0;
    int activeMode;
    int requestMode;
    unsigned char *collisionCentre;

    selectedModifier = cameraApplyHighestPriorityModifier_Metropolis(playerIndex);
    activeMode = *(int *)(block + 0x250);

    if (activeMode == 0x7E || activeMode == 0x7A || activeMode == 0x90)
        *(short *)(state + 0x25E) = 1;

    if (*(int *)(block + 0x26C) == 0 || *(int *)(state + 0x174) != 0) {
        float distance = *(float *)(state + 0x170);
        if (distance > 2.0f)
            distance = 2.0f;
        *(float *)(state + 0x164) =
            (g_cameraTargetRateBase - 0.00200000009f) * distance * 0.5f +
            0.00200000009f;
        if (*(int *)(block + 0x26C) == 0)
            *(int *)(state + 0x174) = 15;
        else
            vaFastDecTimeInt_Metropolis((int *)(state + 0x174));
    }

    requestMode = *(int *)(block + 0x254);
    if (requestMode == 30) {
        *(float *)(state + 0x130) = 0.75f;
        cameraSetModeTargetRates_Metropolis(playerIndex, 0.04f, 0.2f);
    }

    if (*(int *)(block + 0x24C) == 13 && *(int *)(block + 0x294) != 0) {
        Vec4 direction; /* W is intentionally not initialized; the callee consumes XYZ. */
        float angle = angleAddWrapPi_Metropolis(
            *(float *)(block + 0x298), 3.14159274f);
        direction.x = vaFastCosf_Metropolis(angle);
        direction.y = vaFastSinf_Metropolis(angle);
        direction.z = 0.0f;
        cameraRequestForwardProjection_Metropolis(
            playerIndex, &direction, 0.209439516f, 0.0f);
        cameraMarkSmoothingRequestDirty_Metropolis(playerIndex);
    }

    requestMode = *(int *)(block + 0x254);
    if (requestMode == 17) {
        *(float *)(state + 0x130) = 0.25f;
        cameraRequestDistanceOffset_Metropolis(playerIndex, 0.5f, 0.003f);
        g_cameraCollisionMaskByPlayer[playerIndex] = 0xB4;
    } else {
        metropolisRecoveredDirectCall_0042f090(playerIndex, 20);
        g_cameraCollisionMaskByPlayer[playerIndex] = 0x94;
    }

    requestMode = *(int *)(block + 0x254);
    if (requestMode == 5 && g_cameraMode5Disable == 0) {
        mode5DistanceInstalled = 1;
        *(float *)(state + 0x130) = 0.25f;
        cameraRequestDistanceOffset_Metropolis(playerIndex, 2.5f, 0.003f);
    }

    requestMode = *(int *)(block + 0x254);
    if (requestMode == 16)
        *(float *)(state + 0x130) = 0.25f;

    if (block[0x27C] != 0 && block[0x283] != 0 &&
        *(int *)(state + 0x260) == 0 && selectedModifier == -1) {
        cameraRequestDistanceSpring_Metropolis(playerIndex, 1, 6.75f, 0.003f);
        if (mode5DistanceInstalled == 0) {
            *(float *)(state + 0x130) = 2.0f;
            cameraRequestDistanceOffset_Metropolis(playerIndex, 2.75f, 0.003f);
        }
    }

    if (*(void (**)(int))(block + 0x400) != 0)
        (*(void (**)(int))(block + 0x400))(playerIndex);

    if (*(void **)(block + 0x144) != 0) {
        if (*(int *)(state + 0x270) < 2) {
            unsigned char objectType = *(unsigned char *)(*(unsigned char **)(block + 0x144) + 0x20);
            if (objectType == 0xFE || objectType == 0xFD) {
                *(void **)(block + 0x144) = 0;
            } else {
                unsigned char *input = *(unsigned char **)(block + 0x284);
                int timer;

                if (__builtin_fabsf(*(float *)(input + 0x100)) >= 0.3f ||
                    __builtin_fabsf(*(float *)(input + 0x104)) >= 0.3f)
                    *(int *)(block + 0x148) = 640;

                timer = *(int *)(block + 0x148);
                if (timer < 401) {
                    ++timer;
                    *(int *)(block + 0x148) = timer;
                    if (timer > 400) {
                        timer = 400;
                        *(int *)(block + 0x148) = timer;
                    }
                    metropolisRecoveredDirectCall_0042f458(
                        playerIndex,
                        (const Vec4 *)(*(unsigned char **)(block + 0x144) + 0x10),
                        ((float)timer / 400.0f) * 1.57079637f, 0.0f);
                    cameraMarkSmoothingRequestDirty_Metropolis(playerIndex);
                    cameraSetModeBlendRates_Metropolis(playerIndex, 0.03f, 0.2f);
                } else {
                    vaFastDecTimeInt_Metropolis((int *)(block + 0x148));
                    if (*(int *)(block + 0x148) < 401)
                        *(int *)(block + 0x148) = 0;
                }
            }
        }
    }

    activeMode = *(int *)(block + 0x250);
    if (activeMode == 0x83) {
        cameraMarkSmoothingRequestDirty_Metropolis(playerIndex);
        cameraSetModeBlendRates_Metropolis(playerIndex, 1.0f, 1.0f);
        cameraSetModeTargetRates_Metropolis(playerIndex, 0.06f, 0.2f);
        cameraRequestCollisionDistanceReset_Metropolis(playerIndex);
    }

    activeMode = *(int *)(block + 0x250);
    if (activeMode == 0x7D) {
        cameraSetModeBlendRates_Metropolis(playerIndex, 0.04f, 0.2f);
        cameraRequestForwardProjection_Metropolis(
            playerIndex, (const Vec4 *)(*(unsigned char **)(block + 0x240) + 0xC0),
            0.785398185f, 0.0174532924f);
        cameraRequestDistanceSpring_Metropolis(playerIndex, 0, 3.0f, 0.003f);
        cameraSetDistanceClampVector_Metropolis(
            playerIndex, -1.0f, -1.0f, 0.180000007f);
        cameraRequestCollisionDistanceReset_Metropolis(playerIndex);
    }

    activeMode = *(int *)(block + 0x250);
    if (*(int *)(state + 0x270) < 2 && activeMode != 0x83 && activeMode != 0x7D &&
        (*(short *)(block + 0x276) != 0 ||
         ((activeMode == 0x80 || activeMode == 0x84) &&
          (*(unsigned int *)(*(unsigned char **)(block + 0x284) + 0x1A0) & 3) != 0))) {
        cameraSetFollowModeShort_Metropolis(playerIndex, 0);
        collisionCentre = block + 0x190;
        cameraMarkSmoothingRequestDirty_Metropolis(playerIndex);
        cameraSetModeBlendRates_Metropolis(playerIndex, 0.04f, 0.2f);
        *(short *)(state + 0x14) = 0;
        *(short *)(state + 0x16) = 0;
        *(short *)(state + 0x12) = 0;
    } else {
        collisionCentre = block + 0x190;
        if (g_cameraRotationActivityEnabled != 0) {
            float deltas[4];
            float sum = 0.0f;
            float activity;
            int i;

            for (i = 0; i < 4; ++i) {
                deltas[i] = angleAbsDelta_Metropolis(
                    *(float *)(block + 0x10C + i * 4),
                    *(float *)(block + 0x110 + i * 4));
                sum += deltas[i];
            }
            activity = sum * 0.25f * 5.0f;
            if (activity > 1.0f)
                activity = 1.0f;
            if (1.0f - activity < 0.3f)
                *(short *)(state + 0x12) = 32;

            if (*(short *)(state + 0x12) == 0) {
                if (*(short *)(state + 0x14) == 0) {
                    *(short *)(state + 0x16) = 0;
                    g_cameraDistanceScaleByPlayer[playerIndex] = 0.85f;
                } else {
                    vaFastDecTimeShort_Metropolis((short *)(state + 0x14));
                    g_cameraDistanceScaleByPlayer[playerIndex] =
                        ((float)*(short *)(state + 0x14) / 45.0f) * -0.85f + 0.85f;
                    *(short *)(state + 0x16) = 0;
                }
            } else {
                short rise;
                if (vaFastDecTimeShort_Metropolis((short *)(state + 0x12)) != 0)
                    *(short *)(state + 0x14) = 45;
                cameraMarkSmoothingRequestDirty_Metropolis(playerIndex);
                rise = (short)(*(short *)(state + 0x16) + 1);
                *(short *)(state + 0x16) = rise;
                if (rise > 30)
                    *(short *)(state + 0x16) = 30;
                cameraSetModeBlendRates_Metropolis(
                    playerIndex,
                    ((float)*(short *)(state + 0x16) / 30.0f) * 0.0249999985f +
                        0.0149999997f,
                    0.2f);
                g_cameraDistanceScaleByPlayer[playerIndex] = 0.0f;
            }
        }
    }

    *(int *)(state + 0x270) = 0;
    {
        int count = vaCollMobysSphereFix_Metropolis(
            15.0f, (const float *)collisionCentre, 1,
            *(void **)(block + 0x240), 0);
        int i;
        for (i = 0; i < count; ++i) {
            unsigned char *pvar =
                (unsigned char *)mobyGetPVarStateObject_Metropolis(vaCollMobyList_Metropolis[i]);
            if (pvar != 0 && (float)pvar[0x0D] != 0.0f) {
                *(int *)(state + 0x270) = 1;
                break;
            }
        }
    }
}
