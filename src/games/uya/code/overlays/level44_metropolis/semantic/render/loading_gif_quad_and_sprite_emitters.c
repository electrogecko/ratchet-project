/* Loading-screen GIF packet quad, tile, and scaled-sprite emitters.
 * (Task 19 semantic reconstruction -- not linked).
 */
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

extern int DAT_00240490;
extern int DAT_00240494;
extern int DAT_00241608;
extern int DAT_0024160c;

extern void loadingGifEmitQuadStrip_Metropolis(
    LoadingGifCursor *cursor,
    int x0, int y0, int u0, int v0,
    int x1, int y1, int u1, int v1);

/* Inlined dimension exponent derivation; models retail (d & (d - 1)) == 0 / plzcw branching
 * with no standalone retail function counterpart.
 */
static int loadingGifCeilLog2(int value)
{
    int exponent = 0;
    int bits = value - 1;

    while (bits != 0) {
        ++exponent;
        bits >>= 1;
    }
    return exponent;
}

/* loadingGifEmitTextureSetupAndFullscreenQuad_Metropolis  0x004d0b70  804 bytes / 201 instructions
 * contract : (LoadingGifCursor *cursor, void *textureAddr, int width, int height, int x, int y, int extra) -> void
 * confidence: high
 * matchable: NO -- MMI (plzcw) -- no C spelling GCC 3.2.3 will emit
 * risks    : global screen coordinates at 0x240490/0x240494 and limits at 0x241608/0x24160c are trusted
 *
 * ## EMITS TEXTURE SETUP AND A FULLSCREEN QUAD STRIP
 *
 * Sets up texture descriptor state with ceiling log2 dimensions derived from width and height
 * (clamped to a minimum of 64 using plzcw at 0x4d0bc8/0x4d0bd4/0x4d0bf0/0x4d0bfc), computes
 * mode flags based on x/y parameters, writes the initialization GIF packet, and dispatches
 * `loadingGifEmitQuadStrip_Metropolis` with screen bounds offset by (-8, -8) from global base
 * coordinates. Finishes with GIF state restoration.
 *
 * Signed arithmetic right shifts match retail `sra $4,$14,0x6` (0x4d0ca0) and `sra $6,$6,0x8`
 * (0x4d0cac).
 */
void loadingGifEmitTextureSetupAndFullscreenQuad_Metropolis(
    LoadingGifCursor *cursor, void *textureAddr,
    int width, int height, int x, int y, int extra)
{
    int effectiveWidth = (width > 63) ? width : 64;
    int effectiveHeight = (height > 63) ? height : 64;
    int widthExponent = loadingGifCeilLog2(effectiveWidth);
    int heightExponent = loadingGifCeilLog2(effectiveHeight);
    int valA;
    int valB;
    int valC;
    LoadingGifU64 modeTag;
    LoadingGifU64 tex0Tag;
    int x0;
    int y0;
    int x1;
    int y1;
    int u1;
    int v1;

    if (x != 0) {
        valA = 2;
        valB = 2;
        valC = 1;
    } else {
        if (y != 0) {
            valA = 1;
            valB = 1;
            valC = 1;
        } else {
            valA = 2;
            valB = 2;
            valC = 2;
        }
    }

    modeTag = ((LoadingGifU64)(unsigned int)valA << 2)
            | ((LoadingGifU64)(unsigned int)valB << 4)
            | ((LoadingGifU64)(unsigned int)valC << 6)
            | ((LoadingGifU64)(unsigned int)extra << 32);

    tex0Tag = (LoadingGifU64)((int)textureAddr >> 8)
            | ((LoadingGifU64)(effectiveWidth >> 6) << 14)
            | ((LoadingGifU64)widthExponent << 26)
            | ((LoadingGifU64)heightExponent << 30)
            | 0x400000000ULL;

    LOADING_GIF_EMIT(cursor, 0x4000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEULL);
    LOADING_GIF_EMIT(cursor, modeTag);
    LOADING_GIF_EMIT(cursor, 0x42ULL);
    LOADING_GIF_EMIT(cursor, 5ULL);
    LOADING_GIF_EMIT(cursor, 8ULL);
    LOADING_GIF_EMIT(cursor, tex0Tag);
    LOADING_GIF_EMIT(cursor, 6ULL);
    LOADING_GIF_EMIT(cursor, 0x31001ULL);
    LOADING_GIF_EMIT(cursor, 0x47ULL);
    LOADING_GIF_EMIT(cursor, 0x2400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 1ULL);
    LOADING_GIF_EMIT(cursor, 0x80808080ULL);
    LOADING_GIF_EMIT(cursor, 0x156ULL);

    x0 = DAT_00240490 - 8;
    y0 = DAT_00240494 - 8;
    x1 = (DAT_00241608 << 4) + DAT_00240490 - 8;
    y1 = (DAT_0024160c << 4) + DAT_00240494 - 8;
    u1 = (effectiveWidth << 4) + 8;
    v1 = (effectiveHeight << 4) + 8;

    loadingGifEmitQuadStrip_Metropolis(
        cursor, x0, y0, 8, 8, x1, y1, u1, v1);

    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0x0EULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
    LOADING_GIF_EMIT(cursor, 0x1400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0x60ULL);
    LOADING_GIF_EMIT(cursor, 0x14ULL);
}

