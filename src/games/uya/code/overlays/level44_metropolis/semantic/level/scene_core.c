/* Core scene-package decompression, relocation, and render-state publication
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float g_levelSceneUnitScalars_Metropolis[2];                    /* 0x248050 */
extern int g_levelSceneZeroSlots_Metropolis[2];                        /* 0x248058 */
extern int g_gfxFrameDmaBufferSize_Metropolis;                         /* 0x249158 */
extern unsigned int g_levelMemoryLayout_Metropolis[];                  /* 0x25b940 */
extern int g_gsTextureAllocationCursor_Metropolis;                     /* 0x240470 */
extern int g_gsTextureAllocationLimit_Metropolis;                      /* 0x240474 */
extern int g_levelInitialTextureAllocationBase_Metropolis;             /* 0x1fc5f0 */
extern short g_levelSelectedPackageIndex_Metropolis;                   /* 0x1fc4ee */
extern int g_levelPackageTransferOffsets_Metropolis[];                 /* 0x1f1e38 */
extern int g_levelPackageTransferSizes_Metropolis[];                   /* 0x1f1e3c */
extern int g_levelPackageTransferBase_Metropolis;                      /* 0x1f1e04 */
extern unsigned int *g_levelRuntimeHeader_Metropolis;                  /* layout +0x18 */
extern unsigned char *g_levelRuntimePayloadEnd_Metropolis;             /* layout +0x48 */
extern unsigned int g_levelHeaderFlags_Metropolis;
extern int g_levelResourceBankCount_Metropolis;
extern unsigned char *g_levelResourceBankRuntimePtrs_Metropolis[];     /* 0x270af0 */
extern int g_mobyLoadedClassCount_Metropolis;
extern unsigned char g_mobyFallbackClassResourceGlobals_Metropolis[]; /* 0x264d00 */
extern unsigned char g_mobyFallbackClassRecord_Metropolis[];           /* 0x242e90 */
extern unsigned long long g_mobyFallbackClassResourcePage_Metropolis;  /* 0x1fc4f8 */
extern int g_mobyClassResourcePageByMClass_Metropolis[];               /* 0x2712f0 */
extern void *g_levelTerrainPayload_Metropolis;                          /* 0x25b95c */
extern unsigned char *g_levelRuntimeResourceBase_Metropolis;           /* 0x248084 */
extern unsigned long long g_levelFrameTexGsState_Metropolis[3];        /* 0x248470 */
extern unsigned char g_levelRuntimeClear100_Metropolis[];              /* 0x262a80 */
extern unsigned char g_levelRuntimeClear180_Metropolis[];              /* 0x262b80 */
extern unsigned char g_levelRuntimeClear400_Metropolis[];              /* 0x262680 */
extern unsigned char g_levelRuntimeSeed40_Metropolis[];                /* 0x244010 */
extern unsigned int g_levelHeaderRuntimeWord_Metropolis;               /* 0x2459b8 */
extern int g_levelRuntimeArenaStart_Metropolis;                         /* 0x248808 */
extern int g_levelRuntimeArenaState_Metropolis;                         /* 0x24880c */
extern int g_levelRuntimeArenaLimit_Metropolis;                         /* 0x248810 */
extern int g_levelRuntimeArenaTail_Metropolis;                          /* 0x248814 */
extern int g_levelRuntimeArenaMirror_Metropolis;                        /* 0x25b9a4 */
extern unsigned char g_levelRuntimeClear200_Metropolis[];              /* 0x292780 */
extern unsigned int g_levelHeaderRuntimeWord98_Metropolis;             /* 0x2459c0 */
extern int g_screenClearR_Metropolis;                                  /* 0x259bdc */
extern int g_screenClearG_Metropolis;                                  /* 0x259be0 */
extern int g_screenClearB_Metropolis;                                  /* 0x259be4 */
extern int g_screenClearPacked0_Metropolis;                            /* 0x259bd0 */
extern int g_screenClearPacked1_Metropolis;                            /* 0x259bd4 */
extern int g_screenClearPacked2_Metropolis;                            /* 0x259bd8 */
extern float g_screenLayout0_Metropolis;                               /* 0x2480e8 */
extern float g_screenLayout1_Metropolis;                               /* 0x2480ec */
extern float g_screenLayout2_Metropolis;                               /* 0x2480f0 */
extern float g_screenLayout3_Metropolis;                               /* 0x2480f4 */
extern unsigned char g_screenPackedByte0_Metropolis;                   /* 0x2480e4 */
extern unsigned char g_screenPackedByte1_Metropolis;                   /* 0x2480e5 */
extern unsigned char g_screenPackedByte2_Metropolis;                   /* 0x2480e6 */
extern float g_screenLayoutMirror0_Metropolis;                         /* 0x259ba8 */
extern float g_screenLayoutMirror1_Metropolis;                         /* 0x259bac */
extern float g_screenLayoutMirror2_Metropolis;                         /* 0x259bb8 */
extern float g_screenLayoutMirror3_Metropolis;                         /* 0x259bbc */
extern int g_renderViewportScratch_Metropolis;                         /* 0x24a490 */
extern int g_levelRuntimeTailBase_Metropolis;                           /* layout +0x68 */
extern float g_levelFarClipDistance_Metropolis;                        /* 0x249050 */
extern int g_levelViewportWidth_Metropolis;                            /* 0x248610 */
extern int g_levelRuntimeCapacity_Metropolis;                          /* 0x248818 */
extern int g_renderScreenBaseX_Metropolis;                             /* 0x1fc604 */
extern int g_renderScreenBaseY_Metropolis;                             /* 0x1fc5f0 */

