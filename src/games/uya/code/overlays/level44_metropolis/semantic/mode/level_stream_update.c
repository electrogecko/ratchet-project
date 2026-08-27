/* Central synchronous level-stream update transaction (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct ModeLevelStreamRecord {
    unsigned int metadataOffset;
    int field4;
    unsigned int dataOffset;
    int dataSize;
} ModeLevelStreamRecord;

typedef struct ModeLevelStreamQueue {
    int displayState;                    /* +0x00 */
    unsigned char pad04[0x5C];
    int busy;                            /* +0x60 */
    unsigned char transactionFlag;       /* +0x64 */
} ModeLevelStreamQueue;

extern unsigned char *g_levelStreamDataBase_Metropolis;                 /* 0x1f0b84 */
extern ModeLevelStreamRecord g_levelStreamRecords_Metropolis[];         /* 0x1f0b88 */
extern unsigned char g_renderWideLayoutEnabled_Metropolis;              /* 0x1a5a3d */
extern int g_modeOverlayCallbackType_Metropolis;                        /* 0x1a46bc */
extern int g_modeOverlayCallbackResult_Metropolis;                      /* 0x1a46c4 */
extern unsigned int g_gfxPagingState_Metropolis;                        /* 0x240470 */
extern unsigned int g_gfxPagingStateSource_Metropolis;                  /* 0x240474 */
extern int g_modeReloadOverlayRequested_Metropolis;                     /* 0x2405e8 */
extern unsigned char g_modeLevelStreamLocaleByte_Metropolis;            /* 0x241264 */
extern unsigned char *g_modeLevelStreamSource_Metropolis;               /* 0x249130 */
extern int g_modeLevelStreamSize_Metropolis;                            /* 0x249134 */
extern ModeLevelStreamRecord *g_modeLevelStreamRecord_Metropolis;       /* 0x249138 */
extern int g_modeLevelStreamLanguagePath_Metropolis;                    /* 0x24913c */
extern int g_modeLevelStreamSpecialIndex_Metropolis;                    /* 0x249140 */
extern unsigned int g_gfxFrameDmaBufferSize_Metropolis;                 /* 0x249158 */
extern unsigned char *g_renderTimedMessageTable_Metropolis;             /* 0x2591cc */
extern int g_renderTimedMessageFrame_Metropolis;                        /* 0x2591b4 */
extern unsigned long long g_modeLevelStreamPostState_Metropolis;        /* 0x25a0a0 */
extern ModeLevelStreamQueue g_modeLevelStreamQueue_Metropolis;          /* 0x25b7c0 */
extern unsigned int *g_gfxInitialFrameDmaBase0_Metropolis;              /* 0x25b94c */
extern unsigned char *g_gfxTerrainInstanceSourceBase_Metropolis;        /* 0x25b954 */

extern void levelStreamQueueFlushAndInit_Metropolis(ModeLevelStreamQueue *queue);
extern int vaModePopStackedChange_Metropolis(int argA, int argB);
extern void gfxWaitFrameDmaMask_Metropolis(int mask);
extern void fontRefreshGsTextureCache_Metropolis(void);
extern void gfxFlushFrameDmaBuffer_Metropolis(void);
extern int func_0x001264e0(int mode);
extern void soundResetRuntimeState_Metropolis(void);
extern void vaStopTrackFunc_Metropolis(void);
extern void func_0x00194b28(int mode);
extern void uiMenuUpdateTransitionState_Metropolis(void);
extern void func_0x00194a60(
    const void *source, int bytes, void *destination, const unsigned char *header);
extern void levelSetupStreamingCopyBuffers_Metropolis(
    void *buffer0, int buffer0Bytes, void *buffer1, int buffer1Bytes);
extern int levelRunStreamCopyTransaction_Metropolis(
    const void *source, int bytes, void *progressCallback,
    int languagePath, int specialIndex);
extern void levelStreamQueuePop_Metropolis(
    ModeLevelStreamQueue *queue, int *levelIndex, int *kind);
