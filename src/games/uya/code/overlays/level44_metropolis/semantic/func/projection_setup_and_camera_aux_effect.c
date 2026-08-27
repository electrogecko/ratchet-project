/* Unnamed projection setup and per-camera auxiliary-effect helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern float g_projectionRuntime228; /* 0x259ba8 */
extern float g_projectionRuntime22c; /* 0x259bac */
extern float g_projectionRuntime238; /* 0x259bb8 */
extern float g_projectionRuntime23c; /* 0x259bbc */
extern int g_projectionRuntimeRed;   /* 0x259bd0 */
extern int g_projectionRuntimeGreen; /* 0x259bd4 */
extern int g_projectionRuntimeBlue;  /* 0x259bd8 */
extern void renderRefreshProjectionScalars_Metropolis(void);          /* 0x448e00 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern void *effectOClass03efCreate_Metropolis(
    const Vec4 *position, int playerIndex);                            /* 0x3be2d8 */
extern void vaMobyDeleteFunc_Metropolis(void *moby);                   /* 0x46a7b0 */

/* func_003EE808  30 instructions
 * contract : (effect state, projection scale) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : field +0x48/+0x4c roles are inferred from the caller and fade reader
 *
 * ## THE SCALE IS ROUNDED TWICE BEFORE IT REACHES THE GLOBAL
 *
 * Retail evaluates `(scale*1024)*0.4`, not `scale*409.6`, and publishes the
 * projection globals in a non-address order. Green is written in the refresh
 * call's delay slot, so every channel is visible when the callee begins.
 */
void func_003EE808(unsigned char *effectState, float projectionScale)
{
    float scaled = projectionScale * 1024.0f;

    *(int *)(effectState + 0x4C) = 30;
    scaled = scaled * 0.4f;
    *(float *)(effectState + 0x48) = projectionScale;
    g_projectionRuntimeBlue = 255;
    g_projectionRuntime238 = 255.0f;
    g_projectionRuntime22c = scaled;
    g_projectionRuntime23c = 100.0f;
    g_projectionRuntime228 = 0.0f;
    g_projectionRuntimeRed = 255;
    g_projectionRuntimeGreen = 255;
    renderRefreshProjectionScalars_Metropolis();
}

/* func_0043A3B0  30 instructions
 * contract : (view index, camera context) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : view index and camera-context pointer are unchecked
 *
 * ## CAMERA ENABLE STATE OWNS THE AUXILIARY EFFECT'S LIFETIME
 *
 * A zero short +0x86 lazily creates one effect at camera-block +0x124 using
 * that block's leading vector. A nonzero short deletes any existing effect and
 * clears the slot only after the delete call returns.
 */
void func_0043A3B0(int viewIndex, unsigned char *cameraCtx)
{
    unsigned char *block = g_playerCameraBlocks + viewIndex * 0x460;
    void **effectSlot = (void **)(block + 0x124);

    if (*(short *)(cameraCtx + 0x86) == 0) {
        if (*effectSlot == 0)
            *effectSlot = effectOClass03efCreate_Metropolis(
                (const Vec4 *)block, viewIndex);
    } else if (*effectSlot != 0) {
        vaMobyDeleteFunc_Metropolis(*effectSlot);
        *effectSlot = 0;
    }
}
