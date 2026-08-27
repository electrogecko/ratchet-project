/* Level-stream request, begin, and resume edges (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct ModeLevelStreamRecord {
    int field0;
    int field4;
    unsigned int dataOffset;
    int dataSize;
} ModeLevelStreamRecord;

typedef void (*ModeLevelStreamResumeCallback)(int argument);

extern unsigned char g_levelStreamVisitedBits_Metropolis[];             /* 0x1a4cd0 */
extern unsigned char g_renderLanguageId_Metropolis;                     /* 0x1a5a47 */
extern unsigned char g_levelStreamRuntimeFlags_Metropolis;              /* 0x1fe1e3 */
extern unsigned char *g_levelStreamDataBase_Metropolis;                 /* 0x1f0b84 */
extern ModeLevelStreamRecord g_levelStreamRecords_Metropolis[];         /* 0x1f0b88 */
extern short g_levelMusicTrackId_Metropolis;                            /* 0x225828 */
extern unsigned char *g_modeLevelStreamSource_Metropolis;               /* 0x249130 */
extern int g_modeLevelStreamSize_Metropolis;                            /* 0x249134 */
extern ModeLevelStreamRecord *g_modeLevelStreamRecord_Metropolis;       /* 0x249138 */
extern int g_modeLevelStreamLanguagePath_Metropolis;                    /* 0x24913c */
extern int g_modeLevelStreamSpecialIndex_Metropolis;                    /* 0x249140 */
extern int g_modeLevelStreamSavedTrack_Metropolis;                      /* 0x249144 */
extern int g_streamShowNetworkWaitText_Metropolis;                      /* 0x25b7c0 */
extern int g_modeLevelStreamBusyStatus_Metropolis;                      /* 0x25b820 */
extern int g_modeReloadOverlayRequested_Metropolis;                     /* 0x2405e8 */
extern int g_modeOverlayCurrentStreamState_Metropolis;                  /* 0x242a90 */
extern ModeLevelStreamResumeCallback g_modeLevelStreamResumeCallback_Metropolis; /* 0x242b24 */
extern int g_modeLevelStreamResumeArgument_Metropolis;                  /* 0x242b28 */

extern int levelStreamNormalizeLevelIndex_Metropolis(int levelIndex);
extern void levelStreamQueueMarkQueuedLevelsVisited_Metropolis(int *showWaitText);
extern void modeBeginLevelStream_Metropolis(
    void *source, int size, ModeLevelStreamRecord *record,
    int languagePath, int specialIndex);
extern void func_0x00194cb8(int a, int b, int c, int d, int e);
extern int func_0x001264e0(int mode);
extern void soundResetRuntimeState_Metropolis(void);
extern void vaStopTrackFunc_Metropolis(void);
extern void renderStepBlackFadeFrames_Metropolis(int frames);
extern void levelStreamClearPendingUiSelection_Metropolis(void);
extern void trackStartImmediate_Metropolis(int track, int immediate, int volume);
extern void trackPrimeQuickFadeScalars_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);

/* modeRequestLevelStreamByIndex  50 instructions
 * contract : (levelIndex) -> void; records its visited bit, normalizes the index, and begins the selected stream
 * confidence: high -- negative path, unusual bitmap address, record fields, language override, and five-lane call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : neither the original nor normalized index is bounds checked
 *
 * ## THE VISITED BITSET USES AN UNUSUAL OVERLAPPING WORD ADDRESS
 *
 * Retail addresses the word as `0x1a4cd0 + (levelIndex & ~3)` but selects its bit with
 * `levelIndex & 31`; this is not conventional `index >> 5` bitset indexing. The begin call also
 * has a fifth `$t0` argument omitted by Ghidra: it is one exactly when the normalized index is 31.
 */
