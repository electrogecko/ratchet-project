/* HUD image-provider lifecycle and transfer state (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void (*UiProviderFrameCallback)(void *provider, int frameArg, int trailingZero);

typedef struct UiSimpleImageProvider {
    int state;
    void *vtable;
    int frame;
    int initialized;
} UiSimpleImageProvider;

typedef struct UiStreamingImageProvider {
    int state;
    void *vtable;
    int frame;
    void *transferBuffer;
    void *decompressedDestination;
    int *frameTable;
    int sourceBaseOffset;
    int requestedFrame;
} UiStreamingImageProvider;

typedef struct UiRadarImageProvider {
    int state;
    void *vtable;
    int frame;
    void *source;
    void *decompressedDestination;
} UiRadarImageProvider;

extern int hudTextureResolveFrameIndex_Metropolis(int textureId, int frameId);
extern void assetStartAsyncTransfer_Metropolis(void *destination, void *source, int size);
extern void assetDecompressWadPayload_Metropolis(void *source, void *destination);

extern short g_assetAsyncTransferBusy_Metropolis;
extern unsigned char g_uiSharedHudProviderVtable_Metropolis[];
extern unsigned char g_uiStaticHudProviderVtable_Metropolis[];
extern unsigned char g_uiStreamingHudProviderVtable_Metropolis[];
extern unsigned char g_uiRadarProviderVtable_Metropolis[];
extern UiSimpleImageProvider g_uiSharedHudImageProvider_Metropolis;
extern UiSimpleImageProvider g_uiStaticHudImageProvider_Metropolis;
extern int g_uiPlayerHudProvidersInitialized_Metropolis;
extern UiStreamingImageProvider g_uiPlayerHudImageProviders_Metropolis[4];
extern int g_uiRadarProvidersInitialized_Metropolis;
extern UiRadarImageProvider g_uiRadarImageProviders_Metropolis[4];

void *uiInitStreamingHudImageProvider_Metropolis(void *provider);
void *uiInitRadarImageProvider_Metropolis(void *provider);

/* uiImageProviderDispatchFrameCallback_Metropolis  9 instructions
 * proposed : uiImageProviderDispatchFrameCallback  == uiImageProviderDispatchFrameCallback_Metropolis 0x4a0118
 * contract : (void *provider, int frameArg) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : provider, vtable, and callback slot are all unchecked
 * evidence : calls provider vtable +0x1c as (provider, frameArg, 0)
 */
void uiImageProviderDispatchFrameCallback_Metropolis(void *provider, int frameArg)
{
    void **vtable = *(void ***)((unsigned char *)provider + 4);
    ((UiProviderFrameCallback)vtable[7])(provider, frameArg, 0);
}

/* uiImageProviderResolveHudTextureFrame_Metropolis  13 instructions
 * proposed : uiImageProviderResolveHudTextureFrame  == uiImageProviderResolveHudTextureFrame_Metropolis 0x4a0140
 * contract : (void *provider, int textureId, int frameId) -> int boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : provider is unchecked; a resolved frame index of zero is reported as failure
 * evidence : stores resolver result at provider +8 and returns normalized nonzero
 */
int uiImageProviderResolveHudTextureFrame_Metropolis(void *provider, int textureId, int frameId)
{
    int frame = hudTextureResolveFrameIndex_Metropolis(textureId, frameId);
    *(int *)((unsigned char *)provider + 8) = frame;
    return frame != 0;
}

/* uiGetSharedHudImageProvider_Metropolis  14 instructions
 * proposed : uiGetSharedHudImageProvider  == uiGetSharedHudImageProvider_Metropolis 0x4a0180
 * contract : () -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : lazy initialization is unsynchronized
 * evidence : 0x2489c8 state 1, vtable 0x2439e8, frame zero; adjacent +0xc is init flag
 */
void *uiGetSharedHudImageProvider_Metropolis(void)
{
    if (g_uiSharedHudImageProvider_Metropolis.initialized == 0) {
        g_uiSharedHudImageProvider_Metropolis.vtable = g_uiSharedHudProviderVtable_Metropolis;
        g_uiSharedHudImageProvider_Metropolis.initialized = 1;
        g_uiSharedHudImageProvider_Metropolis.state = 1;
        g_uiSharedHudImageProvider_Metropolis.frame = 0;
    }
    return &g_uiSharedHudImageProvider_Metropolis;
}

