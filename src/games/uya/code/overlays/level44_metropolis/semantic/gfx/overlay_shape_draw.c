/* Overlay shape-list orchestration and GIF-chain patching (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                /* 0x249150 */
extern short g_gfxDisplayWidth_Metropolis;                              /* 0x228850 */
extern short g_gfxDisplayHeight_Metropolis;                             /* 0x228852 */
extern unsigned char g_gfxOverlaySwapSides_Metropolis;                  /* 0x241477 */
extern float g_gfxOverlayScreenCenter_Metropolis[2];                    /* 0x248f50 */
extern int g_gfxOverlayShapeVertexCount_Metropolis;                     /* 0x248f60 */
extern int g_gfxOverlaySideColor0_Metropolis;                           /* 0x243ef0 */
extern int g_gfxOverlaySideColor1_Metropolis;                           /* 0x243ef4 */
extern int g_gfxGsZbufRegisterSource_Metropolis;                        /* 0x1fc5d4 */
extern unsigned char g_gfxOverlayGifState_Metropolis[];                 /* 0x3b7e20 */
extern void gfxEmitOverlayFullscreenMask_Metropolis(void);
extern void gfxOverlayBuildShapeBasisFromVector_Metropolis(float scale, const float *direction);
extern void *gfxOverlayBuildShapeRecordVertices_Metropolis(void *record);
extern void gfxOverlayTranslateShapeVertices_Metropolis(const float *a, const float *b);
extern void gfxProjectOverlayShapeNoClip_Metropolis(void *scratch, int count);
extern unsigned int gfxProjectOverlayShapeWithClipTest_Metropolis(void *scratch, int count);
extern void gfxEmitOverlayShapeStripUnclipped_Metropolis(int side, unsigned long long color);
extern void gfxEmitOverlayShapeEdgeStrip_Metropolis(int side, unsigned long long color);
extern void gfxEmitOverlayShapeClippedStrip_Metropolis(unsigned long long color);
extern void vaVU0_addGSRegister_Metropolis(unsigned int reg, unsigned long long value);
extern void gfxEmitOverlayFullscreenRestore_Metropolis(unsigned long long rgba);

static void emitOverlayRef(unsigned int source, unsigned int qwc)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = 0x30000000 | qwc;
    packet[1] = source;
    packet[2] = 0x13000000;
    packet[3] = 0x50000000 | qwc;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}

/* gfxDrawOverlayShapePacketList  214 instructions
 * contract : (packetList) -> void; draws chained shape records through the overlay projection/strip pipeline and restores GS state
 * confidence: high -- fixed refs, packet/header layouts, vectors, side swap, dispatch, clip paths, backpatch arithmetic, and restores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : projection/translation/edge workers are VU/COP2 declines and the unclipped emitter is hand-written; all list fields are trusted
 */
void gfxDrawOverlayShapePacketList_Metropolis(void *packetList)
{
    unsigned int *payloadTag;
    unsigned char *packet = (unsigned char *)packetList;
    int firstSide;
    int secondSide;

    gfxEmitOverlayFullscreenMask_Metropolis();
    emitOverlayRef(0x1A41E0, 7);
    emitOverlayRef((unsigned int)g_gfxOverlayGifState_Metropolis, 3);
    payloadTag = g_renderGifPacketCursor_Metropolis;
    g_renderGifPacketCursor_Metropolis += 4;
    g_gfxOverlayScreenCenter_Metropolis[1] = ((int)g_gfxDisplayHeight_Metropolis >> 1) - 0x800;
    g_gfxOverlayScreenCenter_Metropolis[0] = ((int)g_gfxDisplayWidth_Metropolis >> 1) - 0x800;

    if (g_gfxOverlaySwapSides_Metropolis == 0) {
        firstSide = 1;
        secondSide = 2;
    } else {
        firstSide = 2;
        secondSide = 1;
    }

    while (*(int *)packet != 0) {
        unsigned char *record = packet + 0x30;
        float plane0[4];
        float plane1[4];
        int i;

        gfxOverlayBuildShapeBasisFromVector_Metropolis(1000.0f, (float *)(packet + 0x20));
        plane0[0] = plane1[0] = *(float *)(packet + 0x10);
        plane0[1] = plane1[1] = *(float *)(packet + 0x14);
        plane0[2] = plane1[2] = *(float *)(packet + 0x18);
        plane0[3] = -*(float *)(packet + 8) - *(float *)(packet + 0x0C);
        plane1[3] = -*(float *)(packet + 8) + *(float *)(packet + 0x0C);

        for (i = 0; i < *(int *)packet; ++i) {
            unsigned int clipMask;
            record = (unsigned char *)gfxOverlayBuildShapeRecordVertices_Metropolis(record);
            gfxOverlayTranslateShapeVertices_Metropolis(plane0, plane1);
            if (*(int *)(packet + 4) == 0) {
                gfxProjectOverlayShapeNoClip_Metropolis(
                    (void *)0x70000000, g_gfxOverlayShapeVertexCount_Metropolis);
                clipMask = 0;
            } else {
                clipMask = gfxProjectOverlayShapeWithClipTest_Metropolis(
                    (void *)0x70000000, g_gfxOverlayShapeVertexCount_Metropolis);
            }

            if (clipMask == 0) {
                gfxEmitOverlayShapeStripUnclipped_Metropolis(
                    firstSide, (unsigned long long)(long long)g_gfxOverlaySideColor1_Metropolis);
                gfxEmitOverlayShapeStripUnclipped_Metropolis(
                    secondSide, (unsigned long long)(long long)g_gfxOverlaySideColor0_Metropolis);
            } else {
                gfxEmitOverlayShapeEdgeStrip_Metropolis(
                    firstSide, (unsigned long long)(long long)g_gfxOverlaySideColor1_Metropolis);
                gfxEmitOverlayShapeEdgeStrip_Metropolis(
                    secondSide, (unsigned long long)(long long)g_gfxOverlaySideColor0_Metropolis);
                if ((clipMask & 0x20) != 0)
                    gfxEmitOverlayShapeClippedStrip_Metropolis(
                        (unsigned long long)(long long)g_gfxOverlaySideColor0_Metropolis);
            }
        }
        packet = record;
    }

    {
        int qwordCount = (int)(g_renderGifPacketCursor_Metropolis - payloadTag) / 4 - 1;
        if (qwordCount < 1) {
            g_renderGifPacketCursor_Metropolis -= 4;
        } else {
            payloadTag[0] = (unsigned int)qwordCount | 0x10000000;
            payloadTag[1] = 0;
            payloadTag[2] = 0;
            payloadTag[3] = (unsigned int)qwordCount | 0x50000000;
        }
    }

    vaVU0_addGSRegister_Metropolis(
        0x4C, (g_gfxGsZbufRegisterSource_Metropolis >> 13) | 0x80000);
    vaVU0_addGSRegister_Metropolis(0x42, 0x2000000064ULL);
    gfxEmitOverlayFullscreenRestore_Metropolis(0);
    vaVU0_addGSRegister_Metropolis(0x47, 0x5360B);
    vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044ULL);
}
