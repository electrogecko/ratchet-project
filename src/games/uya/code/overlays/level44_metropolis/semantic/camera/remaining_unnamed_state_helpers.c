/* Remaining unnamed camera-state helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_playerCameraBlocks[];                           /* 0x24a040, 0x460 stride */
extern unsigned char *g_cameraModeMetadataRoot;                        /* 0x247ed0 */
extern int g_cameraGlobalDisable;                                      /* 0x2412a8 */
extern int g_modeOverlayCurrentStreamState_Metropolis;                 /* 0x242a90 */
extern int g_splitScreenLast;                                          /* 0x242a94 */
extern int g_cameraLocalPlayerCount_Metropolis;                        /* %gp_rel +0x84 */
extern float g_cameraTransitionRateA_Metropolis;                       /* %gp_rel -0x300 */
extern float g_cameraTransitionRateB_Metropolis;                       /* %gp_rel -0x2fc */
extern float g_primaryFadeScalars[];                                   /* 0x248050 */

static unsigned char *funcCameraBlock(unsigned char *cameraCtx)
{
    return g_playerCameraBlocks + *(int *)(cameraCtx + 0x94) * 0x460;
}

/* func_004314D0  47 instructions
 * contract : (cameraCtx) -> void; initialize or advance the per-player scripted-transition state and its spring rates
 * confidence: high -- terminal state exclusions, short transition latch, byte clear, constants, offsets, and context state are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_004314D0(unsigned char *cameraCtx)
{
    unsigned char *block = funcCameraBlock(cameraCtx);
    int mode = *(int *)(block + 0x24C);

    if (mode == 0x51 || mode == 4)
        return;
    if (*(short *)(block + 0x2A0) != 0) {
        *(short *)(block + 0x2A0) = 0;
        *(short *)(cameraCtx + 0x7E) = 4;
        return;
    }

    block[0x2A3] = 0;
    *(short *)(cameraCtx + 0x7E) = 2;
    *(float *)(block + 0x2C8) = 0.018f;
    *(float *)(block + 0x2B8) = 0.018f;
    *(float *)(block + 0x2CC) = 0.25f;
    *(float *)(block + 0x2BC) = 0.25f;
    *(float *)(block + 0x2C0) = 0.5f;
}

/* func_00432DE8  20 instructions
 * contract : (cameraCtx) -> void; reset context state when its selected mode mismatches and the camera is not in mode six
 * confidence: high -- indexed mode record, comparisons, byte clear, and state three are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00432DE8(unsigned char *cameraCtx)
{
    unsigned char *record = funcCameraBlock(cameraCtx) + 0x150;

    if (*(int *)(record + 0xFC) != *(short *)(cameraCtx + 0x86) &&
        *(int *)(record + 0x100) != 6) {
        cameraCtx[0x7D] = 0;
        *(short *)(cameraCtx + 0x7E) = 3;
    }
}

/* func_004346C0  25 instructions
 * contract : (cameraCtx,request) -> bool; approve an idle mode-32 request while global camera control is enabled
 * confidence: high -- all gates, local-player comparison, conditional latch store, and boolean return are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
int func_004346C0(unsigned char *cameraCtx, unsigned char *request)
{
    unsigned char *block = funcCameraBlock(cameraCtx);
    unsigned char *record = block + 0x150;

    if (g_cameraGlobalDisable != 0 || *(int *)(record + 0xFC) != 0x20 ||
        *(short *)(request + 0x86) != 0)
        return 0;
    if (g_cameraLocalPlayerCount_Metropolis < 2)
        *(int *)(block + 0x458) = 1;
    return 1;
}

/* func_00434770  54 instructions
 * contract : (cameraCtx) -> void; select the next scripted-transition context state and refresh both transition rates
 * confidence: high -- match/global gates, terminal modes, subtype 28 branch, latch stores, float sources, and state values are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00434770(unsigned char *cameraCtx)
{
    unsigned char *block = funcCameraBlock(cameraCtx);
    unsigned char *record = block + 0x150;
    int mode = *(int *)(record + 0xFC);

    if (mode == *(short *)(cameraCtx + 0x86) && g_cameraGlobalDisable == 0 &&
        (g_modeOverlayCurrentStreamState_Metropolis == 0 ||
         g_modeOverlayCurrentStreamState_Metropolis == -2))
        return;

    if (mode == 4 || mode == 0x51) {
        *(int *)(block + 0x458) = 2;
        *(short *)(cameraCtx + 0x7E) = 1;
        return;
    }

    block[0x2A3] = 0;
    *(short *)(cameraCtx + 0x7E) =
        *(int *)(record + 0x104) == 0x1C ? 3 : 2;
    *(float *)(block + 0x2C8) = g_cameraTransitionRateB_Metropolis;
    *(float *)(block + 0x2B8) = g_cameraTransitionRateA_Metropolis;
}

/* func_00434A28  47 instructions
 * contract : (cameraCtx) -> signed status; tick and publish a clamped mode countdown for nonpositive player indexes
 * confidence: high -- branch-likely player gate, metadata lookup, countdown clamp/decrement, global bypass, and return mapping are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * risks    : signed context mode indexes the metadata table without bounds checks
 */
int func_00434A28(unsigned char *cameraCtx)
{
    int playerIndex = *(int *)(cameraCtx + 0x94);
    int modeIndex;
    unsigned char *metadata;

    if (playerIndex > 0)
        return -1;
    modeIndex = *(short *)(cameraCtx + 0x84);
    metadata = *(unsigned char **)(g_cameraModeMetadataRoot + modeIndex * 0x20 + 0x1C);
    if (g_splitScreenLast == 0) {
        short countdown = *(short *)(metadata + 0x44);
        if (countdown > 0) {
            float scalar = (float)countdown / 30.0f;
            if (scalar > 1.0f) scalar = 1.0f;
            if (scalar < 0.0f) scalar = 0.0f;
            g_primaryFadeScalars[0] = scalar;
            *(unsigned short *)(metadata + 0x44) =
                *(unsigned short *)(metadata + 0x44) - 1;
        }
    }
    return g_cameraGlobalDisable == 0 ? -1 : 1;
}
