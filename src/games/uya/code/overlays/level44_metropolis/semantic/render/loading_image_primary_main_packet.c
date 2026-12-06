/* Primary loading-image DMA/GIF packet builder.
 * Task 13 semantic reconstruction -- not linked.
 */

typedef unsigned long long LoadingImageU64;

extern void *DAT_00241610;
extern void *DAT_0024161c;
extern void *DAT_00241624;
extern void *DAT_00241628;
extern int DAT_00241608;
extern int DAT_0024160c;
extern int DAT_00241618;
extern int DAT_002415f8;

extern unsigned int g_loadingImagePrimaryPackedByte0_Metropolis; /* %gp_rel -9224 */
extern unsigned int g_loadingImagePrimaryPackedByte1_Metropolis; /* %gp_rel -9220 */
extern unsigned int g_loadingImagePrimaryPackedByte2_Metropolis; /* %gp_rel -9216 */
extern unsigned int g_loadingImagePrimaryPackedByte3_Metropolis; /* %gp_rel -9212 */
extern unsigned char g_loadingImageDoubleTileMode_Metropolis;    /* %gp_rel -9192 */
extern void *g_loadingImagePrimaryExtraTexture_Metropolis;       /* %gp_rel -27428 */
extern int g_loadingImagePrimaryTileTransfer_Metropolis;         /* %gp_rel -27416 */
extern int g_loadingImageSmallTileTransfer_Metropolis;           /* %gp_rel -27420 */

extern void loadingGifEmitHorizontalUvStrip_Metropolis(
    void *cursor, int x0, int y0, int x1, int y1, int upperLane);
extern void loadingGifEmitQuadStrip_Metropolis(
    void *cursor, int x0, int y0, int u0, int v0,
    int x1, int y1, int u1, int v1);
extern void loadingGifEmitScaledSprite_Metropolis(
    void *cursor, void *textureAddress, int sourceWidth, int sourceHeight,
    int textureBuffer, int drawWidth, int drawHeight);
extern void loadingGifEmitTilePair256_Metropolis(
    void *cursor, void *textureAddress, int transferValue);
extern void loadingGifEmitTilePair128_Metropolis(
    void *cursor, void *textureAddress, int transferValue);
extern void loadingGifEmitTilePair64_Metropolis(
    void *cursor, void *textureAddress, int transferValue);
extern void loadingGifEmitTintedSprite_Metropolis(
    void *cursor, void *textureAddress,
    int width, int height, int textureBufferWidth,
    int x0, int y0, int x1, int y1,
    int red, int green, int blue, int alpha);
extern void loadingGifEmitSmallSpriteVariant_Metropolis(
    void *cursor, void *textureAddress, int width, int height,
    int textureBufferWidth, int textureWidthExponent, int textureHeightExponent,
    void *secondaryTexture,
    int s00, int s01, int s02, int s03, int s04, int s05, int s06, int s07,
    int s08, int s09, int s10, int s11, int s12, int s13, int s14, int s15,
    int s16, int s17, int s18, int s19, int s20, int s21, int s22);

static int loadingImageCeilLog2(int value)
{
    int exponent = 0;
    int remaining = value - 1;

    while (remaining != 0) {
        ++exponent;
        remaining >>= 1;
    }
    return exponent;
}

#define LOADING_IMAGE_EMIT(cursor_, value_) \
    do { \
        *(cursor_) = (LoadingImageU64)(value_); \
        ++(cursor_); \
    } while (0)

/* loadingImageBuildPrimaryMainPacket  453 instructions
 * contract : build the primary packet at 0x229590 and publish its byte size
 * confidence: high
 * matchable: NO -- retail uses R5900 `plzcw` for both texture exponents
 * risks    : the final small-sprite emitter has thirty-one integer/pointer
 *            arguments; all twenty-three stack lanes are preserved positionally.
 *
 * Seeds a 0xc0-byte fixed prefix, emits the loading backdrop strips and texture
 * state, then appends the full sprite/tile sequence.  The source dimensions,
 * destination dimensions, texture buffers, transfer words, and the wide final
 * calls were all recovered from raw register/stack setup rather than Ghidra's
 * truncated call expressions.
 */
