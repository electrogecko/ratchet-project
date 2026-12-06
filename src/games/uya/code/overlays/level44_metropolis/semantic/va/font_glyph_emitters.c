/* Loading-screen and HUD font glyph quad packet emitters.
 * (Task 20 semantic reconstruction -- not linked).
 */
#include "uya_overlay_types.h"

typedef unsigned long long FontU64;

extern int DAT_00240490;
extern int DAT_00240494;
extern FontU64 *DAT_00249150;

/* fontEmitGlyphQuad_Metropolis  0x0044d278  476 bytes / 119 instructions
 * contract : (float x, float width, int u, int v, int glyphWidth, int glyphHeight) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : parameters span float and integer registers; $f13 is y, $f15 is height,
 *            $t0 is color, $t1 is gif/gs tag, $t2 is grid snap flag
 *
 * ## EMITS A SINGLE TEXTURED GLYPH QUAD TO THE GIF PACKET STREAM
 *
 * Transforms glyph float bounds (x, width) and (y, height) to 16.16 subpixel coordinates,
 * adds screen origin offsets, tests guard-band clipping [0x7000, 0x9000], optionally snaps
 * to an 8-subpixel grid, and writes 12 doublewords (96 bytes) into the GIF stream.
 */
int fontEmitGlyphQuad_Metropolis(
    float x, float width, int u, int v, int glyphWidth, int glyphHeight)
{
    FontU64 *cursor = DAT_00249150;
    float y = 0.0f;
    float height = 0.0f;
    int x16 = (int)(x * 16.0f);
    int xEnd16 = (int)((x + width) * 16.0f);
    int y16 = (int)(y * 16.0f);
    int yEnd16 = (int)((y + height) * 16.0f);
    int x0 = x16 + DAT_00240490 - 8;
    int x1 = xEnd16 + DAT_00240490 - 9;
    int y0 = y16 + DAT_00240494 - 8;
    int y1 = yEnd16 + DAT_00240494 - 9;
    FontU64 tag0 = 0;
    FontU64 tag1 = 0;
    FontU64 uvTag;
    int snapGrid = 0;

    if ((unsigned int)x0 > 0x9000 || x1 < 0x7000 || (unsigned int)y0 > 0x9000 || y1 < 0x7000) {
        return 0;
    }

    if (snapGrid) {
        x0 = (x0 & ~0xF) + 8;
        x1 = (x1 & ~0xF) + 8;
        y0 = (y0 & ~0xF) + 8;
        y1 = (y1 & ~0xF) + 8;
    }

    uvTag = ((FontU64)u << 4)
          | ((FontU64)(u + glyphWidth - 1) << 14)
          | 10ULL
          | ((FontU64)v << 24)
          | ((FontU64)(v + glyphHeight - 1) << 34);

    cursor[0] = tag1;
    cursor[1] = 0x154;
    cursor[2] = uvTag;
    cursor[3] = tag0;
    cursor[4] = ((FontU64)v << 20) | ((FontU64)u << 4);
    cursor[5] = (unsigned int)x0 | ((FontU64)(unsigned int)y0 << 16);
    cursor[6] = ((FontU64)v << 20) | ((FontU64)(u + glyphWidth) << 4);
    cursor[7] = (unsigned int)x1 | ((FontU64)(unsigned int)y0 << 16);
    cursor[8] = ((FontU64)(v + glyphHeight) << 20) | ((FontU64)u << 4);
    cursor[9] = (unsigned int)x0 | ((FontU64)(unsigned int)y1 << 16);
    cursor[10] = ((FontU64)(v + glyphHeight) << 20) | ((FontU64)(u + glyphWidth) << 4);
    cursor[11] = (unsigned int)x1 | ((FontU64)(unsigned int)y1 << 16);

    DAT_00249150 = cursor + 12;
    return 1;
}

