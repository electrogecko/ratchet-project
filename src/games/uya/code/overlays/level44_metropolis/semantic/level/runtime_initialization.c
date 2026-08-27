/* Level memory-layout, runtime-system, and discarded region-gap initialization
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct LevelPackageRegionInput {
    int boundary;
    int tag;
    int reserved08[6];
} LevelPackageRegionInput;

typedef struct LevelGapScratch {
    float tag;
    float gap;
} LevelGapScratch;

extern unsigned int g_gfxFrameDmaBufferSize_Metropolis;                /* 0x249158 */
extern unsigned int g_levelMemoryLayout_Metropolis[40];                /* 0x25b940 */
extern unsigned int g_gsTextureAllocationCursor_Metropolis;            /* 0x240470 */
extern unsigned int g_gsTextureAllocationLimit_Metropolis;             /* 0x240474 */
extern unsigned int g_levelInitialTextureAllocationBase_Metropolis;    /* 0x1fc5dc */
extern unsigned int g_levelRuntimePatternWords_Metropolis[16];         /* 0x248240 */
extern int g_mobyMClassByOClass_Metropolis[];                          /* 0x27e850 */
extern int g_mobyClassScratchMap_Metropolis[];                         /* 0x271a70 */
extern int g_mobyClassResourcePageByMClass_Metropolis[];               /* 0x2712f0 */
extern int g_levelRuntimeMapA_Metropolis[];                            /* 0x2b6f00 */
extern int g_levelRuntimeMapB_Metropolis[];                            /* 0x2be300 */
extern int g_levelRuntimeZeroA_Metropolis[];                           /* 0x2bdf00 */
extern int g_levelRuntimeMapC_Metropolis[];                            /* 0x2b3360 */
extern int g_levelRuntimeMapD_Metropolis[];                            /* 0x2b5160 */
extern int g_levelRuntimeZeroB_Metropolis[];                           /* 0x2b4b60 */
extern int g_gfxFrameConfiguration_Metropolis;                         /* 0x24145c */
extern int g_levelRuntimeStateWord_Metropolis;                         /* 0x243330 */

extern void func_0x0011d534(void *dst, int value, int bytes);
extern void trackRegisterStreamCallback_Metropolis(void);
extern void gfxConfigureFrameDmaBufferSize_Metropolis(void);
extern void memFill32_Metropolis(void *dst, int value, int count);
extern void renderInitScreenProjectionDefaults_Metropolis(void);
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void renderResetClipVolumeQueue_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void vaInitPartDispatchTable_Metropolis(void);
extern void gfxInstallDmaInterruptHandlers_Metropolis(void);
extern void mobyClearClassInstanceBuckets_Metropolis(void);
extern int modeAllowsNetworkedGameplaySystems_Metropolis(void);
extern void levelInitNetworkDisabledHookNoop_Metropolis(void);
extern void levelMarkVisitedAndRemember_Metropolis(int levelIndex);
extern int levelInitVisitedSceneHookReturnZero_Metropolis(void);
void levelInitMemoryLayout_Metropolis(void);

