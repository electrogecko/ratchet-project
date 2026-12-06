/* Loading-screen GIF packet strip and sprite emitters
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef unsigned long long LoadingGifU64;

typedef struct LoadingGifCursor {
    LoadingGifU64 *write;
} LoadingGifCursor;

#define LOADING_GIF_EMIT(cursor_, value_) \
    do { \
        LoadingGifU64 *loadingGifWrite_ = (cursor_)->write; \
        *loadingGifWrite_ = (LoadingGifU64)(value_); \
        (cursor_)->write = loadingGifWrite_ + 1; \
    } while (0)

extern void loadingGifEmitScaledSpriteCore_Metropolis(
    LoadingGifCursor *cursor, void *textureAddress,
    int sourceWidth, int sourceHeight, int sourceWidthPages,
    int textureWidthExponent, int textureHeightExponent, int textureBuffer,
    int drawWidth, int drawHeight, int drawWidthPages,
    int x0, int y0, int x1, int y1,
    int u0, int v0, int u1, int v1);

/* loadingGifEmitHorizontalUvStrip_Metropolis  40 instructions
 * contract : emit a two-register GIF strip split into one primitive per 512
 *            units of horizontal span
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : division occurs before the nonpositive primitive-count check, so
 *            callers must provide a span whose arithmetic count is nonzero
 *
 * ## EMITS A HORIZONTALLY SUBDIVIDED UV/XYZ STRIP
 */
void loadingGifEmitHorizontalUvStrip_Metropolis(
    LoadingGifCursor *cursor,
    int x0, int y0, int x1, int y1, int upperLane)
{
    int delta = x1 - x0;
    int primitiveCount = delta >> 9;
    int step = delta / primitiveCount;
    int x = x0;
    int item;

    LOADING_GIF_EMIT(
        cursor,
        (LoadingGifU64)(unsigned int)primitiveCount |
            0x2400000000008000ULL);
    LOADING_GIF_EMIT(cursor, 0x55ULL);

    for (item = 0; item < primitiveCount; ++item) {
        LOADING_GIF_EMIT(
            cursor,
            (LoadingGifU64)(unsigned int)x |
                ((LoadingGifU64)(unsigned int)y0 << 16) |
                ((LoadingGifU64)(unsigned int)upperLane << 32));
        x += step;
        LOADING_GIF_EMIT(
            cursor,
            (LoadingGifU64)(unsigned int)x |
                ((LoadingGifU64)(unsigned int)y1 << 16) |
                ((LoadingGifU64)(unsigned int)upperLane << 32));
    }
}

/* loadingGifEmitQuadStrip_Metropolis  56 instructions
 * contract : emit a four-register GIF strip, subdividing x/u together while
 *            retaining each endpoint's y/v lane
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : x and u divisions both occur before the primitive-count guard;
 *            v1 is the ninth public argument and travels in stack slot zero
 *
 * ## EMITS A HORIZONTALLY SUBDIVIDED TEXTURED QUAD STRIP
 */
void loadingGifEmitQuadStrip_Metropolis(
    LoadingGifCursor *cursor,
    int x0, int y0, int u0, int v0,
    int x1, int y1, int u1, int v1)
{
    int xDelta = x1 - x0;
    int uDelta = u1 - u0;
    int primitiveCount = xDelta >> 9;
    int xStep = xDelta / primitiveCount;
    int uStep = uDelta / primitiveCount;
    int x = x0;
    int u = u0;
    int item;

    LOADING_GIF_EMIT(
        cursor,
        (LoadingGifU64)(unsigned int)primitiveCount |
            0x4400000000008000ULL);
    LOADING_GIF_EMIT(cursor, 0x5353ULL);

    for (item = 0; item < primitiveCount; ++item) {
        LOADING_GIF_EMIT(
            cursor,
            (LoadingGifU64)(unsigned int)u |
                ((LoadingGifU64)(unsigned int)v0 << 16));
        LOADING_GIF_EMIT(
            cursor,
            (LoadingGifU64)(unsigned int)x |
                ((LoadingGifU64)(unsigned int)y0 << 16));
        u += uStep;
        x += xStep;
        LOADING_GIF_EMIT(
            cursor,
            (LoadingGifU64)(unsigned int)u |
                ((LoadingGifU64)(unsigned int)v1 << 16));
        LOADING_GIF_EMIT(
            cursor,
            (LoadingGifU64)(unsigned int)x |
                ((LoadingGifU64)(unsigned int)y1 << 16));
    }
}