/* uiGetPlayerHudImageProvider_Metropolis  33 instructions
 * proposed : uiGetPlayerHudImageProvider  == uiGetPlayerHudImageProvider_Metropolis 0x4a01b8
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked; all four providers share one unsynchronized init flag
 * evidence : first call initializes four 0x20-byte records at 0x2b1fa0, then returns base+index*0x20
 */
void *uiGetPlayerHudImageProvider_Metropolis(int playerIndex)
{
    int index;
    if (g_uiPlayerHudProvidersInitialized_Metropolis == 0) {
        for (index = 0; index < 4; ++index)
            uiInitStreamingHudImageProvider_Metropolis(&g_uiPlayerHudImageProviders_Metropolis[index]);
        g_uiPlayerHudProvidersInitialized_Metropolis = 1;
    }
    return &g_uiPlayerHudImageProviders_Metropolis[playerIndex];
}

/* uiGetStaticHudImageProvider_Metropolis  12 instructions
 * proposed : uiGetStaticHudImageProvider  == uiGetStaticHudImageProvider_Metropolis 0x4a0240
 * contract : () -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : lazy initialization is unsynchronized and does not write provider +8
 * evidence : 0x2489e0 state 1, vtable 0x243988; adjacent +0xc is init flag
 */
void *uiGetStaticHudImageProvider_Metropolis(void)
{
    if (g_uiStaticHudImageProvider_Metropolis.initialized == 0) {
        g_uiStaticHudImageProvider_Metropolis.vtable = g_uiStaticHudProviderVtable_Metropolis;
        g_uiStaticHudImageProvider_Metropolis.initialized = 1;
        g_uiStaticHudImageProvider_Metropolis.state = 1;
    }
    return &g_uiStaticHudImageProvider_Metropolis;
}

/* uiGetRadarImageProvider_Metropolis  34 instructions
 * proposed : uiGetRadarImageProvider  == uiGetRadarImageProvider_Metropolis 0x4a0270
 * contract : (int providerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : providerIndex is unchecked; all four providers share one unsynchronized init flag
 * evidence : first call initializes four 0x14-byte records at 0x2b2020, then returns base+index*0x14
 */
void *uiGetRadarImageProvider_Metropolis(int providerIndex)
{
    int index;
    if (g_uiRadarProvidersInitialized_Metropolis == 0) {
        for (index = 0; index < 4; ++index)
            uiInitRadarImageProvider_Metropolis(&g_uiRadarImageProviders_Metropolis[index]);
        g_uiRadarProvidersInitialized_Metropolis = 1;
    }
    return &g_uiRadarImageProviders_Metropolis[providerIndex];
}

/* uiInitStreamingHudImageProvider_Metropolis  13 instructions
 * proposed : uiInitStreamingHudImageProvider  == uiInitStreamingHudImageProvider_Metropolis 0x4a02f8
 * contract : (void *provider) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : provider is unchecked
 * evidence : writes state 1, vtable 0x2439c8, and zeros every word +8 through +0x1c
 */
void *uiInitStreamingHudImageProvider_Metropolis(void *provider)
{
    UiStreamingImageProvider *p = (UiStreamingImageProvider *)provider;
    p->state = 1;
    p->vtable = g_uiStreamingHudProviderVtable_Metropolis;
    p->frame = 0;
    p->transferBuffer = 0;
    p->decompressedDestination = 0;
    p->frameTable = 0;
    p->sourceBaseOffset = 0;
    p->requestedFrame = 0;
    return provider;
}

/* uiStreamingHudImageProviderRequestFrame_Metropolis  42 instructions
 * proposed : uiStreamingHudImageProviderRequestFrame  == uiStreamingHudImageProviderRequestFrame_Metropolis 0x4a0340
 * contract : (void *provider, int frameIndex) -> int boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : frameIndex is unchecked; queued busy path does not inspect table entry or size
 * evidence : rejects missing table/buffer and states 4/8; idle positive-size entry starts transfer
 *            and enters 4, while global busy records frame and enters deferred state 0x10
 */
