/* Mode-four carousel asset/page state helpers (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Mode4AssetRecord {
    void *handle;
    int assetId;
    int reserved0;
    int reserved1;
} Mode4AssetRecord;

typedef struct Mode4PageRecord {
    int field[10];
} Mode4PageRecord;

extern Mode4AssetRecord *mode4PageCarouselAssetTable_Metropolis;
extern int mode4PageCarouselAssetCount_Metropolis;
extern unsigned int *mode4PageCarouselIndexBuffer_Metropolis;
extern Mode4PageRecord mode4PageCarouselPageTable_Metropolis[32];       /* 0x258c50 */
extern int mode4PageCarouselPageCount_Metropolis;                       /* 0x259150 */
extern short mode4PageCarouselPageIndex_Metropolis;
extern short mode4PageCarouselEntryOffset_Metropolis;
extern int mode4PageCarouselDelayTicks_Metropolis;
extern int mode4PageCarouselDelayBase_Metropolis;
extern int mode4PageCarouselDelayStride_Metropolis;
extern short mode4PageCarouselState_Metropolis;
extern unsigned int mode4PageCarouselSavedDmaConfig_Metropolis;
extern unsigned int *mode4PageCarouselTextureBuffer0_Metropolis;
extern unsigned int *mode4PageCarouselTextureBuffer1_Metropolis;
extern unsigned int *g_gfxInitialFrameDmaBase0_Metropolis;              /* 0x25b94c */
extern unsigned int *g_gfxInitialFrameDmaBase1_Metropolis;              /* 0x25b950 */
extern unsigned int g_gfxFrameDmaBufferSize_Metropolis;                 /* 0x249158 */
extern unsigned int g_gfxFrameDmaReserveLow_Metropolis;                 /* 0x242aa0 */
extern unsigned int g_gfxFrameConfiguration_Metropolis;                 /* 0x24145c */
extern unsigned int g_gfxPagingStateSource_Metropolis;                  /* 0x240474 */
extern unsigned int g_modeOverlayPromptFlags_Metropolis;                /* 0x24057c */
extern unsigned int g_vaGsFrame_Metropolis;
extern float g_mode4PageCarouselBrightness_Metropolis;                 /* 0x248050 */
extern unsigned int g_mode4PageCarouselTextureDmaBound_Metropolis;      /* 0x2588d4 */
extern void gfxWaitFrameDmaMask_Metropolis(unsigned int mask);
extern void gfxConfigureFrameDmaBufferSize_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void func_0x00139e08(int value);
extern void soundResetRuntimeState_Metropolis(void);
extern void renderStepBlackFadeFrames_Metropolis(int frames);
extern int vaModeIsPendingChange_Metropolis(int mode);
extern int mode4PageCarouselResolveEntryOffset_Metropolis(
    int relativeOffset, int *outPageIndex, int *outEntryOffset);
int mode4PageCarouselAdvanceEntry_Metropolis(void);

/* mode4PageCarouselLookupAssetHandle  16 instructions
 * contract : (assetId) -> handle/null; linearly searches live 16-byte asset records
 * confidence: high -- positive-count gate, id/handle fields, stride, live count reload, and null return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void *mode4PageCarouselLookupAssetHandle_Metropolis(int assetId)
{
    int i;
    for (i = 0; i < mode4PageCarouselAssetCount_Metropolis; ++i)
        if (mode4PageCarouselAssetTable_Metropolis[i].assetId == assetId)
            return mode4PageCarouselAssetTable_Metropolis[i].handle;
    return 0;
}

/* mode4PageCarouselRelocateAssetTable  24 instructions
 * contract : () -> void; aliases the index buffer as 16-byte records, derives count from byte size, and base-relocates each handle
 * confidence: high -- alias, size shift, record stride, pointer field, and loop are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a nonzero negative count still enters the retail do-loop
 */
void mode4PageCarouselRelocateAssetTable_Metropolis(void)
{
    int i = 0;
    mode4PageCarouselAssetTable_Metropolis =
        (Mode4AssetRecord *)mode4PageCarouselIndexBuffer_Metropolis;
    mode4PageCarouselAssetCount_Metropolis =
        (int)(*mode4PageCarouselIndexBuffer_Metropolis >> 4);
    if (mode4PageCarouselAssetCount_Metropolis != 0) {
        do {
            mode4PageCarouselAssetTable_Metropolis[i].handle =
                (unsigned char *)mode4PageCarouselAssetTable_Metropolis +
                (unsigned int)mode4PageCarouselAssetTable_Metropolis[i].handle;
            ++i;
        } while (i < mode4PageCarouselAssetCount_Metropolis);
    }
}

/* mode4PageCarouselResolveEntryOffset  26 instructions
 * contract : (relative,outPage,outEntry) -> bool; resolves against the current page and checks its inclusive entry limit
 * confidence: high -- output-before-validation order, signed page bounds, fields one/two, and inclusive comparison are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : output pointers are written even when the current page is invalid
 */
int mode4PageCarouselResolveEntryOffset_Metropolis(
    int relativeOffset, int *outPageIndex, int *outEntryOffset)
{
    int page = mode4PageCarouselPageIndex_Metropolis;
    int entry = mode4PageCarouselEntryOffset_Metropolis + relativeOffset;
    *outPageIndex = page;
    *outEntryOffset = entry;
    if (page >= 0 && page < mode4PageCarouselPageCount_Metropolis)
        return mode4PageCarouselPageTable_Metropolis[page].field[1] + entry <=
               mode4PageCarouselPageTable_Metropolis[page].field[2];
    return 0;
}

