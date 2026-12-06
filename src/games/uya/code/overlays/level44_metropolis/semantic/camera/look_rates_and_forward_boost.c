/* Standard-follow look-rate selection and forward-distance boost
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex); /* 0x4dfbe8 */
extern float vecDot3_Metropolis(const float *a, const float *b);    /* 0x451fb0 */
extern void cameraRequestDistanceSpring_Metropolis(
    int playerIndex, int copyToHold, float target, float rate); /* 0x42ed78 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern unsigned char g_missionLookLayoutIds[]; /* 0x1a5a34 */
extern unsigned char g_horizontalLookDirectionTable[]; /* 0x1a5ab0 */
extern unsigned char g_verticalLookDirectionTable[];   /* 0x1a5a50 */
extern float g_playerLookRateSnapshots[]; /* 0x242518 */

/* cameraReadMissionLookRates  112 instructions
 * contract : ($4=void *cameraCtx, $5=float *horizontal, $6=float *vertical) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : mission table meanings are inferred from use; indexing and signs are exact
 *
 * ## ZERO INPUT SELECTS STATE FALLBACKS WITH DIFFERENT SCALING
 *
 * State flags `+0x1f0` independently suppress raw horizontal/vertical input with bits zero/one.
 * The mission index at player `+0x2544` and layout byte at `0x1a5a34+mission` choose two sign
 * table entries. Horizontal starts positive and negates when its entry is zero; vertical starts
 * negative and becomes positive when its entry is zero.
 *
 * A zero horizontal raw result may be replaced directly by state `+0x1fc`. Only a nonzero raw
 * result snapshots `0x242518[player]` to state `+0x1f4`; an override does not. A zero vertical
 * result, including suppression by its flag, becomes state `+0x204 / 0.6981317`. Nonzero raw
 * vertical input returns without that division.
 */
void cameraReadMissionLookRates_Metropolis(
    void *cameraCtxPtr, float *horizontal, float *vertical)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *state = *(unsigned char **)(cameraCtx + 0x70);
    int playerIndex = *(int *)(cameraCtx + 0x94);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *input = *(unsigned char **)(block + 0x284);
    unsigned char *player = vaGetMissionDef_Metropolis(playerIndex);
    int mission = *(int *)(player + 0x2544);
    unsigned int layout = g_missionLookLayoutIds[mission];
    unsigned int tableOffset = (unsigned int)mission * 4 + layout * 0x20;
    unsigned int flags = *(unsigned int *)(state + 0x1F0);
    float raw;

    if ((flags & 1) == 0) {
        raw = *(float *)(input + 0x100);
        if (*(int *)(g_horizontalLookDirectionTable + tableOffset) == 0)
            raw = -raw;
        *horizontal = raw;
    } else {
        *horizontal = 0.0f;
    }

    if (*horizontal == 0.0f) {
        if (*(float *)(state + 0x1FC) != 0.0f)
            *horizontal = *(float *)(state + 0x1FC);
    } else {
        *(float *)(state + 0x1F4) = g_playerLookRateSnapshots[playerIndex];
    }

    flags = *(unsigned int *)(state + 0x1F0);
    if ((flags & 2) == 0) {
        raw = -*(float *)(input + 0x104);
        if (*(int *)(g_verticalLookDirectionTable + tableOffset) == 0)
            raw = -raw;
        *vertical = raw;
        if (*vertical != 0.0f)
            return;
    } else {
        *vertical = 0.0f;
    }

    *vertical = *(float *)(state + 0x204) / 0.6981317f;
}

/* cameraUpdateForwardDistanceBoost  143 instructions
 * contract : ($4=void *cameraCtx, $5=float *outDistanceRate,
 *             $6=float *outBlendRate) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : state short `+0x266` and mode 134 meanings remain structural
 *
 * ## THE ACTIVE PATH HAS ORIENTATION HYSTERESIS AND NO LOWER FACTOR CLAMP
 *
 * With timer `+0x264` clear, boost requires `abs(block+0x104)>0.0001` and the dot of block
 * vector `+0xe0` with context position at most -0.3. While active, exactly-zero input can keep
 * it alive through the separate vector at `*(block+0x240)+0xc0`; otherwise the original pair
 * of tests is repeated. Short `+0x266` always rejects boost.
 *
 * Engagement reloads timer 120, computes `factor=(block+0x104)*14.2857`, and clamps only values
 * above one. Negative factors remain negative. The interpolated base/maximum distance can raise
 * state `+0x268` but never lower it, then a distance spring is requested with hidden rate 0.003.
 * Rejection clears an active timer and restores `+0x268` to base `+0x1d8`. Default distance rate
 * is 0.02, except block mode 134 uses 0.04; blend rate is 0.2.
 */
void cameraUpdateForwardDistanceBoost_Metropolis(
    void *cameraCtxPtr, float *outDistanceRate, float *outBlendRate)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *state = *(unsigned char **)(cameraCtx + 0x70);
    int playerIndex = *(int *)(cameraCtx + 0x94);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    float input = *(float *)(block + 0x104);
    int engage = 0;

    if (*(short *)(state + 0x266) == 0) {
        if (*(short *)(state + 0x264) == 0) {
            if (__builtin_fabsf(input) > 0.0001f &&
                vecDot3_Metropolis((float *)(block + 0xE0), (float *)cameraCtx) <= -0.3f)
                engage = 1;
        } else if (input == 0.0f &&
                   vecDot3_Metropolis(
                       (float *)(*(unsigned char **)(block + 0x240) + 0xC0),
                       (float *)cameraCtx) <= -0.3f) {
            engage = 1;
        } else if (__builtin_fabsf(input) > 0.0001f &&
                   vecDot3_Metropolis(
                       (float *)(block + 0xE0), (float *)cameraCtx) <= -0.3f) {
            engage = 1;
        }
    }

    if (engage) {
        float factor = input * 14.2857f;
        float baseDistance = *(float *)(state + 0x1D8);
        float candidate;

        *(short *)(state + 0x264) = 120;
        if (factor > 1.0f)
            factor = 1.0f;
        candidate = baseDistance +
            (*(float *)(state + 0x26C) - baseDistance) * factor;
        if (*(float *)(state + 0x268) < candidate)
            *(float *)(state + 0x268) = candidate;

        cameraRequestDistanceSpring_Metropolis(
            playerIndex, 0, *(float *)(state + 0x268), 0.003f);
        *outDistanceRate = factor * 0.02f + 0.02f;
        *outBlendRate = factor * 0.10000001f + 0.2f;
        return;
    }

    if (*(short *)(state + 0x264) != 0) {
        *(short *)(state + 0x264) = 0;
        *(float *)(state + 0x268) = *(float *)(state + 0x1D8);
    }
    *outDistanceRate = (*(int *)(block + 0x250) == 134) ? 0.04f : 0.02f;
    *outBlendRate = 0.2f;
}
