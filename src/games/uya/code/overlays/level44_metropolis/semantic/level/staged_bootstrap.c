/* Staged transition-package bootstrap state machine
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_levelBootstrapStage_Metropolis;                           /* 0x240408 */
extern int g_levelSceneLoadGate_Metropolis;                            /* 0x24040c */
extern unsigned char *g_levelTransitionPackage_Metropolis;             /* 0x240410 */
extern unsigned char *g_levelTransitionPackageUpper_Metropolis;        /* 0x240414 */
extern int g_levelBootstrapBusyFrames_Metropolis;                      /* 0x2405a8 */
extern int g_levelBootstrapRecoveryState_Metropolis;                   /* 0x2405ac */
extern int g_levelBootstrapAsyncState_Metropolis;                      /* 0x241264 */
extern unsigned char *g_levelRuntimeTop_Metropolis;                    /* 0x25b9ac */
extern unsigned int g_levelArchiveBase_Metropolis;                     /* 0x1f8524 */
extern unsigned int g_levelPrimaryArchiveOffset_Metropolis;            /* 0x1f8530 */
extern int g_levelPrimarySectorCount_Metropolis;                       /* 0x1f8534 */
extern unsigned int g_levelSecondaryArchiveOffset_Metropolis;          /* 0x1f8540 */
extern int g_levelSecondarySectorCount_Metropolis;                     /* 0x1f8544 */
extern int g_trackGlobalHeaderHandle_Metropolis;                       /* 0x1fe230 */
extern int g_trackAuxBankHandle_Metropolis;                            /* 0x1fe234 */

extern void func_0x00194760(void);
extern int func_0x00193680(void);
extern int func_0x00194b28(int mode);
extern void func_0x00194be8(void);
extern int func_0x00139048(void);
extern void assetRunImmediateTransferPump_Metropolis(
    void *destination, const void *source, int sectorCount);
extern void soundInitBackend_Metropolis(void);
extern void trackLoadGlobalHeader_Metropolis(void);
extern void trackLoadAuxBank_Metropolis(int bank);
extern void func_0x00193c40(void);

static unsigned int levelBootstrapRoundSectors(int sectorCount)
{
    return ((unsigned int)sectorCount * 0x800u + 0xFFFu) & ~0xFFFu;
}

/* levelLoadAdvanceStagedBootstrap  142 instructions
 * contract : () -> bool; services transfer state, performs timeout recovery, loads two package spans, then advances sound/track initialization until the auxiliary bank is ready
 * confidence: high -- service order, 721-frame timeout threshold, rollback rule, six-state dispatch, aligned downward layout, source offsets, handle polls, and sole true return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : stage rollback can make a stage below three negative; sector arithmetic wraps unsigned; no transfer or backend error is surfaced
 */
int levelLoadAdvanceStagedBootstrap_Metropolis(void)
{
    func_0x00194760();
    (void)func_0x00193680();

    if (func_0x00194b28(1) != 0) {
        ++g_levelBootstrapBusyFrames_Metropolis;
        if (g_levelBootstrapAsyncState_Metropolis == 1 &&
            g_levelBootstrapBusyFrames_Metropolis > 720) {
            g_levelBootstrapRecoveryState_Metropolis =
                g_levelBootstrapAsyncState_Metropolis;
            g_levelBootstrapAsyncState_Metropolis = 0;
            if (g_levelBootstrapStage_Metropolis < 3)
                --g_levelBootstrapStage_Metropolis;
            func_0x00194be8();
        }
        return 0;
    }

    if (func_0x00139048() != 0 &&
        g_levelBootstrapRecoveryState_Metropolis == 0) {
        g_levelBootstrapRecoveryState_Metropolis = 1;
        g_levelBootstrapAsyncState_Metropolis = 0;
        if (g_levelBootstrapStage_Metropolis < 3)
            --g_levelBootstrapStage_Metropolis;
    }

    switch ((unsigned int)g_levelBootstrapStage_Metropolis) {
    case 0: {
        unsigned int upperBytes =
            levelBootstrapRoundSectors(g_levelSecondarySectorCount_Metropolis);
        unsigned int lowerBytes =
            levelBootstrapRoundSectors(g_levelPrimarySectorCount_Metropolis);
        g_levelTransitionPackageUpper_Metropolis =
            g_levelRuntimeTop_Metropolis - upperBytes;
        g_levelTransitionPackage_Metropolis =
            g_levelTransitionPackageUpper_Metropolis - lowerBytes;
        assetRunImmediateTransferPump_Metropolis(
            g_levelTransitionPackage_Metropolis,
            (const void *)(g_levelArchiveBase_Metropolis +
                           g_levelPrimaryArchiveOffset_Metropolis),
            g_levelPrimarySectorCount_Metropolis);
        ++g_levelBootstrapStage_Metropolis;
        return 0;
    }
    case 1:
        assetRunImmediateTransferPump_Metropolis(
            g_levelTransitionPackageUpper_Metropolis,
            (const void *)(g_levelArchiveBase_Metropolis +
                           g_levelSecondaryArchiveOffset_Metropolis),
            g_levelSecondarySectorCount_Metropolis);
        ++g_levelBootstrapStage_Metropolis;
        return 0;
    case 2:
        if (g_levelSceneLoadGate_Metropolis != 0)
            return 0;
        soundInitBackend_Metropolis();
        trackLoadGlobalHeader_Metropolis();
        ++g_levelBootstrapStage_Metropolis;
        return 0;
    case 3:
        (void)func_0x00193680();
        if (g_trackGlobalHeaderHandle_Metropolis == -1)
            return 0;
        ++g_levelBootstrapStage_Metropolis;
        return 0;
    case 4:
        trackLoadAuxBank_Metropolis(0);
        ++g_levelBootstrapStage_Metropolis;
        return 0;
    case 5:
        (void)func_0x00193680();
        if (g_trackAuxBankHandle_Metropolis == -1)
            return 0;
        func_0x00193c40();
        return 1;
    default:
        return 0;
    }
}
