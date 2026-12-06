/* Scene-transition shutdown, table selection, and runtime preparation
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct LevelTransitionPairCase {
    short loadedScene;
    short requestedScene;
    int modeIndex;
    int argument0;
    int argument1;
} LevelTransitionPairCase;

typedef struct LevelTransitionModeDescriptor {
    int transitionCode;
    void (*begin)(int, int);
    int state0;
    int state1;
    void (*render)(void);
    int state2;
} LevelTransitionModeDescriptor;

extern unsigned char g_currentCollisionCellPayload_Metropolis[];       /* 0x25b840 */
extern unsigned int g_levelRuntimePackageFlags_Metropolis;             /* 0x25ba10 */
extern unsigned char g_levelBackendBusyByte_Metropolis;                /* 0x2257e7 */
extern int g_levelBackendHandles_Metropolis[6];                        /* 0x1fe230 */
extern int g_levelBackendTransientWord_Metropolis;                     /* 0x2481ec */
extern short g_levelTransitionStateCode_Metropolis;                    /* 0x1fc4e0 */
extern short g_levelTransitionFrame_Metropolis;                        /* 0x1fc4e2 */
extern short g_levelTransitionModeCode_Metropolis;                     /* 0x1fc4ee */
extern int g_levelTransitionStateWord_Metropolis;                      /* 0x1fc4ec */
extern int g_levelTransitionSentinel_Metropolis;                       /* 0x1fc524 */
extern int g_levelLoadedScene_Metropolis;                              /* 0x2459c8 */
extern int g_levelRequestedSceneSnapshot_Metropolis;                   /* 0x2459cc */
extern int g_levelRequestedConfiguration_Metropolis;                   /* 0x2481c0 */
extern int g_gfxFrameConfiguration_Metropolis;                         /* 0x24145c */
extern int g_levelBootstrapStage_Metropolis;                           /* 0x240408 */
extern int g_levelSceneLoadGate_Metropolis;                            /* 0x24040c */
extern int g_levelTransitionGlobalWord_Metropolis;                     /* 0x244000 */
extern LevelTransitionPairCase g_levelTransitionPairCases_Metropolis[17]; /* 0x3b9a28 */
extern LevelTransitionModeDescriptor g_levelTransitionModes_Metropolis[]; /* 0x3b99e0 */
extern void (*g_levelTransitionBeginCallback_Metropolis)(int, int);    /* 0x245994 */
extern int g_levelTransitionModeState0_Metropolis;                     /* 0x245998 */
extern int g_levelTransitionModeState1_Metropolis;                     /* 0x24599c */
extern void (*g_levelTransitionRenderCallback_Metropolis)(void);       /* 0x2459a0 */
extern int g_levelTransitionModeState2_Metropolis;                     /* 0x2459a4 */
extern int g_levelTransitionArgument0_Metropolis;                      /* 0x2459a8 */
extern int g_levelTransitionArgument1_Metropolis;                      /* 0x2459ac */
extern int g_levelReloadState0_Metropolis;                             /* 0x259bd0 */
extern int g_levelReloadState1_Metropolis;                             /* 0x259bd4 */
extern int g_levelReloadState2_Metropolis;                             /* 0x259bd8 */
extern unsigned char g_levelReloadByte_Metropolis;                     /* 0x259ba8 */
extern unsigned char g_levelReloadDisplayByte0_Metropolis;             /* 0x2480e4 */
extern unsigned char g_levelReloadDisplayByte1_Metropolis;             /* 0x2480e5 */
extern unsigned char g_levelReloadDisplayByte2_Metropolis;             /* 0x2480e6 */
extern int g_levelReloadDisplayWord_Metropolis;                        /* 0x2480e8 */
extern int g_levelReloadDisplayFloat0_Metropolis;                      /* 0x2480ec */
extern int g_levelReloadDisplayFloat1_Metropolis;                      /* 0x2480f0 */
extern int g_levelReloadDisplayFloat2_Metropolis;                      /* 0x2480f4 */
extern int g_levelReloadFloat0_Metropolis;                             /* 0x259bac */
extern int g_levelReloadFloat1_Metropolis;                             /* 0x259bb8 */
extern int g_levelReloadFloat2_Metropolis;                             /* 0x259bbc */
extern unsigned char g_levelReloadDescriptor_Metropolis[];             /* 0x2657c0 */
extern unsigned char g_levelTransitionVector_Metropolis[16];           /* 0x24a210 */