/* levelInitMemoryLayout  57 instructions
 * contract : () -> void; clears the 0xa0-byte layout and seeds frame-size-derived low-memory buffers plus fixed runtime-region boundaries
 * confidence: high -- clear, every offset/value, two frame-size additions, header pointer, and fixed addresses are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelInitMemoryLayout_Metropolis(void)
{
    unsigned int frameSize = g_gfxFrameDmaBufferSize_Metropolis;
    unsigned int base0 = frameSize + 0x550000;
    unsigned int base1 = base0 + frameSize;
    unsigned int runtimeHeader = base1 + 0x100000;

    func_0x0011d534(g_levelMemoryLayout_Metropolis, 0, 0xA0);
    g_levelMemoryLayout_Metropolis[0x00 / 4] = 0;
    g_levelMemoryLayout_Metropolis[0x04 / 4] = 0x100000;
    g_levelMemoryLayout_Metropolis[0x08 / 4] = 0x550000;
    g_levelMemoryLayout_Metropolis[0x0C / 4] = 0x550000;
    g_levelMemoryLayout_Metropolis[0x10 / 4] = base0;
    g_levelMemoryLayout_Metropolis[0x14 / 4] = base1;
    g_levelMemoryLayout_Metropolis[0x18 / 4] = runtimeHeader;
    g_levelMemoryLayout_Metropolis[0x68 / 4] = runtimeHeader;
    g_levelMemoryLayout_Metropolis[0x6C / 4] = 0x1E94000;
    g_levelMemoryLayout_Metropolis[0x7C / 4] = 0x1E94000;
    g_levelMemoryLayout_Metropolis[0x80 / 4] = 0x1E94000;
    g_levelMemoryLayout_Metropolis[0x84 / 4] = 0x1EF8000;
    g_levelMemoryLayout_Metropolis[0x88 / 4] = 0x1F38000;
    g_levelMemoryLayout_Metropolis[0x8C / 4] = 0x1FFC000;
    g_levelMemoryLayout_Metropolis[0x90 / 4] = 0x7000000;
    g_levelMemoryLayout_Metropolis[0x94 / 4] = 0x7100000;
    g_levelMemoryLayout_Metropolis[0x98 / 4] = 0x7180000;
    g_levelMemoryLayout_Metropolis[0x9C / 4] = 0x7200000;
}

/* levelInitRuntimeSystems  99 instructions
 * contract : () -> void; initializes streaming/DMA memory, fills fixed runtime maps, starts render/particle/interrupt systems, applies network policy, records the current scene, and clears the terminal state word
 * confidence: high -- complete call/fill order and arguments, shared allocation base stores, network branch, signed remainder, scene hooks, and final clear are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelInitRuntimeSystems_Metropolis(void)
{
    trackRegisterStreamCallback_Metropolis();
    gfxConfigureFrameDmaBufferSize_Metropolis();
    levelInitMemoryLayout_Metropolis();
    g_gsTextureAllocationLimit_Metropolis =
        g_levelInitialTextureAllocationBase_Metropolis;
    g_gsTextureAllocationCursor_Metropolis =
        g_levelInitialTextureAllocationBase_Metropolis;

    memFill32_Metropolis(g_levelRuntimePatternWords_Metropolis,
                         (int)0x87654321u, 0x10);
    memFill32_Metropolis(g_mobyMClassByOClass_Metropolis, -1, 0x2000);
    memFill32_Metropolis(g_mobyClassScratchMap_Metropolis, -1, 0xF00);
    memFill32_Metropolis(g_mobyClassResourcePageByMClass_Metropolis, 0, 0xF0);
    memFill32_Metropolis(g_levelRuntimeMapA_Metropolis, -1, 0x2000);
    memFill32_Metropolis(g_levelRuntimeMapB_Metropolis, -1, 0x800);
    memFill32_Metropolis(g_levelRuntimeZeroA_Metropolis, 0, 0x80);
    memFill32_Metropolis(g_levelRuntimeMapC_Metropolis, -1, 0x1000);
    memFill32_Metropolis(g_levelRuntimeMapD_Metropolis, -1, 0x400);
    memFill32_Metropolis(g_levelRuntimeZeroB_Metropolis, 0, 0x40);

    renderInitScreenProjectionDefaults_Metropolis();
    renderRefreshProjectionScalars_Metropolis();
    renderResetClipVolumeQueue_Metropolis();
    gfxResetFrameDmaDoubleBuffer_Metropolis();
    vaInitPartDispatchTable_Metropolis();
    gfxInstallDmaInterruptHandlers_Metropolis();
    mobyClearClassInstanceBuckets_Metropolis();
    if (!modeAllowsNetworkedGameplaySystems_Metropolis())
        levelInitNetworkDisabledHookNoop_Metropolis();
    if (g_gfxFrameConfiguration_Metropolis != 0) {
        levelMarkVisitedAndRemember_Metropolis(
            g_gfxFrameConfiguration_Metropolis % 60);
        (void)levelInitVisitedSceneHookReturnZero_Metropolis();
    }
    g_levelRuntimeStateWord_Metropolis = 0;
}

/* levelLoadSortRuntimePackageRegionGapsNoop  94 instructions
 * contract : (records,count,end) -> void; builds normalized gaps in a 4 KiB stack array, bubble-sorts them descending with their tags, then discards every result
 * confidence: high -- 0x20 input stride, nonzero filter, integer-to-float conversions, 1/1024 scale, last-gap formula, pair swaps, sort direction/repetition, and dead countdown are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero usable records access scratch[-1]; more than 512 usable records overrun the stack array; end is trusted
 *
 * Despite its work, retail performs no external writes or calls. The final
 * countdown also has no body, making the whole function observably a no-op
 * except for faults/undefined memory accesses caused by bad inputs.
 */
void levelLoadSortRuntimePackageRegionGapsNoop_Metropolis(
    const LevelPackageRegionInput *records, int count, const int *end)
{
    LevelGapScratch scratch[512];
    int used = 0;
    int last;
    int i;
    int sorted;

    while (count-- > 0) {
        if (records->boundary != 0) {
            scratch[used].tag = (float)records->tag;
            scratch[used].gap = (float)records->boundary;
            ++used;
        }
        ++records;
    }

    last = used - 1;
    for (i = 0; i < last; ++i)
        scratch[i].gap =
            (scratch[i + 1].gap - scratch[i].gap) * 0.0009765625f;
    scratch[last].gap = ((float)*end - scratch[last].gap) * 0.0009765625f;

    do {
        sorted = 1;
        for (i = 0; i < last; ++i) {
            if (scratch[i].gap < scratch[i + 1].gap) {
                LevelGapScratch swap = scratch[i];
                scratch[i] = scratch[i + 1];
                scratch[i + 1] = swap;
                sorted = 0;
            }
        }
    } while (!sorted);

    while (used > 0) --used;
}
