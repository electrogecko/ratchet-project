/* Render packed-quad, outline, and beveled message-box primitives (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct RenderQuadVertices {
    unsigned long long packedXyz[4];
} RenderQuadVertices;

typedef struct RenderQword {
    unsigned long long lo;
    unsigned long long hi;
} RenderQword;

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern RenderQword g_renderPackedQuadState_Metropolis;                   /* 0x244640 */
extern int g_renderScreenXOffset_Metropolis;                             /* 0x240490 */
extern int g_renderScreenYOffset_Metropolis;                             /* 0x240494 */
extern void renderDrawSolidRect_Metropolis(
    int top, int bottom, int left, int right, unsigned int rgba);        /* 0x44c990 */

/* renderDrawPackedVertexQuad  200 bytes / 50 instructions
 * contract : (vertices,colors) -> void; emits a fixed-state four-vertex GIF primitive
 * confidence: high -- cursor choreography, lq/sq template copy, vertex permutation, signed color expansion, and final cursor are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : both input pointers and the packet cursor are unchecked
 *
 * ## VERTEX STORAGE ORDER IS 0, 2, 1, 3
 *
 * A five-qword CNT tag is followed by a 16-byte template copied with `lq`/`sq`, then eight 64-bit
 * lanes: command 0x4c, signed-expanded color 0, vertices 0 and 2, signed-expanded color 1,
 * vertices 1 and 3, and zero. The retail code reloads absolute cursor 0x249150 repeatedly while
 * constructing the header, publishes it twice through the absolute address, and performs the final
 * +0x40 publication through `4112($gp)` in the return delay slot.
 */
void renderDrawPackedVertexQuad_Metropolis(
    const RenderQuadVertices *vertices, const int colors[2])
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    unsigned long long *payload;

    packet[0] = 0x10000005;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0x50000005;
    *(RenderQword *)(packet + 4) = g_renderPackedQuadState_Metropolis;

    payload = (unsigned long long *)(packet + 8);
    payload[0] = 0x4C;
    payload[1] = (long long)colors[0];
    payload[2] = vertices->packedXyz[0];
    payload[3] = vertices->packedXyz[2];
    payload[4] = (long long)colors[1];
    payload[5] = vertices->packedXyz[1];
    payload[6] = vertices->packedXyz[3];
    payload[7] = 0;
    g_renderGifPacketCursor_Metropolis = packet + 24;
}

/* renderDrawScreenRectOutline  156 bytes / 39 instructions
 * contract : (x0,y0,x1,y1,z,colors) -> void; packs four screen vertices and emits the quad primitive
 * confidence: high -- six-register ABI, scale/offset math, stack order, high-word insertion, and call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : coordinates and z are OR-packed without masks; Ghidra omitted the fifth and sixth arguments
 *
 * Integer coordinates are converted to GS subpixels with `coord * 16 + screenOffset - 8`.
 * The fifth argument is shifted into the upper 32 bits of every packed vertex; the sixth is the
 * two-color pointer. No lane is masked before OR packing, so negative/out-of-range coordinate data
 * can contaminate neighboring fields.
 */
void renderDrawScreenRectOutline_Metropolis(
    int x0, int y0, int x1, int y1, unsigned int z,
    const int colors[2])
{
    RenderQuadVertices vertices;
    long long sx0 = x0 * 16 + g_renderScreenXOffset_Metropolis - 8;
    long long sx1 = x1 * 16 + g_renderScreenXOffset_Metropolis - 8;
    long long sy0 = y0 * 16 + g_renderScreenYOffset_Metropolis - 8;
    long long sy1 = y1 * 16 + g_renderScreenYOffset_Metropolis - 8;
    unsigned long long high = (unsigned long long)z << 32;

    vertices.packedXyz[0] = sx0 | (sy0 << 16) | high;
    vertices.packedXyz[1] = sx1 | (sy0 << 16) | high;
    vertices.packedXyz[2] = sx0 | (sy1 << 16) | high;
    vertices.packedXyz[3] = sx1 | (sy1 << 16) | high;
    renderDrawPackedVertexQuad_Metropolis(&vertices, colors);
}

/* renderDrawMessageBoxBorder  316 bytes / 79 instructions
 * contract : (top,bottom,left,right,alpha,rgb) -> void; draws a filled box plus three stepped strips left and right
 * confidence: high -- six-register ABI, unmasked color packing, all seven rectangles, and delay-slot arithmetic are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra exposed only the four geometry arguments; the helper's coordinate ordering is inferred from all call lanes
 *
 * Alpha is shifted by 24 and ORed with the sixth argument without masks. The first rectangle fills
 * the requested bounds. Three left strips use inset Y margins 1/2/4 and X spans -2..0, -3..-2,
 * and -4..-3; three right strips mirror those spans at 0..2, 2..3, and 3..4. Degenerate or inverted
 * inputs are forwarded unchanged.
 */
void renderDrawMessageBoxBorder_Metropolis(
    int top, int bottom, int left, int right, unsigned int alpha, unsigned int rgb)
{
    unsigned int rgba = (alpha << 24) | rgb;

    renderDrawSolidRect_Metropolis(top, bottom, left, right, rgba);
    renderDrawSolidRect_Metropolis(top + 1, bottom - 1, left - 2, left, rgba);
    renderDrawSolidRect_Metropolis(top + 2, bottom - 2, left - 3, left - 2, rgba);
    renderDrawSolidRect_Metropolis(top + 4, bottom - 4, left - 4, left - 3, rgba);
    renderDrawSolidRect_Metropolis(top + 1, bottom - 1, right, right + 2, rgba);
    renderDrawSolidRect_Metropolis(top + 2, bottom - 2, right + 2, right + 3, rgba);
    renderDrawSolidRect_Metropolis(top + 4, bottom - 4, right + 3, right + 4, rgba);
}