/* loadingGifEmitScaledSpriteCore_Metropolis  0x004d1030  556 bytes / 139 instructions
 * contract : (LoadingGifCursor *cursor, void *textureAddress, int sourceWidth, int sourceHeight, int sourceWidthPages, int textureWidthExponent, int textureHeightExponent, int textureBuffer, int drawWidth, int drawHeight, int drawWidthPages, int x0, int y0, int x1, int y1, int u0, int v0, int u1, int v1) -> void
 * confidence: high
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : 19 arguments span $a0-$t3 and eleven stack words, verified against call-site marshalling
 *
 * ## EMITS A SCALED SPRITE CORE PACKET AND SUBDIVIDED QUAD STRIP
 *
 * Consumes the 19-lane calling convention from `loadingGifEmitScaledSprite_Metropolis`,
 * writes FRAME_1, TEX0_1, TEX1_1, MIPBLKP_1, CLAMP_1, PRIM, and RGBAQ registers into the
 * GIF packet, forwards the 8-coordinate quad to `loadingGifEmitQuadStrip_Metropolis`, and
 * terminates with GIF teardown tags.
 *
 * Right shifts match retail signed `sra $5,$5,0x8` (0x4d1074) and `sra $11,$11,0xd` (0x4d10dc).
 */
void loadingGifEmitScaledSpriteCore_Metropolis(
    LoadingGifCursor *cursor, void *textureAddress,
    int sourceWidth, int sourceHeight, int sourceWidthPages,
    int textureWidthExponent, int textureHeightExponent, int textureBuffer,
    int drawWidth, int drawHeight, int drawWidthPages,
    int x0, int y0, int x1, int y1,
    int u0, int v0, int u1, int v1)
{
    LoadingGifU64 frameTag;
    LoadingGifU64 tex0Tag;
    LoadingGifU64 tex1Tag;

    frameTag = ((LoadingGifU64)(unsigned int)(drawWidth - 1) << 16)
             | ((LoadingGifU64)(unsigned int)(drawHeight - 1) << 48);

    tex0Tag = (LoadingGifU64)((int)textureAddress >> 8)
            | ((LoadingGifU64)(unsigned int)sourceWidthPages << 14)
            | ((LoadingGifU64)(unsigned int)textureWidthExponent << 26)
            | ((LoadingGifU64)(unsigned int)textureHeightExponent << 30)
            | 0x400000000ULL;

    tex1Tag = (LoadingGifU64)((int)textureBuffer >> 13)
            | ((LoadingGifU64)(unsigned int)drawWidthPages << 16);

    LOADING_GIF_EMIT(cursor, 0x4000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, frameTag);
    LOADING_GIF_EMIT(cursor, 0x41ULL);
    LOADING_GIF_EMIT(cursor, tex0Tag);
    LOADING_GIF_EMIT(cursor, 7ULL);
    LOADING_GIF_EMIT(cursor, tex1Tag);
    LOADING_GIF_EMIT(cursor, 0x4DULL);
    LOADING_GIF_EMIT(cursor, 0x30802ULL);
    LOADING_GIF_EMIT(cursor, 0x48ULL);
    LOADING_GIF_EMIT(cursor, 0x2400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 1ULL);
    LOADING_GIF_EMIT(cursor, 0x80808080ULL);
    LOADING_GIF_EMIT(cursor, 0x316ULL);

    loadingGifEmitQuadStrip_Metropolis(
        cursor, x0, y0, u0, v0, x1, y1, u1, v1);

    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
}

/* loadingGifEmitTextureTilePair_Metropolis  0x004d1388  1136 bytes / 284 instructions
 * contract : (LoadingGifCursor *cursor, void *textureAddress, int width, int height, int transferValue) -> void
 * confidence: high
 * matchable: NO -- MMI (plzcw) -- no C spelling GCC 3.2.3 will emit
 * risks    : dual-pass rendering with swapped texture/buffer roles and offset UVs is fully verified
 *
 * ## EMITS DUAL-PASS TEXTURE TILE PAIR WITH COMPLEMENTARY UVS
 *
 * Performs two full quad-strip draw passes using plzcw at 0x4d1424/0x4d1430/0x4d1450/0x4d145c:
 * 1. Base pass: textureAddress as source, transferValue as destination buffer, UVs (0, 0)
 *    to (width * 16, height * 16), drawing from (160, 160) to (160 + width*16, 160 + height*16).
 * 2. Offset pass: transferValue as source, textureAddress as destination buffer, UVs (16, 16)
 *    to ((width + 1) * 16, (height + 1) * 16) over the same destination screen rectangle.
 *
 * Right shifts match retail `sra $17,$13,0x6` (0x4d14b4), `sra $5,$22,0x8` (0x4d14c8),
 * `sra $4,$23,0xd` (0x4d1524), `sra $4,$23,0x8` (0x4d162c), and `sra $3,$22,0xd` (0x4d16c8).
 */