void loadingImageBuildPrimaryMainPacket_Metropolis(void)
{
    unsigned char *const base = (unsigned char *)0x00229590;
    LoadingImageU64 *header = (LoadingImageU64 *)base;
    LoadingImageU64 *cursor;
    int width = DAT_00241608;
    int height = DAT_0024160c;
    int widthExponent;
    int heightExponent;
    LoadingImageU64 textureDescriptor;
    unsigned int packedBytes;

    header[0x00] = 0x5000000000000001ULL;
    header[0x01] = 0xEEEEEEEEEEEEEEEEULL;
    header[0x02] = 0;
    header[0x03] = 0x3FULL;
    header[0x04] = 0x000000A0000000A0ULL;
    header[0x05] = 0x19ULL;
    header[0x06] = 0x0000000100000000ULL;
    header[0x07] = 0x4FULL;
    header[0x08] = 0x60ULL;
    header[0x09] = 0x15ULL;
    header[0x0A] = 5ULL;
    header[0x0B] = 9ULL;
    header[0x0C] = 0x3000000000000001ULL;
    header[0x0D] = 0xEEEEEEEEEEEEEEEEULL;
    header[0x0E] =
        (LoadingImageU64)((int)DAT_0024161c >> 13) | 0x40000ULL;
    header[0x0F] = 0x4DULL;
    header[0x10] = 0x00FF000000FF0000ULL;
    header[0x11] = 0x41ULL;
    header[0x12] = 0x3040CULL;
    header[0x13] = 0x48ULL;
    header[0x14] = 0x2400000000000001ULL;
    header[0x15] = 1ULL;
    header[0x16] = 0;
    header[0x17] = 0x306ULL;

    cursor = (LoadingImageU64 *)(base + 0xC0);
    loadingGifEmitHorizontalUvStrip_Metropolis(
        &cursor, 0xA0, 0xA0, 0x10A0, 0x10A0, 0);

    LOADING_IMAGE_EMIT(cursor, 0x5000000000000001ULL);
    LOADING_IMAGE_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);

    widthExponent = loadingImageCeilLog2(width);
    heightExponent = loadingImageCeilLog2(height);
    textureDescriptor =
        (LoadingImageU64)(DAT_00241618 >> 8)
        | ((LoadingImageU64)(width >> 6) << 14)
        | ((LoadingImageU64)widthExponent << 26)
        | ((LoadingImageU64)heightExponent << 30)
        | 0x400000000ULL;
    LOADING_IMAGE_EMIT(cursor, textureDescriptor);
    LOADING_IMAGE_EMIT(cursor, 7ULL);
    LOADING_IMAGE_EMIT(
        cursor, (LoadingImageU64)((int)DAT_0024161c >> 13) | 0x40000ULL);
    LOADING_IMAGE_EMIT(cursor, 0x4DULL);
    LOADING_IMAGE_EMIT(cursor, 0x00FF000000FF0000ULL);
    LOADING_IMAGE_EMIT(cursor, 0x41ULL);
    LOADING_IMAGE_EMIT(cursor, 0x3040DULL);
    LOADING_IMAGE_EMIT(cursor, 0x48ULL);
    LOADING_IMAGE_EMIT(cursor, 0x0000008000000088ULL);
    LOADING_IMAGE_EMIT(cursor, 0x43ULL);
    LOADING_IMAGE_EMIT(cursor, 0x2400000000000001ULL);
    LOADING_IMAGE_EMIT(cursor, 1ULL);

    packedBytes = g_loadingImagePrimaryPackedByte0_Metropolis
                | (g_loadingImagePrimaryPackedByte1_Metropolis << 8)
                | (g_loadingImagePrimaryPackedByte2_Metropolis << 16)
                | (g_loadingImagePrimaryPackedByte3_Metropolis << 24);
    LOADING_IMAGE_EMIT(cursor, packedBytes);
    LOADING_IMAGE_EMIT(cursor, 0x316ULL);

    loadingGifEmitQuadStrip_Metropolis(
        &cursor, 0x98, 0x98, 0, 0,
        0x1098, 0x1098, width << 4, height << 4);

    LOADING_IMAGE_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_IMAGE_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_IMAGE_EMIT(cursor, 0ULL);
    LOADING_IMAGE_EMIT(cursor, 0x3FULL);
    LOADING_IMAGE_EMIT(cursor, 0x1000000000000001ULL);
    LOADING_IMAGE_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_IMAGE_EMIT(cursor, 0x30802ULL);
    LOADING_IMAGE_EMIT(cursor, 0x48ULL);

    if (g_loadingImageDoubleTileMode_Metropolis == 1) {
        loadingGifEmitTilePair256_Metropolis(
            &cursor, g_loadingImagePrimaryExtraTexture_Metropolis,
            g_loadingImagePrimaryTileTransfer_Metropolis);
        loadingGifEmitTilePair256_Metropolis(
            &cursor, DAT_0024161c,
            g_loadingImagePrimaryTileTransfer_Metropolis);
    }

    loadingGifEmitScaledSprite_Metropolis(
        &cursor, DAT_0024161c, 256, 256, (int)DAT_00241628, 128, 128);
    loadingGifEmitTilePair128_Metropolis(
        &cursor, DAT_00241628, g_loadingImageSmallTileTransfer_Metropolis);
    if (g_loadingImageDoubleTileMode_Metropolis == 1) {
        loadingGifEmitTilePair128_Metropolis(
            &cursor, DAT_00241628, g_loadingImageSmallTileTransfer_Metropolis);
    }

    loadingGifEmitScaledSprite_Metropolis(
        &cursor, DAT_00241624, 128, 128, (int)DAT_00241628, 64, 64);
    loadingGifEmitTilePair64_Metropolis(
        &cursor, DAT_00241628, g_loadingImageSmallTileTransfer_Metropolis);
    loadingGifEmitTilePair64_Metropolis(
        &cursor, DAT_00241628, g_loadingImageSmallTileTransfer_Metropolis);
    loadingGifEmitTilePair64_Metropolis(
        &cursor, DAT_00241628, g_loadingImageSmallTileTransfer_Metropolis);

    loadingGifEmitTintedSprite_Metropolis(
        &cursor, DAT_00241624, 64, 64, 1,
        160, 160, 1184, 1184, 0, 0, 0, 0);
    loadingGifEmitTintedSprite_Metropolis(
        &cursor, DAT_00241610, 64, 64, 1,
        160, 160, 1184, 1184, 0, 0, 0, 0);

    loadingGifEmitSmallSpriteVariant_Metropolis(
        &cursor, DAT_00241628, 64, 64, 1, 6, 6, DAT_00241624,
        64, 64, 1, 160, 160, 1184, 1184, 0, 0,
        1024, 1024, 16, 0, 1040, 1024, 0, 16,
        1024, 1040, 16, 16, 1040, 1040);
    loadingGifEmitSmallSpriteVariant_Metropolis(
        &cursor, DAT_00241624, 64, 64, 1, 6, 6, DAT_00241610,
        64, 64, 1, 160, 160, 1184, 1184, 0, 0,
        1024, 1024, 16, 0, 1040, 1024, 0, 16,
        1024, 1040, 16, 16, 1040, 1040);

    DAT_002415f8 = (int)((unsigned char *)cursor - base);
}

#undef LOADING_IMAGE_EMIT
