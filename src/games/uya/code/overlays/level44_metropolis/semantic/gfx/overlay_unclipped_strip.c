/* Hand-written unclipped overlay strip packet emitter (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct GfxStripQword { unsigned int word[4]; } GfxStripQword;

extern unsigned int *g_renderGifPacketCursor_Metropolis;                /* 0x249150 */
extern int g_gfxOverlayShapeVertexCount_Metropolis;                     /* 0x248f60 */
extern int g_gfxOverlayLaneDirection0_Metropolis;                       /* 0x248f68 */
extern int g_gfxOverlayLaneDirection1_Metropolis;                       /* 0x248f6c */

static void emitOverlayScratchLane(
    GfxStripQword **cursor, int laneOffset, unsigned int rgba, int count)
{
    GfxStripQword *header = *cursor;
    GfxStripQword *out = header + 3;
    unsigned char *source = (unsigned char *)0x70000000 + laneOffset;
    int copied = 0;

    do {
        out[copied] = *(GfxStripQword *)source;
        source += 0x20;
        ++copied;
    } while (--count != 0);
    header[0].word[0] = 1;
    header[0].word[1] = 0x24000000;
    header[0].word[2] = 1;
    header[0].word[3] = 0;
    header[1].word[0] = rgba;
    header[1].word[1] = 0x44000000;
    header[1].word[2] = 0x55;
    header[1].word[3] = 0;
    header[2].word[0] = (unsigned int)copied;
    header[2].word[1] = 0x24000000;
    header[2].word[2] = 0x52;
    header[2].word[3] = 0;
    *cursor = out + copied;
}

/* gfxEmitOverlayShapeStripUnclipped  74 instructions
 * contract : (side,rgba) -> void; copies matching adjacent scratch-vertex pairs and optional per-lane streams into one GIF packet run
 * confidence: high -- count gate, five-qword prefix, signed side markers, overlapping vertex pairs, header patches, lane polarity, and cursor are proven
 * matchable: NO -- retail uses MMI return-register preservation, trapping arithmetic, and a private live-register helper ABI
 * risks    : vertex count/scratch markers are unchecked; untouched header words retain prior buffer contents exactly as retail does
 */
void gfxEmitOverlayShapeStripUnclipped_Metropolis(
    int side, unsigned long long rgba)
{
    int edgeCount = g_gfxOverlayShapeVertexCount_Metropolis - 1;
    GfxStripQword *base = (GfxStripQword *)g_renderGifPacketCursor_Metropolis;
    GfxStripQword *out = base;
    int direction0;
    int direction1;
    int copiedEdges = 0;
    int i;

    if (edgeCount <= 0) return;
    base[0].word[0] = 1;
    base[0].word[1] = 0x10000000;
    base[0].word[2] = 0x0E;
    base[1].word[2] = 0x3F;
    out = base + 5;
    for (i = 0; i < edgeCount; ++i) {
        signed char marker = *(signed char *)(0x70003000 + i);
        if ((int)marker == side) {
            GfxStripQword *source = (GfxStripQword *)(0x70000000 + i * 0x20);
            out[0] = source[0]; out[1] = source[1];
            out[2] = source[2]; out[3] = source[3];
            out += 4;
            ++copiedEdges;
        }
    }
    base[2].word[0] = 1;
    base[2].word[1] = 0x24000000;
    base[2].word[2] = 1;
    base[2].word[3] = 0;
    base[3].word[0] = (unsigned int)rgba;
    base[3].word[1] = 0x44000000;
    base[3].word[2] = 0x54;
    base[3].word[3] = 0;
    base[4].word[0] = (unsigned int)copiedEdges;
    base[4].word[1] = 0x84000000;
    base[4].word[2] = 0x5252D2D2;
    base[4].word[3] = 0;

    direction0 = g_gfxOverlayLaneDirection0_Metropolis;
    direction1 = g_gfxOverlayLaneDirection1_Metropolis;
    if (side == 2) {
        direction0 = (int)(0u - (unsigned int)direction0);
        direction1 = (int)(0u - (unsigned int)direction1);
    }
    if (direction0 >= 0)
        emitOverlayScratchLane(&out, 0, (unsigned int)rgba, edgeCount);
    if (direction1 < 0)
        emitOverlayScratchLane(&out, 0x10, (unsigned int)rgba, edgeCount);
    g_renderGifPacketCursor_Metropolis = (unsigned int *)out;
}