/* mode4PageCarouselRegisterPage  33 instructions
 * contract : (ten fields,index) -> void; stores one 40-byte page record for unsigned indices below 32
 * confidence: high -- full EE argument spill lane, bound, field order, and transformed final field are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : final input is multiplied by 45 with wrapping arithmetic before adding 240
 */
void mode4PageCarouselRegisterPage_Metropolis(
    int f0, int f1, int f2, int f3, int f4, int f5,
    int f6, int f7, int f8, int f9, unsigned int index)
{
    Mode4PageRecord *page;
    if (index >= 32) return;
    page = &mode4PageCarouselPageTable_Metropolis[index];
    page->field[0] = f0; page->field[1] = f1;
    page->field[2] = f2; page->field[3] = f3;
    page->field[4] = f4; page->field[5] = f5;
    page->field[6] = f6; page->field[7] = f7;
    page->field[8] = f8;
    page->field[9] = (int)((unsigned int)f9 * 45u + 240u);
}

/* mode4PageCarouselAdvanceEntry  58 instructions
 * contract : () -> bool; advances within the current page by field seven or starts the next page
 * confidence: high -- -1 bootstrap, resolver outputs, zero-field behavior, page increment, and bound are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int mode4PageCarouselAdvanceEntry_Metropolis(void)
{
    int outPage;
    int outEntry;
    int step;
    if (mode4PageCarouselPageIndex_Metropolis == -1) {
        mode4PageCarouselEntryOffset_Metropolis = 0;
        mode4PageCarouselPageIndex_Metropolis = 0;
        return 1;
    }
    step = mode4PageCarouselPageTable_Metropolis[
        mode4PageCarouselPageIndex_Metropolis].field[7];
    if (mode4PageCarouselResolveEntryOffset_Metropolis(step, &outPage, &outEntry) &&
        step != 0) {
        mode4PageCarouselPageIndex_Metropolis = (short)outPage;
        mode4PageCarouselEntryOffset_Metropolis = (short)outEntry;
        return 1;
    }
    ++mode4PageCarouselPageIndex_Metropolis;
    mode4PageCarouselEntryOffset_Metropolis = 0;
    return mode4PageCarouselPageIndex_Metropolis < mode4PageCarouselPageCount_Metropolis;
}

/* mode4PageCarouselAdvanceOrExit  38 instructions
 * contract : () -> void; advances, derives the next delay from page type zero/one/two, or enters exit state five
 * confidence: high -- advance gate, fields six/seven/nine, signed type bounds, delay formula, and exit are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode4PageCarouselAdvanceOrExit_Metropolis(void)
{
    if (mode4PageCarouselAdvanceEntry_Metropolis()) {
        Mode4PageRecord *page = &mode4PageCarouselPageTable_Metropolis[
            mode4PageCarouselPageIndex_Metropolis];
        int type = page->field[6];
        if (type == 0)
            mode4PageCarouselDelayTicks_Metropolis = page->field[9];
        else if (type >= 0 && type < 3)
            mode4PageCarouselDelayTicks_Metropolis =
                mode4PageCarouselDelayBase_Metropolis +
                mode4PageCarouselDelayStride_Metropolis * (page->field[7] - 1);
    } else {
        mode4PageCarouselState_Metropolis = 5;
    }
}

/* mode4PageCarouselEnter  50 instructions
 * contract : () -> void; waits DMA, resets GS/runtime state, repurposes frame buffers, and saves the old paging configuration
 * confidence: high -- wait, call order, frame increment, buffer offsets, sizes, reset, saved config, and brightness are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode4PageCarouselEnter_Metropolis(void)
{
    gfxWaitFrameDmaMask_Metropolis(1);
    func_0x00139e08(0);
    ++g_vaGsFrame_Metropolis;
    g_mode4PageCarouselTextureDmaBound_Metropolis =
        g_gfxFrameDmaBufferSize_Metropolis - 0x60000;
    mode4PageCarouselTextureBuffer0_Metropolis =
        (unsigned int *)((unsigned char *)g_gfxInitialFrameDmaBase0_Metropolis + 0x60000);
    mode4PageCarouselTextureBuffer1_Metropolis =
        (unsigned int *)((unsigned char *)g_gfxInitialFrameDmaBase1_Metropolis + 0x60000);
    mode4PageCarouselIndexBuffer_Metropolis =
        (unsigned int *)((unsigned char *)g_gfxInitialFrameDmaBase0_Metropolis + 0x130800);
    g_gfxFrameDmaReserveLow_Metropolis = 0x2000;
    g_gfxFrameDmaBufferSize_Metropolis = 0x60000;
    gfxResetFrameDmaDoubleBuffer_Metropolis();
    soundResetRuntimeState_Metropolis();
    mode4PageCarouselSavedDmaConfig_Metropolis = g_gfxPagingStateSource_Metropolis;
    g_mode4PageCarouselBrightness_Metropolis = 1.0f;
}

/* mode4PageCarouselLeave  26 instructions
 * contract : () -> void; restores frame-DMA sizing/configuration, runs a 30-frame black fade, and resets state only for a flagged pending mode four
 * confidence: high -- calls/order, saved config restore, pending query, flag test, and state clear are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode4PageCarouselLeave_Metropolis(void)
{
    gfxWaitFrameDmaMask_Metropolis(1);
    gfxConfigureFrameDmaBufferSize_Metropolis();
    gfxResetFrameDmaDoubleBuffer_Metropolis();
    g_gfxPagingStateSource_Metropolis = mode4PageCarouselSavedDmaConfig_Metropolis;
    renderStepBlackFadeFrames_Metropolis(0x1E);
    if (vaModeIsPendingChange_Metropolis(4) &&
        (g_modeOverlayPromptFlags_Metropolis & 1) != 0)
        mode4PageCarouselState_Metropolis = 0;
}