extern void memFill32_Metropolis(void *dst, int value, int count);
extern void vaModeRequestChange_Metropolis(
    int mode, int submode, int arg2, int arg3, int arg4);
extern void vaModeApplyPendingChange_Metropolis(void);
extern void func_0x001264e0(int value);
extern void func_0x00194cb8(int mode, int a, int b, int c);
extern void func_0x00194760(void);
extern int func_0x00193680(void);
extern void soundResetRuntimeState_Metropolis(void);
extern void vaStopTrackFunc_Metropolis(void);
extern void func_0x00193c70(void);
extern void func_0x00193c40(void);
extern void levelRenderLoadingSceneFrame_Metropolis(void);
extern void renderSetScreenClearRgb_Metropolis(int red, int green, int blue);
extern void func_0x00195048(int configuration, void *descriptor);
extern void func_0x00195ae8(void);
extern void levelSelectDefaultTransitionCase_Metropolis(void);
extern void metropolisRecoveredDirectCall_004cfee8(void);

/* levelPrepareSceneTransition  221 instructions
 * contract : () -> 1; clears collision state, shuts down modes/audio, selects a scene-pair transition descriptor, resets loading runtime, installs callbacks, and invokes the optional begin callback
 * confidence: high -- hidden mode-request lane, six-handle shutdown, fixed state resets, 17-entry wildcard order, descriptor overrides, exact constants/calls, and unconditional return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : table-selected modeIndex is not range-checked; nonzero backend handles including -1 are shut down; optional callbacks receive unchecked table arguments
 */