extern int levelStreamNormalizeLevelIndex_Metropolis(int levelIndex);
extern void func_0x0013a9d8(void *callback);
extern void func_0x001331a0(int a, int b);
extern void gfxClearTerrainRenderBuckets_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern int vaModeRequestChange_Metropolis(
    int mode, int push, int argA, int argB, unsigned char *ackFlag);

/* modeUpdateLevelStream  272 instructions
 * contract : () -> status; synchronously drains queued stream transactions, restores render state, and pops or replaces the active mode
 * confidence: high -- all loop states, queue outputs, five-lane transaction/request calls, buffer geometry, duplicate stores, and raw return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the UI completion wait is an unbounded busy loop; queue/record indices and all stream pointers are trusted
 *
 * ## THE TRANSACTION AND FINAL MODE REQUEST EACH HAVE A FIFTH ARGUMENT
 *
 * `levelRunStreamCopyTransaction` receives the special-index flag from 0x249140 in `$t0`.
 * The final mode-two request also passes a null acknowledge pointer in `$t0`. Ghidra omitted both.
 * The function returns the raw result of that final request/pop operation; its sole caller ignores it.
 *
 * ## RESULT ONE CAN STORE THE SAME BYTE TWICE
 *
 * A transaction result of one writes queue byte +0x64. The following independent nonzero-result
 * test writes it again when reload bit 0x40 is clear, then flushes the queue. Both stores are kept:
 * they are separate retail branches, not one combined condition.
 *
 * ## THE DISPLAY-STATE CYCLE SYNTHESIZES THREE STREAM INDICES
 *
 * Nonzero queue display state advances through states 1..3, with wide layout contributing one to
 * the wrap comparison. State two selects normalized index 31 (normal layout) or 29 (wide), state
 * three selects 30, and state one selects zero. Queue kind zero selects its supplied index; kind
 * one terminates the loop and later requests mode two with that supplied value.
 */
