/* Level runtime-state, reload, UI cleanup, and streaming-buffer helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct LevelPendingUiState {
    int active;                     /* +0x00 */
    int secondary;                  /* +0x04 */
    unsigned char reserved08[0x18];
    int selectionIndex;             /* +0x20 */
    int selectedId;                 /* +0x24 */
} LevelPendingUiState;

extern int g_levelEntryFrameCounter_Metropolis;                         /* 0x2412ac */
extern unsigned int g_gfxFrameDmaBufferSize_Metropolis;                /* 0x249158 */
extern unsigned char *g_gfxInitialFrameDmaBase0_Metropolis;            /* 0x25b94c */
extern unsigned char *g_levelTextureProvider_Metropolis;               /* 0x242bd0 */
extern int g_levelBlockingReloadPending_Metropolis;                    /* 0x242a74 */
extern int g_levelBlockingReloadSavedConfig_Metropolis;                /* 0x240580 */
extern int g_gfxFrameConfiguration_Metropolis;                         /* 0x24145c */
extern int g_levelBlockingReloadIndex_Metropolis;                      /* 0x2481c0 */
extern int g_levelReloadExternalLatch_Metropolis;                      /* 0x1a46dc */
extern short g_levelReloadSelection_Metropolis;                        /* 0x1a4578 */
extern unsigned int g_modeOverlayPromptFlags_Metropolis;               /* 0x24057c */
extern LevelPendingUiState g_levelPendingUiState_Metropolis;           /* 0x3b61e0 */
extern unsigned char *g_uiMessageEntryTable_Metropolis;                /* 0x248340 */
extern int g_levelPendingUiIdSupportTable_Metropolis[];                /* 0x1f31c8 */
extern short g_levelStreamSlotAId_Metropolis;                          /* 0x225850 */
extern unsigned short g_levelStreamSlotAState_Metropolis;              /* 0x225856 */
extern short g_levelStreamSlotBId_Metropolis;                          /* 0x225878 */
extern unsigned short g_levelStreamSlotBState_Metropolis;              /* 0x22587e */
extern float g_levelStreamFadeDrawScale_Metropolis;                    /* 0x242df4 */
extern int g_levelStreamFadeDrawEnabled_Metropolis;                    /* 0x3b6a90 */
extern void *g_levelStreamFadeDrawRecord_Metropolis;                   /* 0x3b6a80 */
extern unsigned char g_levelStreamFadeDrawRecordStorage_Metropolis[];  /* 0x242db0 */
extern unsigned char g_levelStreamFadeRuntimeByte_Metropolis;          /* 0x242da5 */
extern void *g_levelStreamingCopySource_Metropolis;                    /* 0x244f90 */
extern int g_levelStreamingCopySourceSize_Metropolis;                  /* 0x244f94 */
extern void *g_levelStreamingCopyDestination_Metropolis;               /* 0x244f98 */
extern int g_levelStreamingCopySize_Metropolis;                        /* 0x244f9c */
extern int g_levelStreamingCopyProgress_Metropolis;                    /* 0x244fa0 */

extern void mobyBuildAndDispatchActiveUpdateChain_Metropolis(void);
extern void levelReloadRequestFilterNoop_Metropolis(int *levelIndex);
extern void memClear_Metropolis(void *dst, int bytes);

/* levelEntryTickFrameCounter  12 instructions
 * contract : () -> void; dispatches the active-moby update chain, then increments the level-entry frame counter
 * confidence: exact -- call, post-call load/increment/store, and order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelEntryTickFrameCounter_Metropolis(void)
{
    mobyBuildAndDispatchActiveUpdateChain_Metropolis();
    ++g_levelEntryFrameCounter_Metropolis;
}

/* levelStreamResolveBackBufferOffset  16 instructions
 * contract : (offset,outPtr) -> status; resolves base0+frameSize-offset for unsigned offsets at most 0x40000, otherwise writes null and returns -1
 * confidence: high -- unsigned bound, inclusive maximum, base/size arithmetic, output stores, and status values are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative signed offsets fail because the comparison is unsigned; outPtr is always trusted
 */
int levelStreamResolveBackBufferOffset_Metropolis(int offset, void **outPtr)
{
    if ((unsigned int)offset > 0x40000) {
        *outPtr = 0;
        return -1;
    }
    *outPtr = g_gfxInitialFrameDmaBase0_Metropolis +
        g_gfxFrameDmaBufferSize_Metropolis - offset;
    return 0;
}

/* levelGetTextureProviderBase  7 instructions
 * contract : () -> providerBase/null; returns provider+0x7090 only when the provider exists
 * confidence: exact -- global load, null branch, offset, and both return paths are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void *levelGetTextureProviderBase_Metropolis(void)
{
    if (g_levelTextureProvider_Metropolis == 0)
        return 0;
    return g_levelTextureProvider_Metropolis + 0x7090;
}

/* levelRequestBlockingReload  32 instructions
 * contract : (levelIndex) -> void; filters a stack copy, raises reload state, snapshots frame config, and performs extra global cleanup for index -1
 * confidence: high -- stack-copy/no-op call, stores, -1 gate, conditional clears, signed halfword test, and prompt-bit mask are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelRequestBlockingReload_Metropolis(int levelIndex)
{
    int filtered = levelIndex;
    levelReloadRequestFilterNoop_Metropolis(&filtered);
    g_levelBlockingReloadPending_Metropolis = 1;
    g_levelBlockingReloadSavedConfig_Metropolis =
        g_gfxFrameConfiguration_Metropolis;
    g_levelBlockingReloadIndex_Metropolis = filtered;
    if (filtered == -1) {
        if (g_levelReloadExternalLatch_Metropolis != 0)
            g_levelReloadExternalLatch_Metropolis = 0;
        if (g_levelReloadSelection_Metropolis >= 0)
            g_levelReloadSelection_Metropolis = -1;
        g_modeOverlayPromptFlags_Metropolis &= ~0x200u;
    }
}

/* levelStreamClearPendingUiSelection  51 instructions
 * contract : () -> void; conditionally normalizes matching stream-slot states, then clears the active pending-UI selection block
 * confidence: high -- all pointer/id/support gates, both signed id comparisons, unsigned state tests, and four final clears are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : selected record/id indices are trusted once they pass the -1 sentinels
 *
 * Each stream-slot state is preserved only when it is exactly six or seven;
 * every other unsigned-halfword value is rewritten to five. Ghidra rendered
 * this as a signed subtraction comparison, obscuring the `sltiu` behavior.
 */
