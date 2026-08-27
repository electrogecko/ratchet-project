/* Application and clearing of one-shot camera smoothing requests
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float cameraEaseScalarSpring_Metropolis(
    float *velocity, float current, float target,
    float rate, float damping, float maxSpeed); /* 0x43a1a8 */
extern float springFloatToTarget_Metropolis(
    float *value, float *velocity, float target,
    float damping, float acceleration, float maxSpeed); /* 0x478028 */
extern void cameraSetModeBlendRates_Metropolis(
    int playerIndex, float rate0, float rate1); /* 0x42ef60 */

extern unsigned char g_defaultCameraContexts[];  /* 0x2536d0, 0xb0/player */
extern float g_playerLookRateSnapshots[];        /* 0x242518 */
extern unsigned int g_viewportRawMasks[];        /* 0x247ef8 */
extern float g_defaultModeBlendRate0;             /* 0x247d3c */
extern float g_defaultModeTargetRate0;            /* 0x247d40 */
extern float g_defaultModeBlendRate1;             /* 0x247d44 */
extern unsigned short g_defaultModeShort;         /* 0x247d48 */

/* cameraApplyAndClearSmoothingRequests  174 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : global defaults' descriptive names are inferred; locations and copies are exact
 *
 * ## CLEAR REQUEST FLAGS SELECT LIVE FALLBACK TARGETS, NOT NO-OP PATHS
 *
 * Three scalar springs always run. Flags `+0x1bc/+0x1be/+0x15a` choose requested targets
 * `+0x1c0/+0x1cc/+0x134`; when clear they instead target the paired default-context state at
 * `+0x1ac/+0x1b0/+0x130`. Current values, velocities, and rates remain local. All use damping
 * 0.2 and maximum zero. Ghidra rendered three fake same-value branches and dropped the target,
 * damping, and maximum float lanes.
 *
 * After application, flags and request targets clear. Base distance `+0x1d8` snapshots the
 * default state's `+0x1ac`, not the newly eased local value. A separate spring at `+0x48/+0x50`
 * consumes target `+0x4c` when nonzero, or eases a nonzero current value back to zero; target
 * `+0x4c` is then cleared on every path. The tail reinstalls global mode defaults and collision/
 * distance constants, including the current per-player raw viewport mask at `+0x258`.
 */
void cameraApplyAndClearSmoothingRequests_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *state = *(unsigned char **)(cameraCtx + 0x70);
    int playerIndex = *(int *)(cameraCtx + 0x94);
    unsigned char *defaultContext = g_defaultCameraContexts + playerIndex * 0xB0;
    unsigned char *defaultState = *(unsigned char **)(defaultContext + 0x70);
    float target;

    *(float *)(state + 0x1FC) = 0.0f;
    *(float *)(state + 0x1F4) = g_playerLookRateSnapshots[playerIndex];
    *(float *)(state + 0x200) = 0.0f;
    *(unsigned int *)(state + 0x1F0) = 0;
    *(float *)(state + 0x204) = 0.0f;

    target = (*(short *)(state + 0x1BC) != 0)
        ? *(float *)(state + 0x1C0) : *(float *)(defaultState + 0x1AC);
    *(float *)(state + 0x1AC) = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x1C4), *(float *)(state + 0x1AC), target,
        *(float *)(state + 0x1C8), 0.2f, *(float *)(state + 0x1FC));

    target = (*(short *)(state + 0x1BE) != 0)
        ? *(float *)(state + 0x1CC) : *(float *)(defaultState + 0x1B0);
    *(float *)(state + 0x1B0) = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x1D0), *(float *)(state + 0x1B0), target,
        *(float *)(state + 0x1D4), 0.2f, 0.0f);

    target = (*(short *)(state + 0x15A) != 0)
        ? *(float *)(state + 0x134) : *(float *)(defaultState + 0x130);
    *(float *)(state + 0x130) = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x13C), *(float *)(state + 0x130), target,
        *(float *)(state + 0x138), 0.2f, 0.0f);

    *(short *)(state + 0x1BC) = 0;
    *(short *)(state + 0x1BE) = 0;
    *(float *)(state + 0x1C0) = 0.0f;
    *(float *)(state + 0x1CC) = 0.0f;
    *(float *)(state + 0x1D8) = *(float *)(defaultState + 0x1AC);
    *(short *)(state + 0x15A) = 0;
    *(float *)(state + 0x134) = 0.0f;

    *(short *)(state + 0x10) = 1;
    *(float *)(state + 0x3C) = 0.005f;
    *(float *)(state + 0x40) = 0.2f;
    *(short *)(state + 0x22) = 0;
    if (*(float *)(state + 0x4C) != 0.0f) {
        springFloatToTarget_Metropolis(
            (float *)(state + 0x48), (float *)(state + 0x50),
            *(float *)(state + 0x4C), *(float *)(state + 0x54),
            *(float *)(state + 0x58), 1.0f);
    } else if (*(float *)(state + 0x48) != 0.0f) {
        springFloatToTarget_Metropolis(
            (float *)(state + 0x48), (float *)(state + 0x50),
            0.0f, *(float *)(state + 0x54), *(float *)(state + 0x58), 1.0f);
    }
    *(float *)(state + 0x4C) = 0.0f;

    cameraSetModeBlendRates_Metropolis(
        playerIndex, g_defaultModeBlendRate0, g_defaultModeBlendRate1);
    state[0x159] = 0;
    *(float *)(state + 0x164) = g_defaultModeTargetRate0;
    *(float *)(state + 0x168) = g_defaultModeBlendRate1;
    *(unsigned short *)(state + 0x16C) = g_defaultModeShort;

    *(float *)(state + 0x24C) = 1.0f;
    *(float *)(state + 0x254) = 0.1f;
    *(float *)(state + 0x250) = 8.0f;
    *(short *)(state + 0x25E) = 0;
    *(unsigned int *)(state + 0x258) = g_viewportRawMasks[playerIndex];
    *(float *)(state + 0x26C) = 6.0f;
    *(short *)(state + 0x266) = 0;
}
