/* Mode-four carousel initialization, streaming, update, and render controller
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Mode4PageRecord {
    int field[10];
} Mode4PageRecord;

typedef struct Mode4TransferRecord {
    unsigned int offset;
    int size;
} Mode4TransferRecord;

extern Mode4PageRecord mode4PageCarouselPageTable_Metropolis[32];       /* 0x258c50 */
extern int mode4PageCarouselPageCount_Metropolis;                      /* 0x259150 */
extern unsigned int *mode4PageCarouselIndexBuffer_Metropolis;
extern unsigned int *mode4PageCarouselTextureBuffer0_Metropolis;
extern unsigned int *mode4PageCarouselTextureBuffer1_Metropolis;
extern short mode4PageCarouselTextureSlot_Metropolis;                  /* 0x2588dc */
extern short mode4PageCarouselStreamAssetIndex_Metropolis;             /* 0x2588de */
extern short mode4PageCarouselFrameCounter_Metropolis;                 /* 0x2588e0 */
extern short mode4PageCarouselPageIndex_Metropolis;                    /* 0x2588e2 */
extern short mode4PageCarouselEntryOffset_Metropolis;                  /* 0x2588e4 */
extern short mode4PageCarouselNeedsRenderUpload_Metropolis;            /* 0x2588e6 */
extern short mode4PageCarouselState_Metropolis;                        /* 0x2588e8 */
extern int mode4PageCarouselDelayTicks_Metropolis;                     /* 0x2588ec */
extern int mode4PageCarouselDelayStride_Metropolis;                    /* 0x258c30 */
extern int mode4PageCarouselDelayBase_Metropolis;                      /* 0x258c34 */
extern float g_mode4PageCarouselWidthScale_Metropolis;                 /* 0x258c38 */
extern float g_mode4PageCarouselFadeWindow_Metropolis;                 /* 0x258c3c */
extern int g_mode4PageCarouselTrailCount_Metropolis;                   /* 0x258c40 */
extern float g_mode4PageCarouselTrailStep_Metropolis;                  /* 0x258c44 */
extern int g_mode4PageCarouselWindowStyle_Metropolis;                  /* 0x258c48 */
extern float g_mode4PageCarouselBrightness_Metropolis;                 /* 0x248050 */
extern int g_mode4PageCarouselTextFadeTicks_Metropolis;                /* 0x242610 */
extern unsigned char g_mode4PageCarouselModeRequestIssued_Metropolis;  /* 0x242614 */
extern unsigned int g_modeOverlayPromptFlags_Metropolis;               /* 0x24057c */
extern int g_renderViewportWidth_Metropolis;                           /* 0x240480 */
extern short g_assetAsyncTransferState_Metropolis;                     /* 0x2257e4 */
extern unsigned char *g_modePrimaryContext_Metropolis;                 /* 0x2412e4 */
extern unsigned int g_levelStreamFlags_Metropolis;                     /* 0x1a4cec */
extern unsigned char g_mode4PageCarouselIndexAssetSelector_Metropolis; /* 0x1a5a47 */
extern unsigned char *g_assetArchiveDataBase_Metropolis;               /* 0x1f1214 */
extern Mode4TransferRecord g_mode4PageCarouselIndexTransfers_Metropolis[]; /* 0x1f17d0 */
extern Mode4TransferRecord g_mode4PageCarouselTextureTransfers_Metropolis[13]; /* 0x1f1800 */
extern unsigned int g_mode4PageCarouselTextureDestination_Metropolis;  /* 0x1fc5d4 */
extern unsigned char g_levelStreamQueue_Metropolis[];                  /* 0x25b7c0 */

extern int vaModeRequestChange_Metropolis(
    int mode, int push, int argA, int argB, unsigned char *ackFlag);
extern int vaModePeekStackedMode_Metropolis(void);
extern void vaModePopStackedChange_Metropolis(int argA, int argB);
extern void mode4PageCarouselRegisterPage_Metropolis(
    int f0, int f1, int f2, int f3, int f4, int f5,
    int f6, int f7, int f8, int f9, unsigned int index);
extern void mode4PageCarouselRelocateAssetTable_Metropolis(void);
extern void assetStartAsyncTransfer_Metropolis(
    void *destination, const void *source, int size);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern void dampFloatTowardTarget_Metropolis(
    float target, float rate, float *value);