int modeUpdateLevelStream_Metropolis(void)
{
    unsigned char *buffer1;
    unsigned char header[3];
    int poppedLevel = 0;
    int poppedKind = -1;
    int streamResult;
    int done = 0;

    if (g_modeLevelStreamSize_Metropolis == 0) {
        levelStreamQueueFlushAndInit_Metropolis(&g_modeLevelStreamQueue_Metropolis);
        return vaModePopStackedChange_Metropolis(0, 0);
    }

    buffer1 = g_gfxTerrainInstanceSourceBase_Metropolis + 0xF8000;
    gfxWaitFrameDmaMask_Metropolis(1);
    g_gfxPagingState_Metropolis = g_gfxPagingStateSource_Metropolis;
    fontRefreshGsTextureCache_Metropolis();
    gfxFlushFrameDmaBuffer_Metropolis();
    gfxWaitFrameDmaMask_Metropolis(1);
    func_0x001264e0(0);
    soundResetRuntimeState_Metropolis();
    vaStopTrackFunc_Metropolis();
    func_0x00194b28(0);

    while (g_modeOverlayCallbackType_Metropolis >= 3 ||
           g_modeOverlayCallbackResult_Metropolis >= 0)
        uiMenuUpdateTransitionState_Metropolis();

    do {
        if (g_modeLevelStreamRecord_Metropolis == 0 ||
            g_modeLevelStreamRecord_Metropolis->metadataOffset == 0) {
            g_renderTimedMessageTable_Metropolis = 0;
        } else {
            header[0] = 100;
            header[1] = g_modeLevelStreamLocaleByte_Metropolis;
            header[2] = 0;
            func_0x00194b28(0);
            func_0x00194a60(
                g_levelStreamDataBase_Metropolis +
                    g_modeLevelStreamRecord_Metropolis->metadataOffset,
                0x10, buffer1, header);
            func_0x00194b28(0);
            g_renderTimedMessageTable_Metropolis = buffer1;
        }

        g_renderTimedMessageFrame_Metropolis = 0;
        levelSetupStreamingCopyBuffers_Metropolis(
            g_gfxInitialFrameDmaBase0_Metropolis,
            (int)(g_gfxFrameDmaBufferSize_Metropolis << 1),
            g_gfxTerrainInstanceSourceBase_Metropolis, 0xF8000);
        streamResult = levelRunStreamCopyTransaction_Metropolis(
            g_modeLevelStreamSource_Metropolis,
            g_modeLevelStreamSize_Metropolis,
            (void *)0x004BFB60,
            g_modeLevelStreamLanguagePath_Metropolis,
            g_modeLevelStreamSpecialIndex_Metropolis);

        if (streamResult == 1)
            g_modeLevelStreamQueue_Metropolis.transactionFlag = 1;
        if (streamResult != 0 &&
            (g_modeReloadOverlayRequested_Metropolis & 0x40) == 0) {
            g_modeLevelStreamQueue_Metropolis.transactionFlag = 1;
            levelStreamQueueFlushAndInit_Metropolis(
                &g_modeLevelStreamQueue_Metropolis);
        }

        if (g_modeLevelStreamQueue_Metropolis.displayState == 0) {
            if (g_modeLevelStreamQueue_Metropolis.busy == 0) {
                done = 1;
            } else {
                levelStreamQueuePop_Metropolis(
                    &g_modeLevelStreamQueue_Metropolis,
                    &poppedLevel, &poppedKind);
                if (poppedKind == 0) {
                    int normalized;
                    ModeLevelStreamRecord *record;
                    g_modeLevelStreamSpecialIndex_Metropolis = poppedLevel == 0x1F;
                    normalized = levelStreamNormalizeLevelIndex_Metropolis(poppedLevel);
                    record = &g_levelStreamRecords_Metropolis[normalized];
                    g_modeLevelStreamRecord_Metropolis = record;
                    g_modeLevelStreamSize_Metropolis = record->dataSize;
                    g_modeLevelStreamSource_Metropolis =
                        g_levelStreamDataBase_Metropolis + record->dataOffset;
                } else if (poppedKind == 1) {
                    done = 1;
                }
            }
        } else {
            int requestedIndex;
            int normalized;
            ModeLevelStreamRecord *record;

            ++g_modeLevelStreamQueue_Metropolis.displayState;
            if (g_modeLevelStreamQueue_Metropolis.displayState +
                g_renderWideLayoutEnabled_Metropolis >= 4)
                g_modeLevelStreamQueue_Metropolis.displayState = 1;

            if (g_modeLevelStreamQueue_Metropolis.displayState == 2) {
                g_modeReloadOverlayRequested_Metropolis = 0;
                if (g_renderWideLayoutEnabled_Metropolis == 0) {
                    g_modeLevelStreamSpecialIndex_Metropolis = 1;
                    requestedIndex = 0x1F;
                } else {
                    g_modeLevelStreamSpecialIndex_Metropolis = 0;
                    requestedIndex = 0x1D;
                }
            } else if (g_modeLevelStreamQueue_Metropolis.displayState == 3) {
                g_modeLevelStreamSpecialIndex_Metropolis = 1;
                requestedIndex = 0x1E;
                g_modeReloadOverlayRequested_Metropolis = 0;
            } else {
                g_modeLevelStreamSpecialIndex_Metropolis = 0;
                requestedIndex = 0;
                g_modeReloadOverlayRequested_Metropolis = 1;
            }

            normalized = levelStreamNormalizeLevelIndex_Metropolis(requestedIndex);
            record = &g_levelStreamRecords_Metropolis[normalized];
            g_modeLevelStreamRecord_Metropolis = record;
            g_modeLevelStreamSize_Metropolis = record->dataSize;
            g_modeLevelStreamSource_Metropolis =
                g_levelStreamDataBase_Metropolis + record->dataOffset;
        }
    } while (!done);

    func_0x00194b28(0);
    func_0x0013a9d8((void *)0x00194F40);
    func_0x001331a0(0, 0);
    gfxClearTerrainRenderBuckets_Metropolis();
    g_modeLevelStreamPostState_Metropolis = 0;
    gfxResetFrameDmaDoubleBuffer_Metropolis();

    if (streamResult == 0 && poppedKind == 1)
        return vaModeRequestChange_Metropolis(2, 2, poppedLevel, 0, 0);
    return vaModePopStackedChange_Metropolis(0, 0);
}