unsigned long long levelPrepareSceneTransition_Metropolis(void)
{
    const LevelTransitionPairCase *pair = 0;
    const LevelTransitionModeDescriptor *mode;
    int modeIndex = 2;
    int i;

    memFill32_Metropolis(g_currentCollisionCellPayload_Metropolis, -1, 0x80);
    vaModeRequestChange_Metropolis(6, 2, 0, 0, 0);
    vaModeApplyPendingChange_Metropolis();
    g_levelRuntimePackageFlags_Metropolis |= 0x80000000u;
    func_0x001264e0(0);
    func_0x00194cb8(2, 0, 0, 0);
    func_0x00194760();
    (void)func_0x00193680();
    soundResetRuntimeState_Metropolis();
    vaStopTrackFunc_Metropolis();
    g_levelBackendBusyByte_Metropolis = 1;
    for (i = 0; i < 6; ++i) {
        if (g_levelBackendHandles_Metropolis[i] != 0) {
            func_0x00193c70();
            func_0x00193c40();
            g_levelBackendTransientWord_Metropolis = 0;
            g_levelBackendHandles_Metropolis[i] = 0;
        }
    }

    g_levelTransitionStateCode_Metropolis = 2;
    g_levelTransitionFrame_Metropolis = -1;
    g_levelTransitionSentinel_Metropolis = -1;
    g_levelTransitionStateWord_Metropolis = 0;
    g_levelTransitionModeCode_Metropolis = -1;
    g_levelTransitionGlobalWord_Metropolis = 0;
    g_levelLoadedScene_Metropolis = g_gfxFrameConfiguration_Metropolis;
    g_levelRequestedSceneSnapshot_Metropolis =
        g_levelRequestedConfiguration_Metropolis;

    for (i = 0; i < 17; ++i) {
        const LevelTransitionPairCase *candidate =
            &g_levelTransitionPairCases_Metropolis[i];
        if ((candidate->loadedScene == -1 &&
             candidate->requestedScene == g_levelRequestedConfiguration_Metropolis) ||
            (candidate->loadedScene == g_gfxFrameConfiguration_Metropolis &&
             (candidate->requestedScene == -1 ||
              candidate->requestedScene == g_levelRequestedConfiguration_Metropolis))) {
            pair = candidate;
            break;
        }
    }
    g_levelTransitionArgument0_Metropolis = 0;
    g_levelTransitionArgument1_Metropolis = 0;
    if (pair != 0) {
        modeIndex = pair->modeIndex;
        g_levelTransitionArgument0_Metropolis = pair->argument0;
        g_levelTransitionArgument1_Metropolis = pair->argument1;
    }

    mode = &g_levelTransitionModes_Metropolis[modeIndex];
    g_levelTransitionRenderCallback_Metropolis =
        levelRenderLoadingSceneFrame_Metropolis;
    g_levelTransitionBeginCallback_Metropolis = 0;
    g_levelTransitionModeState0_Metropolis = 0;
    g_levelTransitionModeState1_Metropolis = 0;
    g_levelTransitionModeState2_Metropolis = 0;
    if (mode->begin) g_levelTransitionBeginCallback_Metropolis = mode->begin;
    if (mode->state0) g_levelTransitionModeState0_Metropolis = mode->state0;
    if (mode->state1) g_levelTransitionModeState1_Metropolis = mode->state1;
    if (mode->render) g_levelTransitionRenderCallback_Metropolis = mode->render;
    if (mode->state2) g_levelTransitionModeState2_Metropolis = mode->state2;

    g_levelReloadState2_Metropolis = 0x10;
    g_levelReloadState0_Metropolis = 0;
    g_levelReloadState1_Metropolis = 0;
    g_levelReloadByte_Metropolis = 0;
    g_levelTransitionModeCode_Metropolis = (short)mode->transitionCode;
    g_levelReloadDisplayByte1_Metropolis = 0;
    g_levelReloadDisplayByte2_Metropolis = 0x10;
    g_levelReloadDisplayWord_Metropolis = 0;
    g_levelReloadDisplayFloat1_Metropolis = 0x437F0000;
    g_levelReloadDisplayFloat2_Metropolis = 0x43000000;
    g_levelReloadDisplayByte0_Metropolis = 0;
    g_levelReloadDisplayFloat0_Metropolis = 0x49000000;
    g_levelReloadFloat1_Metropolis = 0x437F0000;
    g_levelReloadFloat2_Metropolis = 0x43000000;
    g_levelReloadFloat0_Metropolis = 0x49000000;
    renderSetScreenClearRgb_Metropolis(0, 0, 0);
    *(unsigned long long *)(g_levelTransitionVector_Metropolis + 0) = 0;
    *(unsigned long long *)(g_levelTransitionVector_Metropolis + 8) = 0;
    *(float *)(g_levelTransitionVector_Metropolis + 8) = -1.0f;
    g_levelRuntimePackageFlags_Metropolis |= 0x80000000u;
    g_gfxFrameConfiguration_Metropolis = g_levelRequestedConfiguration_Metropolis;
    g_levelBootstrapStage_Metropolis = 0;
    g_levelSceneLoadGate_Metropolis = 0;
    func_0x00195048(
        g_levelRequestedConfiguration_Metropolis,
        g_levelReloadDescriptor_Metropolis);
    func_0x00195ae8();
    levelSelectDefaultTransitionCase_Metropolis();
    metropolisRecoveredDirectCall_004cfee8();
    if (g_levelTransitionBeginCallback_Metropolis)
        g_levelTransitionBeginCallback_Metropolis(
            g_levelTransitionArgument0_Metropolis,
            g_levelTransitionArgument1_Metropolis);
    return 1;
}
