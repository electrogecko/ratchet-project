/* Mode-offset smoothing and the per-player vertical obstruction probe
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern int vaFastDecTimeShort_Metropolis(short *timer); /* 0x451ba8 */
extern int cameraResolveModeOffset_Metropolis(
    void *cameraCtx, const Vec4 *base, Vec4 *outOffset, unsigned char mode); /* 0x42bb20 */
extern void cameraEaseVector3_Metropolis(
    void *cameraCtx, Vec4 *current, const Vec4 *target,
    float rate, float damping, float maxSpeed); /* 0x42ba60 */
extern int vaCollLineFix_Metropolis(
    const Vec4 *from, const Vec4 *to, int testId, int ignoredMoby, int flags); /* 0x441b10 */
extern unsigned int vaCollHotspot_Metropolis(void); /* 0x445df8 */
extern float mobyProjectGroundAlignedVector_Metropolis(
    const Vec4 *point, void *outHit); /* 0x476958 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern int g_cameraGlobalDisable;            /* 0x2412a8 */
extern Vec4 g_collisionHitPosition;          /* 0x25ba20 */

/* cameraUpdateModeOffset  74 instructions
 * contract : ($4=void *cameraCtx, $5=const Vec4 *base) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : descriptive names for the mode bytes and probe flag are inferred
 *
 * ## THE TIMER CONTROLS BOTH RATE AND DAMPING
 *
 * Retail decrements state short `+0x146` first. Whenever the timer helper reports anything
 * other than its ordinary still-running result -- including an already-zero timer -- current
 * mode byte `+0x144` is copied to previous byte `+0x145`. The post-decrement short multiplied
 * by float `+0x148` supplies one shared schedule value.
 *
 * Modes 1, 3, 5, 6, and 7 use `rate=0.06-schedule*0.05` and
 * `damping=0.4-schedule*0.2`; all other modes use 0.01 and 0.2. The resolved target is eased
 * into state vector `+0x110` with a zero maximum speed. Ghidra dropped the target pointer and
 * the independent damping/maximum float lanes from the easing call.
 */
void cameraUpdateModeOffset_Metropolis(void *cameraCtxPtr, const Vec4 *base)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *state = *(unsigned char **)(cameraCtx + 0x70);
    Vec4 target;
    float schedule;
    float rate;
    float damping;

    if (vaFastDecTimeShort_Metropolis((short *)(state + 0x146)) != 0)
        state[0x145] = state[0x144];

    schedule = (float)*(short *)(state + 0x146) * *(float *)(state + 0x148);
    cameraResolveModeOffset_Metropolis(cameraCtxPtr, base, &target, state[0x144]);

    if (state[0x144] == 1 || state[0x144] == 3 || state[0x144] == 5 ||
        state[0x144] == 6 || state[0x144] == 7) {
        rate = schedule * -0.05f + 0.06f;
        damping = schedule * -0.2f + 0.4f;
    } else {
        rate = 0.01f;
        damping = 0.2f;
    }

    cameraEaseVector3_Metropolis(
        cameraCtxPtr, (Vec4 *)(state + 0x110), &target, rate, damping, 0.0f);
}

/* cameraUpdateObstructionProbe  87 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x450`'s downstream meaning is unknown; it is treated as a Boolean flag here
 *
 * ## MOST FAILED PROBES PRESERVE THE OLD FLAG
 *
 * Active-context mode six or a nonzero global disable clears player-block word `+0x450`.
 * Otherwise retail casts a vertical line from player position Z+0.75 to Z-0.75 with test id
 * 0x12. A clear line returns without changing the old flag. After a hit, every nonzero hotspot
 * result advances the start to 0.01 below the collision point and tries again, at most six total
 * casts; exhausting all six also leaves the old flag unchanged.
 *
 * Only hotspot zero resolves a new value: `+0x450` becomes one when the collision point's
 * ground-aligned Z plus 0.04 is strictly above player-block float `+0x08`, otherwise zero.
 * The active-context pointer and collision globals are trusted without null checks.
 */
void cameraUpdateObstructionProbe_Metropolis(int playerIndex)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *activeContext = *(unsigned char **)(block + 0x50);
    Vec4 from;
    Vec4 to;
    int attempt;

    if (*(short *)(activeContext + 0x86) == 6 || g_cameraGlobalDisable != 0) {
        *(int *)(block + 0x450) = 0;
        return;
    }

    from = *(Vec4 *)(block + 0x00);
    to = from;
    from.z += 0.75f;
    to.z -= 0.75f;

    for (attempt = 0; attempt < 6; ++attempt) {
        float groundZ;

        if (vaCollLineFix_Metropolis(&from, &to, 0x12, 0, 0) == 0)
            return;
        if (vaCollHotspot_Metropolis() != 0) {
            from = g_collisionHitPosition;
            from.z -= 0.01f;
            continue;
        }

        groundZ = mobyProjectGroundAlignedVector_Metropolis(&g_collisionHitPosition, 0);
        *(int *)(block + 0x450) = (*(float *)(block + 0x08) < groundZ + 0.04f);
        return;
    }
}