int uiStreamingHudImageProviderRequestFrame_Metropolis(void *provider, int frameIndex)
{
    UiStreamingImageProvider *p = (UiStreamingImageProvider *)provider;
    int *entry;
    if (p->frameTable == 0 || p->transferBuffer == 0 || p->state == 4 || p->state == 8)
        return 0;
    if (g_assetAsyncTransferBusy_Metropolis != 0) {
        p->requestedFrame = frameIndex;
        p->state = 0x10;
        return 1;
    }
    entry = p->frameTable + frameIndex * 2;
    if (entry[1] <= 0)
        return 0;
    p->requestedFrame = frameIndex;
    assetStartAsyncTransfer_Metropolis(
        p->transferBuffer, (unsigned char *)entry[0] + p->sourceBaseOffset, entry[1]);
    p->state = 4;
    return 1;
}

/* uiStreamingHudImageProviderUpdateTransfer_Metropolis  51 instructions
 * proposed : uiStreamingHudImageProviderUpdateTransfer  == uiStreamingHudImageProviderUpdateTransfer_Metropolis 0x4a0408
 * contract : (void *provider) -> int constant true
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : deferred frame/table entry is unchecked and its size is not revalidated
 * evidence : state 0x10 starts when idle then enters 4; completed 4 optionally decompresses and
 *            enters 2; completed 8 enters 1; busy or unrelated states remain unchanged
 */
int uiStreamingHudImageProviderUpdateTransfer_Metropolis(void *provider)
{
    UiStreamingImageProvider *p = (UiStreamingImageProvider *)provider;
    int *entry;
    if (p->state == 0x10) {
        if (g_assetAsyncTransferBusy_Metropolis == 0) {
            entry = p->frameTable + p->requestedFrame * 2;
            assetStartAsyncTransfer_Metropolis(
                p->transferBuffer, (unsigned char *)entry[0] + p->sourceBaseOffset, entry[1]);
            p->state = 4;
        }
    } else if (p->state == 8) {
        if (g_assetAsyncTransferBusy_Metropolis == 0)
            p->state = 1;
    } else if (p->state == 4) {
        if (g_assetAsyncTransferBusy_Metropolis == 0) {
            if (p->decompressedDestination != 0)
                assetDecompressWadPayload_Metropolis(
                    p->transferBuffer, p->decompressedDestination);
            p->state = 2;
        }
    }
    return 1;
}

/* uiInitRadarImageProvider_Metropolis  10 instructions
 * proposed : uiInitRadarImageProvider  == uiInitRadarImageProvider_Metropolis 0x4a04d8
 * contract : (void *provider) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : provider is unchecked
 * evidence : writes state 1, vtable 0x2439a8, and zeroes +8/+c/+10
 */
void *uiInitRadarImageProvider_Metropolis(void *provider)
{
    UiRadarImageProvider *p = (UiRadarImageProvider *)provider;
    p->state = 1;
    p->vtable = g_uiRadarProviderVtable_Metropolis;
    p->frame = 0;
    p->source = 0;
    p->decompressedDestination = 0;
    return provider;
}

/* uiRadarImageProviderLoadSourceNow_Metropolis  19 instructions
 * proposed : uiRadarImageProviderLoadSourceNow  == uiRadarImageProviderLoadSourceNow_Metropolis 0x4a0508
 * contract : (void *provider) -> int constant true
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : source/destination are unchecked when both nonnull
 * evidence : null source enters state 1; nonnull source optionally decompresses and enters state 2
 */
int uiRadarImageProviderLoadSourceNow_Metropolis(void *provider)
{
    UiRadarImageProvider *p = (UiRadarImageProvider *)provider;
    if (p->source == 0) {
        p->state = 1;
    } else {
        if (p->decompressedDestination != 0)
            assetDecompressWadPayload_Metropolis(p->source, p->decompressedDestination);
        p->state = 2;
    }
    return 1;
}

/* uiSetRadarImageProviderSource_Metropolis  12 instructions
 * proposed : uiSetRadarImageProviderSource  == uiSetRadarImageProviderSource_Metropolis 0x4a0558
 * contract : (void *provider, void *source, void *decompressedDestination) -> int boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra mislabels the third argument as ownsSource; load passes it to decompression
 * evidence : only states 1/2 accept and store +c source and +0x10 destination
 */
int uiSetRadarImageProviderSource_Metropolis(
    void *provider, void *source, void *decompressedDestination)
{
    UiRadarImageProvider *p = (UiRadarImageProvider *)provider;
    if (p->state != 1 && p->state != 2)
        return 0;
    p->decompressedDestination = decompressedDestination;
    p->source = source;
    return 1;
}