void levelStreamClearPendingUiSelection_Metropolis(void)
{
    if (g_levelPendingUiState_Metropolis.active != 0) {
        int selection = g_levelPendingUiState_Metropolis.selectionIndex;
        if (selection != -1) {
            int id = *(int *)(g_uiMessageEntryTable_Metropolis +
                              selection * 0x10 + 8);
            if (id != -1 && g_levelPendingUiIdSupportTable_Metropolis[id] != 0 &&
                (id == g_levelStreamSlotBId_Metropolis - 7000 ||
                 id == g_levelStreamSlotAId_Metropolis - 7000)) {
                if (g_levelStreamSlotAState_Metropolis != 6 &&
                    g_levelStreamSlotAState_Metropolis != 7)
                    g_levelStreamSlotAState_Metropolis = 5;
                if (g_levelStreamSlotBState_Metropolis != 6 &&
                    g_levelStreamSlotBState_Metropolis != 7)
                    g_levelStreamSlotBState_Metropolis = 5;
            }
        }
        g_levelPendingUiState_Metropolis.active = 0;
        g_levelPendingUiState_Metropolis.secondary = 0;
        g_levelPendingUiState_Metropolis.selectionIndex = -1;
        g_levelPendingUiState_Metropolis.selectedId = -1;
    }
}

/* levelStreamFadeResetRuntimeDrawState  11 instructions
 * contract : () -> void; resets the stream-fade draw scale, enables one draw record, points it at fixed storage, and clears the runtime byte
 * confidence: exact -- float/int/pointer/byte values, addresses, and delay-slot clear are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelStreamFadeResetRuntimeDrawState_Metropolis(void)
{
    g_levelStreamFadeDrawScale_Metropolis = 1.0f;
    g_levelStreamFadeDrawEnabled_Metropolis = 1;
    g_levelStreamFadeDrawRecord_Metropolis =
        g_levelStreamFadeDrawRecordStorage_Metropolis;
    g_levelStreamFadeRuntimeByte_Metropolis = 0;
}

/* levelSetupStreamingCopyBuffers  21 instructions
 * contract : (src,srcSize,dst,copySize) -> void; rounds both pointers up to 64 bytes, records sizes/progress, and clears both aligned regions
 * confidence: high -- four input lanes, alignment arithmetic, global stores, call order, and clear sizes are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : sizes are not reduced for bytes skipped during alignment, so callers must provide adequate backing storage
 */
void levelSetupStreamingCopyBuffers_Metropolis(
    void *src, int srcSize, void *dst, int copySize)
{
    g_levelStreamingCopySource_Metropolis =
        (void *)(((unsigned int)src + 0x3F) & ~0x3Fu);
    g_levelStreamingCopyDestination_Metropolis =
        (void *)(((unsigned int)dst + 0x3F) & ~0x3Fu);
    g_levelStreamingCopyProgress_Metropolis = 0;
    g_levelStreamingCopySourceSize_Metropolis = srcSize;
    g_levelStreamingCopySize_Metropolis = copySize;
    memClear_Metropolis(g_levelStreamingCopySource_Metropolis, srcSize);
    memClear_Metropolis(g_levelStreamingCopyDestination_Metropolis,
                        g_levelStreamingCopySize_Metropolis);
}

/* func_004BFB60  34 instructions
 * contract : (size,alignment) -> pointer; allocate a rounded span from the source/destination logical copy arena and align its returned address
 * confidence: high -- boundary skip, dual-base mapping, 64-byte size rounding, modulo padding, cursor advance, and return are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * risks    : alignment zero traps in unsigned division; size/cursor arithmetic and both backing-region bounds are unchecked
 */
void *func_004BFB60(unsigned int size, unsigned int alignment)
{
    unsigned int cursor = (unsigned int)g_levelStreamingCopyProgress_Metropolis;
    unsigned int sourceSize = (unsigned int)g_levelStreamingCopySourceSize_Metropolis;
    unsigned int roundedSize = (size + 0x3F) & ~0x3Fu;
    unsigned int address;
    unsigned int remainder;
    unsigned int padding;

    if (cursor < sourceSize && sourceSize < cursor + roundedSize) {
        g_levelStreamingCopyProgress_Metropolis = (int)sourceSize;
        cursor = sourceSize;
    }

    if (cursor < sourceSize) {
        address = (unsigned int)g_levelStreamingCopySource_Metropolis + cursor;
    } else {
        address = (unsigned int)g_levelStreamingCopyDestination_Metropolis +
            (cursor - sourceSize);
    }

    remainder = address % alignment;
    padding = remainder == 0 ? 0 : alignment - remainder;
    g_levelStreamingCopyProgress_Metropolis =
        (int)(cursor + roundedSize + padding);
    return (void *)(address + padding);
}