extern void levelInitMemoryLayout_Metropolis(void);
extern void renderInitScreenProjectionDefaults_Metropolis(void);
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void func_0x00195ae8(void);
extern void assetRunImmediateTransferPump_Metropolis(void *, void *, int);
extern void renderStepBlackFadeFrames_Metropolis(int);
extern void func_0x00194b28(int);
extern void func_0x001264e0(int);
extern int assetDecompressWadPayload_Metropolis(void *, void *);
extern void levelLoadUploadTexturePages_Metropolis(void *, int, int, void *);
extern void levelLoadRelocateViewGeometry_Metropolis(void *);
extern void mobyRegisterClassRecord_Metropolis(void *, void *, void *, int);
extern void levelLoadRelocateTerrainPackets_Metropolis(void *, void *);
extern void levelLoadRelocateTextureDictionary_Metropolis(void *, void *, void *, int);
extern void levelLoadBuildFrameTexTable_Metropolis(void *, int);
extern void memClearBlock16_Metropolis(void *, int);
extern void memCopyBlock16_Metropolis(void *, const void *, int);
extern void renderSetScreenClearRgb_Metropolis(int, int, int);
extern void renderFinishViewportPass_Metropolis(int);
extern void renderResetPerFrameToggles_Metropolis(void);

static int levelSceneCorePlzcw(unsigned int value)
{
    unsigned int bits = (value & 0x80000000U) ? ~value : value;
    int count = 0;
    int bit;
    for (bit = 31; bit >= 0 && ((bits >> bit) & 1) == 0; --bit)
        ++count;
    return count - 1;
}

/* levelLoadSceneCore  380 instructions
 * contract : () -> void; transfers and decompresses the selected scene package, relocates every enabled resource family, registers classes, and publishes the runtime/render arenas
 * confidence: high -- transfer index, payload bases, all flag branches, bank/class strides, GS-state bit packing, clears, optional display block, and terminal arena values are proven
 * matchable: NO -- resource-bank page selection uses MMI `plzcw`
 * risks    : header counts, offsets, class ids, bank counts, and destination arrays are trusted; fallback classes share mutable globals; malformed packages can relocate arbitrary pointers
 */
