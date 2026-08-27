/* Dynamic-model opaque/alpha list orchestration (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                /* 0x249150 */
extern volatile unsigned int g_gfxDynamicSpecialDmaMask_Metropolis;     /* 0x245d30 */
extern unsigned int g_gfxGsFrameRegisterSource_Metropolis;              /* 0x1fc5d8 */
extern void gfxCullDynamicModelSegments_Metropolis(
    void *segments, int count, unsigned char *culled);
extern void gfxPrepareDynamicModelVuTransform_Metropolis(void);
extern unsigned int gfxTransformDynamicModelVertices_Metropolis(
    void *source, void *scratch, int vertexCount);
extern void gfxEmitDynamicModelOpaqueTriangles_Metropolis(
    int triangleCount, void *indices, void *attributes, void *scratch);
extern void gfxEmitDynamicModelAlphaTriangles_Metropolis(
    int triangleCount, void *indices, void *attributes, void *scratch);
extern void vaVU0_addGSRegister_Metropolis(unsigned int reg, unsigned long long value);

static void emitDynamicStateReference(unsigned int source)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = 0x30000007;
    packet[1] = source;
    packet[2] = 0;
    packet[3] = 0x50000007;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}

/* gfxDrawDynamicModelOpaqueList  106 instructions
 * contract : (list) -> void; culls/transforms visible segments, emits opaque triangles, and marks special-state DMA use
 * confidence: high -- nonzero/positive count split, state choice, scratch layouts, segment fields, live count reload, and flag rule are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : three per-segment workers are VU/COP2 declines; list pointers/counts/offsets are unchecked
 */
void gfxDrawDynamicModelOpaqueList_Metropolis(void *modelList)
{
    unsigned char *list = (unsigned char *)modelList;
    unsigned char *segment = list + 0x10;
    unsigned char *culled = (unsigned char *)0x70003F00;
    unsigned int mode;
    int emitted = 0;
    int i;

    if (*(short *)list == 0) return;
    gfxCullDynamicModelSegments_Metropolis(segment, *(short *)list, culled);
    gfxPrepareDynamicModelVuTransform_Metropolis();
    mode = *(unsigned short *)(list + 2) >> 1;
    emitDynamicStateReference((mode & 1) ? 0x1A44F0 : 0x1A4480);

    for (i = 0; i < *(short *)list; ++i, segment += 0x20, ++culled) {
        if (*culled == 0) {
            unsigned char *base = *(unsigned char **)(segment + 0x10);
            if (gfxTransformDynamicModelVertices_Metropolis(
                    base + *(short *)(segment + 0x18), (void *)0x70000000,
                    *(short *)(segment + 0x14)) == 0) {
                emitted = 1;
                gfxEmitDynamicModelOpaqueTriangles_Metropolis(
                    *(short *)(segment + 0x16), base + *(short *)(segment + 0x1C),
                    base + *(short *)(segment + 0x1A), (void *)0x70000000);
            }
        }
    }
    if ((mode & 1) != 0 && emitted)
        g_gfxDynamicSpecialDmaMask_Metropolis |= 4;
}

/* gfxDrawDynamicModelAlphaList  100 instructions
 * contract : (list) -> void; culls/transforms visible segments, emits alpha triangles, then restores two GS registers
 * confidence: high -- header source, scratch offsets, live count reload, per-record triangle count, and restore values/order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : VU/COP2 workers and all list offsets are unchecked; a negative nonzero count still emits header/restores
 */
void gfxDrawDynamicModelAlphaList_Metropolis(void *modelList)
{
    unsigned char *list = (unsigned char *)modelList;
    unsigned char *segment = list + 0x10;
    unsigned char *culled = (unsigned char *)0x70003F00;
    int i;

    if (*(short *)list == 0) return;
    gfxCullDynamicModelSegments_Metropolis(segment, *(short *)list, culled);
    gfxPrepareDynamicModelVuTransform_Metropolis();
    emitDynamicStateReference(0x1A4410);
    for (i = 0; i < *(short *)list; ++i, segment += 0x20, ++culled) {
        if (*culled == 0) {
            unsigned char *base = *(unsigned char **)(segment + 0x10);
            if (gfxTransformDynamicModelVertices_Metropolis(
                    base + *(short *)(segment + 0x18), (void *)0x70000000,
                    *(short *)(segment + 0x14)) == 0) {
                gfxEmitDynamicModelAlphaTriangles_Metropolis(
                    *(short *)(segment + 0x16), base + *(short *)(segment + 0x1C),
                    base + *(short *)(segment + 0x1A), (void *)0x70000000);
            }
        }
    }
    vaVU0_addGSRegister_Metropolis(0x47, 0x3180B);
    vaVU0_addGSRegister_Metropolis(
        0x4E, ((unsigned long long)(g_gfxGsFrameRegisterSource_Metropolis >> 13)) |
              0x101000000ULL);
}