extern int mode4PageCarouselTickDelay_Metropolis(void);
extern void mode4PageCarouselAdvanceOrExit_Metropolis(void);
extern int levelStreamQueuePush_Metropolis(void *queue, int level);
extern void levelStreamQueueDispatchNext_Metropolis(void *queue);
extern int modeIsCurrentOrPendingLevelStreamFade_Metropolis(void);
extern void soundUpdateListenerAndBackend_Metropolis(void);
extern void vaSetupGifPaging_Metropolis(int mode);
extern unsigned long long mode4PageCarouselUploadTextureRect_Metropolis(
    unsigned int sourceAddress, unsigned int destinationAddress,
    int width, int height);
extern void mode4PageCarouselDrawCurrentHeader_Metropolis(void);
extern void mode4PageCarouselDrawTextEntry_Metropolis(float blend, int lineIndex);
extern void mode4PageCarouselDrawAnimatedEntry_Metropolis(float blend, int entryIndex);
extern void vaDoGifPaging_Metropolis(void);
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);

/* Raw field-nine values are kept here. RegisterPage converts each to value*45+240. */
static const int mode4PageSeeds[28][10] = {
    {7873, 7874, 7995,  1, 40,  80, 1, 10,  32,  0},
    {8094, 8095, 8096,  2, 40,  80, 0,  2, 130,  2},
    {   0, 7996, 7996,  3,  0, 160, 0,  1, 100,  1},
    {7997, 7998, 8001,  4, 40,  80, 0,  4,  80,  5},
    {8002, 8003, 8005,  5, 40,  80, 0,  3, 104,  4},
    {8002, 8006, 8006,  6, 40,  80, 0,  1, 200,  5},
    {8007, 8008, 8009,  7, 40,  80, 0,  2,  84,  2},
    {8010, 8011, 8015,  8, 40,  80, 0,  2, 160,  1},
    {8016, 8017, 8021,  9, 40,  80, 0,  5,  64,  6},
    {8016, 8022, 8023, 10, 40,  80, 0,  2, 160,  6},
    {8016, 8024, 8026, 11, 40,  80, 0,  1, 300, 10},
    {8027, 8028, 8032, 12, 40,  80, 0,  5,  56,  6},
    {8027, 8033, 8033, 13, 40,  80, 0,  1, 200,  9},
    {8027, 8034, 8037, 14, 40,  80, 0,  4,  56,  4},
    {8027, 8038, 8038, 15, 40,  80, 0,  1, 200,  6},
    {8027, 8039, 8041, 16, 40,  80, 0,  3,  84,  3},
    {8027, 8042, 8042, 17, 40,  80, 0,  1, 200,  4},
    {8027, 8043, 8046, 18, 40,  80, 0,  4,  56,  4},
    {8103, 8104, 8117, 19, 40,  80, 0,  2, 150,  5},
    {8097, 8098, 8102, 20, 40,  80, 0,  5,  56,  5},
    {   0, 8048, 8048, 21,  0, 160, 0,  1, 100,  1},
    {   0, 8140, 8140, 22,  0, 160, 0,  1, 100,  1},
    {   0, 8047, 8047, 23,  0, 160, 0,  1, 100,  1},
    {   0, 8118, 8118, 24,  0, 160, 0,  1, 100,  1},
    {   0, 8120, 8120, 25,  0,  80, 0,  1, 200,  6},
    {8121, 8122, 8137, 26, 40,  80, 0,  5,  56,  5},
    {8121, 8138, 8139, 27, 40,  80, 0,  2, 150,  9},
    {   0, 8141, 8141, 28,  0,  80, 0,  1, 200,  6}
};

static unsigned int *mode4TextureBuffer(int slot)
{
    return slot != 0 ? mode4PageCarouselTextureBuffer1_Metropolis
                     : mode4PageCarouselTextureBuffer0_Metropolis;
}

static void mode4StartTextureTransfer(void)
{
    Mode4TransferRecord *transfer =
        &g_mode4PageCarouselTextureTransfers_Metropolis[
            mode4PageCarouselStreamAssetIndex_Metropolis];
    assetStartAsyncTransfer_Metropolis(
        mode4TextureBuffer(mode4PageCarouselTextureSlot_Metropolis),
        g_assetArchiveDataBase_Metropolis + transfer->offset,
        transfer->size);
}