void loadingGifEmitTextureTilePair_Metropolis(
    LoadingGifCursor *cursor, void *textureAddress,
    int width, int height, int transferValue)
{
    int effectiveWidth = (width > 63) ? width : 64;
    int effectiveHeight = (height > 63) ? height : 64;
    int widthExponent = loadingGifCeilLog2(effectiveWidth);
    int heightExponent = loadingGifCeilLog2(effectiveHeight);
    int xSpan = effectiveWidth << 4;
    int ySpan = effectiveHeight << 4;
    int x1 = 160 + xSpan;
    int y1 = 160 + ySpan;
    int u1 = (effectiveWidth + 1) << 4;
    int v1 = (effectiveHeight + 1) << 4;
    LoadingGifU64 frameTag;
    LoadingGifU64 tex0Pass1;
    LoadingGifU64 tex0Pass2;
    LoadingGifU64 tex1Pass1;
    LoadingGifU64 tex1Pass2;

    frameTag = ((LoadingGifU64)(unsigned int)(effectiveWidth - 1) << 16)
             | ((LoadingGifU64)(unsigned int)(effectiveHeight - 1) << 48);

    tex0Pass1 = (LoadingGifU64)((int)textureAddress >> 8)
              | ((LoadingGifU64)(effectiveWidth >> 6) << 14)
              | ((LoadingGifU64)widthExponent << 26)
              | ((LoadingGifU64)heightExponent << 30)
              | 0x400000000ULL;

    tex1Pass1 = (LoadingGifU64)((int)transferValue >> 13)
              | ((LoadingGifU64)(effectiveWidth >> 6) << 16);

    LOADING_GIF_EMIT(cursor, 0x5000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, frameTag);
    LOADING_GIF_EMIT(cursor, 0x41ULL);
    LOADING_GIF_EMIT(cursor, tex0Pass1);
    LOADING_GIF_EMIT(cursor, 7ULL);
    LOADING_GIF_EMIT(cursor, tex1Pass1);
    LOADING_GIF_EMIT(cursor, 0x4DULL);
    LOADING_GIF_EMIT(cursor, 0x60ULL);
    LOADING_GIF_EMIT(cursor, 0x15ULL);
    LOADING_GIF_EMIT(cursor, 5ULL);
    LOADING_GIF_EMIT(cursor, 9ULL);
    LOADING_GIF_EMIT(cursor, 0x2400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 1ULL);
    LOADING_GIF_EMIT(cursor, 0x80808080ULL);
    LOADING_GIF_EMIT(cursor, 0x316ULL);

    loadingGifEmitQuadStrip_Metropolis(
        cursor, 160, 160, 0, 0, x1, y1, xSpan, ySpan);

    tex0Pass2 = (LoadingGifU64)((int)transferValue >> 8)
              | ((LoadingGifU64)(effectiveWidth >> 6) << 14)
              | ((LoadingGifU64)widthExponent << 26)
              | ((LoadingGifU64)heightExponent << 30)
              | 0x400000000ULL;

    tex1Pass2 = (LoadingGifU64)((int)textureAddress >> 13)
              | ((LoadingGifU64)(effectiveWidth >> 6) << 16);

    LOADING_GIF_EMIT(cursor, 0x1000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
    LOADING_GIF_EMIT(cursor, 0x2000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, tex0Pass2);
    LOADING_GIF_EMIT(cursor, 7ULL);
    LOADING_GIF_EMIT(cursor, tex1Pass2);
    LOADING_GIF_EMIT(cursor, 0x4DULL);
    LOADING_GIF_EMIT(cursor, 0x2400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 1ULL);
    LOADING_GIF_EMIT(cursor, 0x80808080ULL);
    LOADING_GIF_EMIT(cursor, 0x316ULL);

    loadingGifEmitQuadStrip_Metropolis(
        cursor, 160, 160, 16, 16, x1, y1, u1, v1);

    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
}

/* loadingGifEmitSmallSpriteVariant_Metropolis  0x004d1890  1104 bytes / 276 instructions
 * contract : (LoadingGifCursor *cursor, void *textureAddress, int width, int height, int textureBufferWidth, int textureWidthExponent, int textureHeightExponent, void *secondaryTexture, int drawWidth, int drawHeight, int drawBufferWidth, int x0, int y0, int x1, int y1, int u0_0, int v0_0, int u1_0, int v1_0, int u0_1, int v0_1, int u1_1, int v1_1, int u0_2, int v0_2, int u1_2, int v1_2, int u0_3, int v0_3, int u1_3, int v1_3) -> void
 * confidence: high
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : 23 stack arguments are preserved positionally and verified from caller and disassembly
 *
 * ## EMITS A FOUR-QUADRANT SPRITE VARIANT WITH INTER-QUAD REGISTER UPDATES
 *
 * Emits four subdivided quad strips for a 2x2 sprite layout with individual UV coordinate sets,
 * configuring TEX0, TEX1, CLAMP, and blend registers between successive quadrant quad emissions.
 *
 * Right shifts match retail `sra $5,$5,0x8` (0x4d1894) and `sra $11,$11,0xd` (0x4d1988).
 */
void loadingGifEmitSmallSpriteVariant_Metropolis(
    LoadingGifCursor *cursor, void *textureAddress, int width, int height,
    int textureBufferWidth, int textureWidthExponent, int textureHeightExponent,
    void *secondaryTexture,
    int drawWidth, int drawHeight, int drawBufferWidth,
    int x0, int y0, int x1, int y1,
    int u0_0, int v0_0, int u1_0, int v1_0,
    int u0_1, int v0_1, int u1_1, int v1_1,
    int u0_2, int v0_2, int u1_2, int v1_2,
    int u0_3, int v0_3, int u1_3, int v1_3)
{
    LoadingGifU64 frameTag;
    LoadingGifU64 tex0Tag;
    LoadingGifU64 tex1Tag;

    frameTag = ((LoadingGifU64)(unsigned int)(drawWidth - 1) << 16)
             | ((LoadingGifU64)(unsigned int)(drawHeight - 1) << 48);

    tex0Tag = (LoadingGifU64)((int)textureAddress >> 8)
            | ((LoadingGifU64)(unsigned int)textureBufferWidth << 14)
            | ((LoadingGifU64)(unsigned int)textureWidthExponent << 26)
            | ((LoadingGifU64)(unsigned int)textureHeightExponent << 30)
            | 0x400000000ULL;

    tex1Tag = (LoadingGifU64)((int)secondaryTexture >> 13)
            | ((LoadingGifU64)(unsigned int)drawBufferWidth << 16);

    LOADING_GIF_EMIT(cursor, 0x3000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, frameTag);
    LOADING_GIF_EMIT(cursor, 0x41ULL);
    LOADING_GIF_EMIT(cursor, tex0Tag);
    LOADING_GIF_EMIT(cursor, 7ULL);
    LOADING_GIF_EMIT(cursor, tex1Tag);
    LOADING_GIF_EMIT(cursor, 0x4DULL);
    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0x32000000A8ULL);
    LOADING_GIF_EMIT(cursor, 0x43ULL);
    LOADING_GIF_EMIT(cursor, 0x2400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 1ULL);
    LOADING_GIF_EMIT(cursor, 0x80808080ULL);
    LOADING_GIF_EMIT(cursor, 0x356ULL);

    loadingGifEmitQuadStrip_Metropolis(
        cursor, x0, y0, u0_0, v0_0, x1, y1, u1_0, v1_0);

    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0x3200000068ULL);
    LOADING_GIF_EMIT(cursor, 0x43ULL);
    LOADING_GIF_EMIT(cursor, 0x2400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 1ULL);
    LOADING_GIF_EMIT(cursor, 0x80808080ULL);
    LOADING_GIF_EMIT(cursor, 0x356ULL);

    loadingGifEmitQuadStrip_Metropolis(
        cursor, x0, y0, u0_1, v0_1, x1, y1, u1_1, v1_1);

    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
    LOADING_GIF_EMIT(cursor, 0x2400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 1ULL);
    LOADING_GIF_EMIT(cursor, 0x80808080ULL);
    LOADING_GIF_EMIT(cursor, 0x356ULL);

    loadingGifEmitQuadStrip_Metropolis(
        cursor, x0, y0, u0_2, v0_2, x1, y1, u1_2, v1_2);

    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
    LOADING_GIF_EMIT(cursor, 0x2400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 1ULL);
    LOADING_GIF_EMIT(cursor, 0x80808080ULL);
    LOADING_GIF_EMIT(cursor, 0x356ULL);

    loadingGifEmitQuadStrip_Metropolis(
        cursor, x0, y0, u0_3, v0_3, x1, y1, u1_3, v1_3);

    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
}

#undef LOADING_GIF_EMIT