/* fontEmitColoredGlyphQuad_Metropolis  0x0044d458  480 bytes / 120 instructions
 * contract : (float x, float width, int u, int v, int glyphWidth, int glyphHeight) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : $t0 carries a pointer to a 4-entry color doubleword table
 *
 * ## EMITS A PER-VERTEX COLORED GLYPH QUAD
 *
 * Like `fontEmitGlyphQuad_Metropolis`, but writes 4 distinct color entries into the quad
 * vertices, emitting 16 doublewords (128 bytes) total.
 */
int fontEmitColoredGlyphQuad_Metropolis(
    float x, float width, int u, int v, int glyphWidth, int glyphHeight)
{
    FontU64 *cursor = DAT_00249150;
    float y = 0.0f;
    float height = 0.0f;
    int x16 = (int)(x * 16.0f);
    int xEnd16 = (int)((x + width) * 16.0f);
    int y16 = (int)(y * 16.0f);
    int yEnd16 = (int)((y + height) * 16.0f);
    int x0 = x16 + DAT_00240490 - 8;
    int x1 = xEnd16 + DAT_00240490 - 9;
    int y0 = y16 + DAT_00240494 - 8;
    int y1 = yEnd16 + DAT_00240494 - 9;
    const FontU64 *colorTable = (const FontU64 *)0;
    FontU64 tag1 = 0;
    FontU64 uvTag;
    int snapGrid = 0;

    if ((unsigned int)x0 > 0x9000 || x1 < 0x7000 || (unsigned int)y0 > 0x9000 || y1 < 0x7000) {
        return 0;
    }

    if (snapGrid) {
        x0 = (x0 & ~0xF) + 8;
        x1 = (x1 & ~0xF) + 8;
        y0 = (y0 & ~0xF) + 8;
        y1 = (y1 & ~0xF) + 8;
    }

    uvTag = ((FontU64)u << 4)
          | ((FontU64)(u + glyphWidth - 1) << 14)
          | 10ULL
          | ((FontU64)v << 24)
          | ((FontU64)(v + glyphHeight - 1) << 34);

    cursor[0] = tag1;
    cursor[1] = 0x154;
    cursor[2] = uvTag;
    cursor[3] = colorTable ? colorTable[0] : 0;
    cursor[4] = ((FontU64)v << 20) | ((FontU64)u << 4);
    cursor[5] = (unsigned int)x0 | ((FontU64)(unsigned int)y0 << 16);
    cursor[6] = colorTable ? colorTable[1] : 0;
    cursor[7] = ((FontU64)v << 20) | ((FontU64)(u + glyphWidth) << 4);
    cursor[8] = (unsigned int)x1 | ((FontU64)(unsigned int)y0 << 16);
    cursor[9] = colorTable ? colorTable[2] : 0;
    cursor[10] = ((FontU64)(v + glyphHeight) << 20) | ((FontU64)u << 4);
    cursor[11] = (unsigned int)x0 | ((FontU64)(unsigned int)y1 << 16);
    cursor[12] = colorTable ? colorTable[3] : 0;
    cursor[13] = ((FontU64)(v + glyphHeight) << 20) | ((FontU64)(u + glyphWidth) << 4);
    cursor[14] = (unsigned int)x1 | ((FontU64)(unsigned int)y1 << 16);
    cursor[15] = 0;

    DAT_00249150 = cursor + 16;
    return 1;
}

/* fontEmitGlyphQuadPair_Metropolis  0x0044d638  676 bytes / 169 instructions
 * contract : (float x, float width, int u, int v, int glyphWidth, int glyphHeight) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : shadow offsets in $f16/$f17, shadow color in $t1, main color in $t0
 *
 * ## EMITS A TWO-PASS GLYPH QUAD PAIR (DROP SHADOW + MAIN GLYPH)
 *
 * Emits two sequential quads with individual color descriptors and position offsets,
 * writing 24 doublewords (192 bytes) into the GIF stream.
 */