/* mode4PageCarouselUpdate  652 instructions
 * contract : () -> void; initializes 28 carousel pages, pipelines thirteen texture streams across two buffers, advances page timing, fades the overlay, and exits through stack-pop or level-stream paths
 * confidence: high -- all 28 eleven-lane page registrations, state transitions, async gates, two-buffer/index wrap, timer results, damping lanes, exit conditions, five-lane mode requests, and sound-update placement are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the active context pointer is dereferenced without a null check; state zero's retail registration sequence is fully unrolled
 *
 * Ghidra reduced every page registration to an argumentless call. Retail passes
 * ten record fields in `$a0..$t3` plus two stack words, followed by the page
 * index in a third stack word. The literal table above preserves the exact 28
 * call payloads and order. `dampFloatTowardTarget` also has a hidden second
 * float lane: target zero, rate 1/15, and the brightness pointer in `$a0`.
 * Every `vaModeRequestChange` below has a fifth null acknowledge-pointer lane.
 */
void mode4PageCarouselUpdate_Metropolis(void)
{
    g_mode4PageCarouselModeRequestIssued_Metropolis = 0;
    if ((g_modeOverlayPromptFlags_Metropolis & 1) != 0) {
        g_mode4PageCarouselModeRequestIssued_Metropolis = 1;
        vaModeRequestChange_Metropolis(4, 1, 1, 0, 0);
        return;
    }

    if ((unsigned int)(mode4PageCarouselState_Metropolis - 1) < 4 &&
        (*(unsigned long long *)(g_modePrimaryContext_Metropolis + 0x1A0) &
         0xF000000000ULL) != 0)
        mode4PageCarouselState_Metropolis = 5;

    switch (mode4PageCarouselState_Metropolis) {
    case 0:
        if (g_assetAsyncTransferState_Metropolis == 0) {
            unsigned int i;
            Mode4TransferRecord *transfer;
            for (i = 0; i < 28; ++i) {
                const int *p = mode4PageSeeds[i];
                mode4PageCarouselRegisterPage_Metropolis(
                    p[0], p[1], p[2], p[3], p[4], p[5],
                    p[6], p[7], p[8], p[9], i);
            }
            mode4PageCarouselStreamAssetIndex_Metropolis = 0;
            mode4PageCarouselPageCount_Metropolis = 28;
            mode4PageCarouselTextureSlot_Metropolis = 0;
            mode4PageCarouselNeedsRenderUpload_Metropolis = 0;
            mode4PageCarouselDelayTicks_Metropolis =
                vaModePeekStackedMode_Metropolis() == 3 ? 0 : 120;
            g_mode4PageCarouselWidthScale_Metropolis =
                (float)g_renderViewportWidth_Metropolis * 2.2f;
            mode4PageCarouselDelayStride_Metropolis = 10;
            mode4PageCarouselEntryOffset_Metropolis = -1;
            mode4PageCarouselDelayBase_Metropolis = 460;
            g_mode4PageCarouselFadeWindow_Metropolis = 0.10869565f;
            g_mode4PageCarouselTrailCount_Metropolis = 5;
            g_mode4PageCarouselTrailStep_Metropolis = 0.03f;
            g_mode4PageCarouselWindowStyle_Metropolis = 18;
            mode4PageCarouselPageIndex_Metropolis = -1;

            transfer = &g_mode4PageCarouselIndexTransfers_Metropolis[
                g_mode4PageCarouselIndexAssetSelector_Metropolis];
            assetStartAsyncTransfer_Metropolis(
                mode4PageCarouselIndexBuffer_Metropolis,
                g_assetArchiveDataBase_Metropolis + transfer->offset,
                transfer->size);
            mode4PageCarouselState_Metropolis = 1;
        }
        break;
    case 1:
        if (g_assetAsyncTransferState_Metropolis == 0) {
            mode4PageCarouselRelocateAssetTable_Metropolis();
            mode4PageCarouselState_Metropolis = 2;
        }
        break;
    case 2:
        mode4StartTextureTransfer();
        mode4PageCarouselState_Metropolis = 3;
        break;
    case 3:
        if (g_assetAsyncTransferState_Metropolis == 0 &&
            vaFastDecTimeInt_Metropolis(&mode4PageCarouselDelayTicks_Metropolis)) {
            short next;
            mode4PageCarouselNeedsRenderUpload_Metropolis = 1;
            mode4PageCarouselTextureSlot_Metropolis ^= 1;
            next = (short)(mode4PageCarouselStreamAssetIndex_Metropolis + 1);
            if (next > 12)
                next = (short)(mode4PageCarouselStreamAssetIndex_Metropolis - 12);
            mode4PageCarouselStreamAssetIndex_Metropolis = next;
            mode4StartTextureTransfer();
            mode4PageCarouselState_Metropolis = 4;
        }
        break;
    case 4:
        dampFloatTowardTarget_Metropolis(
            0.0f, 0.06666667f, &g_mode4PageCarouselBrightness_Metropolis);
        if (mode4PageCarouselTickDelay_Metropolis()) {
            mode4PageCarouselAdvanceOrExit_Metropolis();
            if (mode4PageCarouselState_Metropolis != 5) {
                ++mode4PageCarouselFrameCounter_Metropolis;
                if (mode4PageCarouselFrameCounter_Metropolis > 4) {
                    mode4PageCarouselFrameCounter_Metropolis = 0;
                    mode4PageCarouselState_Metropolis = 3;
                }
            }
        }
        break;
    case 5:
        if (vaModePeekStackedMode_Metropolis() == 3) {
            vaModePopStackedChange_Metropolis(0, 0);
            mode4PageCarouselState_Metropolis = 0;
        } else if (levelStreamQueuePush_Metropolis(
                       g_levelStreamQueue_Metropolis, 28)) {
            levelStreamQueueDispatchNext_Metropolis(g_levelStreamQueue_Metropolis);
            mode4PageCarouselState_Metropolis = 6;
        }
        break;
    case 6:
        if ((g_levelStreamFlags_Metropolis & 0x10000000) != 0 &&
            !modeIsCurrentOrPendingLevelStreamFade_Metropolis()) {
            vaModeRequestChange_Metropolis(3, 1, 7, 0, 0);
            mode4PageCarouselState_Metropolis = 0;
        }
        break;
    default:
        break;
    }

    soundUpdateListenerAndBackend_Metropolis();
}