void modeRequestLevelStreamByIndex_Metropolis(int levelIndex)
{
    int normalized;
    ModeLevelStreamRecord *record;
    unsigned int *visitedWord;
    int languagePath;

    if (levelIndex < 0) {
        g_modeLevelStreamSize_Metropolis = 0;
        return;
    }

    normalized = levelStreamNormalizeLevelIndex_Metropolis(levelIndex);
    visitedWord = (unsigned int *)(g_levelStreamVisitedBits_Metropolis +
                                   ((unsigned int)levelIndex & ~3u));
    *visitedWord |= 1u << ((unsigned int)levelIndex & 31);
    levelStreamQueueMarkQueuedLevelsVisited_Metropolis(
        &g_streamShowNetworkWaitText_Metropolis);

    record = &g_levelStreamRecords_Metropolis[normalized];
    languagePath = g_renderLanguageId_Metropolis;
    if (g_streamShowNetworkWaitText_Metropolis != 0)
        languagePath = 0;
    modeBeginLevelStream_Metropolis(
        g_levelStreamDataBase_Metropolis + record->dataOffset,
        record->dataSize, record, languagePath, normalized == 0x1F);
}

/* modeBeginLevelStream  54 instructions
 * contract : (source,size,record,languagePath,specialIndex) -> void; quiesces runtime systems and publishes a new stream request
 * confidence: high -- five-lane ABI, call order, byte flags, signed track capture, globals, fade, and selection clear are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : source, record, and size are stored without validation
 *
 * ## THE FIFTH ARGUMENT SURVIVES FOUR DESTRUCTIVE CALLS
 *
 * `$t0` is saved into `$s4` on entry, remains live through runtime/audio shutdown, and is finally
 * stored at 0x249140. Ghidra exposed it only as `in_t0_lo`. The first shutdown helper likewise
 * receives five integer lanes `(2,0,0,0,0)`, not the four shown by the decompiler.
 */
void modeBeginLevelStream_Metropolis(
    void *source, int size, ModeLevelStreamRecord *record,
    int languagePath, int specialIndex)
{
    g_levelStreamRuntimeFlags_Metropolis |= 8;
    func_0x00194cb8(2, 0, 0, 0, 0);
    func_0x001264e0(0);
    soundResetRuntimeState_Metropolis();
    vaStopTrackFunc_Metropolis();

    g_modeLevelStreamSavedTrack_Metropolis = g_levelMusicTrackId_Metropolis;
    g_modeLevelStreamSource_Metropolis = (unsigned char *)source;
    g_modeLevelStreamSize_Metropolis = size;
    g_modeLevelStreamRecord_Metropolis = record;
    g_modeLevelStreamLanguagePath_Metropolis = languagePath;
    g_modeLevelStreamSpecialIndex_Metropolis = specialIndex;
    renderStepBlackFadeFrames_Metropolis(4);
    levelStreamClearPendingUiSelection_Metropolis();
}

/* modeResumeAfterLevelStream  46 instructions
 * contract : () -> void; restores fade/audio/DMA state and conditionally delivers the deferred stream callback
 * confidence: high -- reload latch, track arguments, runtime flag, reset order, four callback gates, argument, and clear-after-call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the callback and argument remain queued indefinitely while any gate stays active
 */
void modeResumeAfterLevelStream_Metropolis(void)
{
    if (g_modeReloadOverlayRequested_Metropolis == 0)
        g_modeReloadOverlayRequested_Metropolis = 1;
    renderStepBlackFadeFrames_Metropolis(4);
    trackStartImmediate_Metropolis(
        g_modeLevelStreamSavedTrack_Metropolis, 1, 0x400);
    trackPrimeQuickFadeScalars_Metropolis();
    g_levelStreamRuntimeFlags_Metropolis |= 0x10;
    gfxResetFrameDmaDoubleBuffer_Metropolis();

    if (g_modeLevelStreamResumeCallback_Metropolis != 0 &&
        g_modeLevelStreamBusyStatus_Metropolis == 0 &&
        g_modeOverlayCurrentStreamState_Metropolis != 2 &&
        g_modeOverlayCurrentStreamState_Metropolis != 1) {
        g_modeLevelStreamResumeCallback_Metropolis(
            g_modeLevelStreamResumeArgument_Metropolis);
        g_modeLevelStreamResumeCallback_Metropolis = 0;
        g_modeLevelStreamResumeArgument_Metropolis = 0;
    }
}