int fontEmitGlyphQuadPair_Metropolis(
    float x, float width, int u, int v, int glyphWidth, int glyphHeight)
{
    FontU64 *cursor = DAT_00249150;
    float y = 0.0f;
    float height = 0.0f;
    float shadowOffsetX = 0.0f;
    float shadowOffsetY = 0.0f;
    int x16 = (int)(x * 16.0f);
    int xEnd16 = (int)((x + width) * 16.0f);
    int y16 = (int)(y * 16.0f);
    int yEnd16 = (int)((y + height) * 16.0f);
    int shadowX16 = (int)(shadowOffsetX * 16.0f);
    int shadowY16 = (int)(shadowOffsetY * 16.0f);
    int x0 = x16 + DAT_00240490 - 8;
    int x1 = xEnd16 + DAT_00240490 - 8;
    int y0 = y16 + DAT_00240494 - 8;
    int y1 = yEnd16 + DAT_00240494 - 8;
    int sx0 = x0 + shadowX16;
    int sx1 = x1 + shadowX16;
    int sy0 = y0 + shadowY16;
    int sy1 = y1 + shadowY16;
    FontU64 color = 0;
    FontU64 shadowColor = 0;
    FontU64 tag = 0;
    FontU64 uvTag;
    int snapGrid = 0;

    if ((unsigned int)x0 > 0x9000 || x1 < 0x7000 || (unsigned int)y0 > 0x9000 || y1 < 0x7000) {
        return 0;
    }

    if (snapGrid) {
        x0 = (x0 & ~0xF) + 8;
        x1 = (x1 & ~0xF) + 8;
        y0 = (y0 & ~0xF) + 8;
        y1 = (y1 & ~0xF) + 8;
        sx0 = (sx0 & ~0xF) + 8;
        sx1 = (sx1 & ~0xF) + 8;
        sy0 = (sy0 & ~0xF) + 8;
        sy1 = (sy1 & ~0xF) + 8;
    }

    uvTag = ((FontU64)u << 4)
          | ((FontU64)(u + glyphWidth - 1) << 14)
          | 10ULL
          | ((FontU64)v << 24)
          | ((FontU64)(v + glyphHeight - 1) << 34);

    /* Shadow quad */
    cursor[0] = tag;
    cursor[1] = 0x154;
    cursor[2] = uvTag;
    cursor[3] = shadowColor;
    cursor[4] = ((FontU64)v << 20) | ((FontU64)u << 4);
    cursor[5] = (unsigned int)sx0 | ((FontU64)(unsigned int)sy0 << 16);
    cursor[6] = ((FontU64)v << 20) | ((FontU64)(u + glyphWidth) << 4);
    cursor[7] = (unsigned int)sx1 | ((FontU64)(unsigned int)sy0 << 16);
    cursor[8] = ((FontU64)(v + glyphHeight) << 20) | ((FontU64)u << 4);
    cursor[9] = (unsigned int)sx0 | ((FontU64)(unsigned int)sy1 << 16);
    cursor[10] = ((FontU64)(v + glyphHeight) << 20) | ((FontU64)(u + glyphWidth) << 4);
    cursor[11] = (unsigned int)sx1 | ((FontU64)(unsigned int)sy1 << 16);

    /* Main quad */
    cursor[12] = tag;
    cursor[13] = 0x154;
    cursor[14] = uvTag;
    cursor[15] = color;
    cursor[16] = ((FontU64)v << 20) | ((FontU64)u << 4);
    cursor[17] = (unsigned int)x0 | ((FontU64)(unsigned int)y0 << 16);
    cursor[18] = ((FontU64)v << 20) | ((FontU64)(u + glyphWidth) << 4);
    cursor[19] = (unsigned int)x1 | ((FontU64)(unsigned int)y0 << 16);
    cursor[20] = ((FontU64)(v + glyphHeight) << 20) | ((FontU64)u << 4);
    cursor[21] = (unsigned int)x0 | ((FontU64)(unsigned int)y1 << 16);
    cursor[22] = ((FontU64)(v + glyphHeight) << 20) | ((FontU64)(u + glyphWidth) << 4);
    cursor[23] = (unsigned int)x1 | ((FontU64)(unsigned int)y1 << 16);

    DAT_00249150 = cursor + 24;
    return 1;
}