/* mode4PageCarouselRender  162 instructions
 * contract : () -> void; uploads the inactive 512x416 texture, draws type-specific page entries inside one GIF page, then overlays brightness-scaled black
 * confidence: high -- inactive-buffer selection, source +0x10, upload arguments, page fields, both blend formulas, corrected draw ABIs, paging order, and plain alpha truncation are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : page index/count and both animation divisors are trusted; the upload flag remains set until update state zero explicitly clears it
 *
 * Ghidra supplied an invented second integer argument to DrawTextEntry and hid
 * its real blend in `$f12`. Retail's FCSR-dependent ROUND/FLOOR output is the
 * usual export artefact: the assembly contains one `trunc.w.s`.
 */
void mode4PageCarouselRender_Metropolis(void)
{
    if (mode4PageCarouselNeedsRenderUpload_Metropolis != 0) {
        Mode4PageRecord *page;
        int count;
        int i;

        vaSetupGifPaging_Metropolis(0);
        mode4PageCarouselUploadTextureRect_Metropolis(
            (unsigned int)(mode4TextureBuffer(
                mode4PageCarouselTextureSlot_Metropolis ^ 1) + 4),
            g_mode4PageCarouselTextureDestination_Metropolis, 512, 416);
        mode4PageCarouselDrawCurrentHeader_Metropolis();

        page = &mode4PageCarouselPageTable_Metropolis[
            mode4PageCarouselPageIndex_Metropolis];
        count = page->field[7];
        if (page->field[6] == 0) {
            for (i = 0; i < count; ++i) {
                float blend;
                if (mode4PageCarouselDelayTicks_Metropolis <
                    g_mode4PageCarouselTextFadeTicks_Metropolis) {
                    blend = (float)mode4PageCarouselDelayTicks_Metropolis /
                        (float)g_mode4PageCarouselTextFadeTicks_Metropolis;
                } else if (page->field[9] -
                               g_mode4PageCarouselTextFadeTicks_Metropolis <
                           mode4PageCarouselDelayTicks_Metropolis) {
                    blend = (float)(page->field[9] -
                                    mode4PageCarouselDelayTicks_Metropolis) /
                        (float)g_mode4PageCarouselTextFadeTicks_Metropolis;
                } else {
                    blend = 1.0f;
                }
                mode4PageCarouselDrawTextEntry_Metropolis(blend, i);
            }
        } else if (page->field[6] >= 0 && page->field[6] < 3) {
            for (i = 0; i < count; ++i) {
                float blend = 1.0f -
                    ((float)mode4PageCarouselDelayTicks_Metropolis -
                     (float)(count - (i + 1)) *
                         (float)mode4PageCarouselDelayStride_Metropolis) /
                    (float)mode4PageCarouselDelayBase_Metropolis;
                mode4PageCarouselDrawAnimatedEntry_Metropolis(blend, i);
            }
        }
        vaDoGifPaging_Metropolis();
    }

    vaDrawScreenOverlay_Metropolis(
        0, 0, 0, (int)(g_mode4PageCarouselBrightness_Metropolis * 128.0f));
}