void levelLoadSceneCore_Metropolis(int unused0, int unused1)
{
    unsigned int *header;
    unsigned char *payloadBase;
    unsigned char *payloadEnd;
    int decompressedBytes;
    int i;

    (void)unused0;
    (void)unused1;

    /* Retail starts the counter at zero and loops while the decremented value
       is nonnegative, so this deliberately initializes exactly two slots. */
    for (i = 0; i >= -1; --i) {
        g_levelSceneUnitScalars_Metropolis[-i] = 1.0f;
        g_levelSceneZeroSlots_Metropolis[-i] = 0;
    }
    g_gfxFrameDmaBufferSize_Metropolis = 0x100000;
    levelInitMemoryLayout_Metropolis();
    g_gsTextureAllocationCursor_Metropolis = g_levelInitialTextureAllocationBase_Metropolis;
    g_gsTextureAllocationLimit_Metropolis = g_levelInitialTextureAllocationBase_Metropolis;
    renderInitScreenProjectionDefaults_Metropolis();
    renderRefreshProjectionScalars_Metropolis();
    gfxResetFrameDmaDoubleBuffer_Metropolis();

    func_0x00195ae8();
    assetRunImmediateTransferPump_Metropolis(
        (unsigned char *)g_levelRuntimeHeader_Metropolis + 0x100000,
        (void *)(g_levelPackageTransferBase_Metropolis +
            g_levelPackageTransferOffsets_Metropolis[g_levelSelectedPackageIndex_Metropolis * 2]),
        g_levelPackageTransferSizes_Metropolis[g_levelSelectedPackageIndex_Metropolis * 2]);
    func_0x00195ae8();
    renderStepBlackFadeFrames_Metropolis(6);
    func_0x00195ae8();
    func_0x00194b28(0);
    func_0x00195ae8();
    func_0x001264e0(0);
    decompressedBytes = assetDecompressWadPayload_Metropolis(
        (unsigned char *)g_levelRuntimeHeader_Metropolis + 0x100000,
        g_levelRuntimeHeader_Metropolis);
    func_0x001264e0(0);
    func_0x00195ae8();

    header = g_levelRuntimeHeader_Metropolis;
    payloadBase = (unsigned char *)header + header[2];
    payloadEnd = (unsigned char *)header + decompressedBytes;
    g_levelRuntimePayloadEnd_Metropolis = payloadEnd;
    g_levelHeaderFlags_Metropolis = header[0];
    levelLoadUploadTexturePages_Metropolis(
        (unsigned char *)header + header[1], header[4], 0,
        (unsigned char *)header + header[5]);

    if ((g_levelHeaderFlags_Metropolis & 4) != 0) {
        unsigned int count = header[14];
        unsigned int *bank = (unsigned int *)((unsigned char *)header + header[15]);
        g_levelResourceBankCount_Metropolis = (int)count;
        for (i = 0; i < (int)count; ++i, bank += 4) {
            int pageShift = 30 - levelSceneCorePlzcw((unsigned int)*(unsigned short *)(bank + 1));
            g_levelResourceBankRuntimePtrs_Metropolis[i] =
                payloadBase + header[23] + bank[0] +
                (int)((unsigned int)pageShift << 28);
        }
    }
    if ((g_levelHeaderFlags_Metropolis & 1) != 0)
        levelLoadRelocateViewGeometry_Metropolis(payloadBase + header[9]);
    func_0x00195ae8();

    if ((g_levelHeaderFlags_Metropolis & 4) != 0) {
        int *entry = (int *)((unsigned char *)header + header[12]);
        g_mobyLoadedClassCount_Metropolis = 0;
        /* The bound is reloaded after every registration call. */
        for (i = 0; i < (int)header[10]; ++i, entry += 8) {
            void *record = entry[0] == 0 ? 0 : payloadBase + entry[0];
            if (entry[1] == 0xD54)
                continue;
            if (entry[2] == 0) {
                mobyRegisterClassRecord_Metropolis(record,
                    (unsigned char *)header + header[15], entry + 4, entry[1]);
            } else {
                *(unsigned long long *)(g_mobyFallbackClassResourceGlobals_Metropolis + 0) =
                    g_mobyFallbackClassResourcePage_Metropolis;
                *(unsigned long long *)(g_mobyFallbackClassResourceGlobals_Metropolis + 8) =
                    0x0000FFA0000000E0ULL;
                *(unsigned long long *)(g_mobyFallbackClassResourceGlobals_Metropolis + 16) =
                    0x0040000400004000ULL;
                mobyRegisterClassRecord_Metropolis(record, 0,
                    g_mobyFallbackClassRecord_Metropolis, entry[1]);
                g_mobyClassResourcePageByMClass_Metropolis[
                    g_mobyLoadedClassCount_Metropolis - 1] = 0xFFFC0000;
            }
        }
    }
    func_0x00195ae8();

    if ((g_levelHeaderFlags_Metropolis & 2) != 0) {
        g_levelTerrainPayload_Metropolis = payloadBase + header[6];
        levelLoadRelocateTerrainPackets_Metropolis(
            g_levelTerrainPayload_Metropolis, (unsigned char *)header + header[8]);
    }
    if ((g_levelHeaderFlags_Metropolis & 0x10) != 0)
        levelLoadRelocateTextureDictionary_Metropolis(
            (unsigned char *)header + header[16], payloadBase + header[24],
            (unsigned char *)header + header[18], header[17]);
    g_levelRuntimeResourceBase_Metropolis = payloadBase + header[25];
    levelLoadBuildFrameTexTable_Metropolis(
        (unsigned char *)header + header[20], header[19]);

    g_levelFrameTexGsState_Metropolis[0] =
        0x80000005C0000000ULL | 0x1DB08000ULL |
        (unsigned int)((g_renderScreenBaseX_Metropolis + header[21] * 4) >> 8) |
        ((unsigned long long)(unsigned int)
            ((g_renderScreenBaseY_Metropolis + header[22]) >> 8) << 37);
    g_levelFrameTexGsState_Metropolis[1] = 0x0000FFA0000000E0ULL;
    g_levelFrameTexGsState_Metropolis[2] = 0x0040000400004000ULL;
    memClearBlock16_Metropolis(g_levelRuntimeClear100_Metropolis, 0x100);
    memClearBlock16_Metropolis(g_levelRuntimeClear180_Metropolis, 0x180);
    memClearBlock16_Metropolis(g_levelRuntimeClear400_Metropolis, 0x400);
    memCopyBlock16_Metropolis(g_levelRuntimeClear400_Metropolis,
        g_levelRuntimeSeed40_Metropolis, 0x40);

    if ((g_levelHeaderFlags_Metropolis & 8) != 0) {
        g_levelHeaderRuntimeWord_Metropolis = header[26];
        g_gfxFrameDmaBufferSize_Metropolis -= 0x60000;
    }
    g_levelRuntimeArenaStart_Metropolis = (int)(payloadEnd + 0x400);
    g_levelRuntimeArenaMirror_Metropolis = (int)(payloadEnd + 0x400);
    g_levelRuntimeArenaLimit_Metropolis = -1;
    g_levelRuntimeArenaState_Metropolis = 0;
    g_levelRuntimeArenaTail_Metropolis = 0;
    memClearBlock16_Metropolis(g_levelRuntimeClear200_Metropolis, 0x200);
    g_levelHeaderRuntimeWord98_Metropolis = header[38];

    if (header[37] != 0) {
        int *display = (int *)((unsigned char *)header + header[37]);
        g_screenClearR_Metropolis = display[0];
        g_screenClearG_Metropolis = display[1];
        g_screenClearB_Metropolis = display[2];
        g_screenClearPacked0_Metropolis = display[3];
        g_screenClearPacked1_Metropolis = display[4];
        g_screenClearPacked2_Metropolis = display[5];
        g_screenLayout0_Metropolis = *(float *)(display + 6);
        g_screenLayout1_Metropolis = *(float *)(display + 7);
        g_screenLayout2_Metropolis = *(float *)(display + 8);
        g_screenLayout3_Metropolis = *(float *)(display + 9);
        g_screenPackedByte0_Metropolis = (unsigned char)g_screenClearPacked0_Metropolis;
        g_screenPackedByte1_Metropolis = (unsigned char)g_screenClearPacked1_Metropolis;
        g_screenPackedByte2_Metropolis = (unsigned char)g_screenClearPacked2_Metropolis;
        g_screenLayoutMirror0_Metropolis = g_screenLayout0_Metropolis;
        g_screenLayoutMirror1_Metropolis = g_screenLayout1_Metropolis;
        g_screenLayoutMirror2_Metropolis = g_screenLayout2_Metropolis;
        g_screenLayoutMirror3_Metropolis = g_screenLayout3_Metropolis;
        renderSetScreenClearRgb_Metropolis(
            g_screenClearR_Metropolis, g_screenClearG_Metropolis, g_screenClearB_Metropolis);
        g_renderViewportScratch_Metropolis = 0;
        renderFinishViewportPass_Metropolis(0);
    }
    renderResetPerFrameToggles_Metropolis();
    g_levelRuntimeTailBase_Metropolis = (int)(payloadEnd + 0x20400);
    g_levelFarClipDistance_Metropolis = 983040.0f;
    g_levelViewportWidth_Metropolis = 960;
    g_levelRuntimeCapacity_Metropolis = 0x7D0000;
}