/* loadingGifEmitTintedSprite_Metropolis  100 instructions
 * contract : emit transfer setup, one tinted sprite pair, and transfer teardown
 * confidence: high
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : y1 and all four color bytes occupy five consecutive stack lanes;
 *            inputs are ORed without masking
 *
 * ## EMITS ONE TINTED LOADING-IMAGE SPRITE PACKET
 */
void loadingGifEmitTintedSprite_Metropolis(
    LoadingGifCursor *cursor, void *textureAddress,
    int width, int height, int textureBufferWidth,
    int x0, int y0, int x1, int y1,
    int red, int green, int blue, int alpha)
{
    LoadingGifU64 allRegisters = 0xEEEEEEEEEEEEEEEEULL;

    LOADING_GIF_EMIT(cursor, 0x2000000000000001ULL);
    LOADING_GIF_EMIT(cursor, allRegisters);
    LOADING_GIF_EMIT(
        cursor,
        ((LoadingGifU64)(unsigned int)(width - 1) << 16) |
            ((LoadingGifU64)(unsigned int)(height - 1) << 48));
    LOADING_GIF_EMIT(cursor, 0x41ULL);
    LOADING_GIF_EMIT(
        cursor,
        (LoadingGifU64)((unsigned int)(unsigned long)textureAddress >> 13) |
            ((LoadingGifU64)(unsigned int)textureBufferWidth << 16));
    LOADING_GIF_EMIT(cursor, 0x4DULL);
    LOADING_GIF_EMIT(cursor, 0x4400000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0x5510ULL);
    LOADING_GIF_EMIT(cursor, 0x306ULL);
    LOADING_GIF_EMIT(
        cursor,
        (LoadingGifU64)(unsigned int)red |
            ((LoadingGifU64)(unsigned int)green << 8) |
            ((LoadingGifU64)(unsigned int)blue << 16) |
            ((LoadingGifU64)(unsigned int)alpha << 24));
    LOADING_GIF_EMIT(
        cursor,
        (LoadingGifU64)(unsigned int)x0 |
            ((LoadingGifU64)(unsigned int)y0 << 16));
    LOADING_GIF_EMIT(
        cursor,
        (LoadingGifU64)(unsigned int)x1 |
            ((LoadingGifU64)(unsigned int)y1 << 16));
    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, allRegisters);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
}

/* loadingGifEmitScaledSprite_Metropolis  74 instructions
 * contract : clamp source and draw dimensions to 64, derive source texture
 *            exponents, and dispatch the full nineteen-lane sprite-core call
 * confidence: high
 * matchable: NO -- mechanical retail classes: MMI:plzcw; evidence: `plzcw` — NO
 * risks    : retail derives both ceil-log2 values with the R5900 MMI `plzcw`;
 *            the portable loops below preserve values but cannot emit that opcode
 *
 * ## NORMALIZES DIMENSIONS FOR THE SCALED-SPRITE CORE
 */
void loadingGifEmitScaledSprite_Metropolis(
    LoadingGifCursor *cursor, void *textureAddress,
    int sourceWidth, int sourceHeight, int textureBuffer,
    int drawWidth, int drawHeight)
{
    int textureWidthExponent = 0;
    int textureHeightExponent = 0;
    int bits;

    if (sourceWidth < 64)
        sourceWidth = 64;
    if (sourceHeight < 64)
        sourceHeight = 64;
    if (drawWidth < 64)
        drawWidth = 64;
    if (drawHeight < 64)
        drawHeight = 64;

    bits = sourceWidth - 1;
    while (bits != 0) {
        ++textureWidthExponent;
        bits >>= 1;
    }
    bits = sourceHeight - 1;
    while (bits != 0) {
        ++textureHeightExponent;
        bits >>= 1;
    }

    loadingGifEmitScaledSpriteCore_Metropolis(
        cursor, textureAddress,
        sourceWidth, sourceHeight, sourceWidth >> 6,
        textureWidthExponent, textureHeightExponent, textureBuffer,
        drawWidth, drawHeight, drawWidth >> 6,
        0x98, 0x98,
        drawWidth * 16 + 0x98, drawHeight * 16 + 0x98,
        0, 0, sourceWidth * 16, sourceHeight * 16);
}

#undef LOADING_GIF_EMIT
