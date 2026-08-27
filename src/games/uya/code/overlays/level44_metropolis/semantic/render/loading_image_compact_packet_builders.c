/* Compact loading-image DMA/GIF packet builders.
 * Task 13 semantic reconstruction -- not linked.
 */

extern void *DAT_00241610;
extern void *DAT_00241624;
extern void *DAT_00241628;
extern void *DAT_00241630;
extern void *DAT_00241638;
extern int DAT_00241608;
extern int DAT_0024160c;
extern int DAT_002415fc;
extern int DAT_00241600;
extern int DAT_00241604;

extern int g_loadingImagePrimaryTileTransfer_Metropolis;      /* %gp_rel -27416 */
extern int g_loadingImagePrimaryFullscreenExtra_Metropolis;   /* %gp_rel  -9208 */
extern int g_loadingImageSecondaryTileTransfer_Metropolis;    /* %gp_rel -27396 */

extern void loadingGifEmitScaledSprite_Metropolis(
    void *cursor, void *textureAddress, int sourceWidth, int sourceHeight,
    int textureBuffer, int drawWidth, int drawHeight);
extern void loadingGifEmitTilePair256_Metropolis(
    void *cursor, void *textureAddress, int transferValue);
extern void loadingGifEmitTextureSetupAndFullscreenQuad_Metropolis(
    void *cursor, void *textureAddress, int width, int height,
    int x, int y, int extra);
extern void loadingGifEmitFramebufferSpriteSetup_Metropolis(
    void *cursor, int width, int height, int textureWidthBlocks,
    int x0, int y0, int x1, int y1);
extern void loadingGifEmitFramebufferBars_Metropolis(void *cursor, int enabled);
extern void loadingGifEmitFramebufferMask_Metropolis(
    void *cursor, int width, int height, int textureWidthBlocks,
    int x0, int y0, int x1, int y1, unsigned int color);

/* loadingImageBuildPrimaryOverlayPacket  48 instructions
 * contract : build the primary overlay packet at 0x22b590 and publish byte size
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fixed packet storage and all texture/transfer globals are trusted
 *
 * Emits two scaled sprites with independently supplied source texture and draw
 * dimensions, a 256-square tile pair, then a fullscreen texture setup.  Ghidra
 * drops every argument after $a3; the raw calls prove the texture-buffer, draw
 * dimensions, placement flags, and transfer/extra values in $t0-$t2.
 */
void loadingImageBuildPrimaryOverlayPacket_Metropolis(void)
{
    unsigned char *const base = (unsigned char *)0x0022B590;
    unsigned char *cursor = base;

    loadingGifEmitScaledSprite_Metropolis(
        &cursor, DAT_00241610, 64, 64, (int)DAT_00241628, 128, 128);
    loadingGifEmitScaledSprite_Metropolis(
        &cursor, DAT_00241628, 128, 128, (int)DAT_00241624, 256, 256);
    loadingGifEmitTilePair256_Metropolis(
        &cursor, DAT_00241624, g_loadingImagePrimaryTileTransfer_Metropolis);
    loadingGifEmitTextureSetupAndFullscreenQuad_Metropolis(
        &cursor, DAT_00241624, 256, 256, 1, 0,
        g_loadingImagePrimaryFullscreenExtra_Metropolis);

    DAT_002415fc = (int)(cursor - base);
}

/* loadingImageBuildSecondaryMainPacket  79 instructions
 * contract : seed the secondary main packet at 0x22c190 and publish byte size
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fixed packet storage and all texture/transfer globals are trusted
 *
 * Writes the twelve-qword GIF/DMA prefix, emits one framebuffer-sized scaled
 * sprite into a fixed 256-square destination, then emits the same 256 tile pair
 * twice.  Both tile calls use the hidden transfer word omitted by the decompiler.
 */
void loadingImageBuildSecondaryMainPacket_Metropolis(void)
{
    unsigned char *const base = (unsigned char *)0x0022C190;
    unsigned long long *header = (unsigned long long *)base;
    unsigned char *cursor = base + 0x60;

    header[0x0] = 0x5000000000000001ULL;
    header[0x1] = 0xEEEEEEEEEEEEEEEEULL;
    header[0x2] = 0;
    header[0x3] = 0x3FULL;
    header[0x4] = 0x000000A0000000A0ULL;
    header[0x5] = 0x19ULL;
    header[0x6] = 0x0000000100000000ULL;
    header[0x7] = 0x4FULL;
    header[0x8] = 0x60ULL;
    header[0x9] = 0x15ULL;
    header[0xA] = 5ULL;
    header[0xB] = 9ULL;

    loadingGifEmitScaledSprite_Metropolis(
        &cursor, DAT_00241638, DAT_00241608, DAT_0024160c,
        (int)DAT_00241630, 256, 256);
    loadingGifEmitTilePair256_Metropolis(
        &cursor, DAT_00241630, g_loadingImageSecondaryTileTransfer_Metropolis);
    loadingGifEmitTilePair256_Metropolis(
        &cursor, DAT_00241630, g_loadingImageSecondaryTileTransfer_Metropolis);

    DAT_00241600 = (int)(cursor - base);
}

/* loadingImageBuildSecondaryOverlayPacket  60 instructions
 * contract : build the secondary overlay packet at 0x22ca30 and publish byte size
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fixed packet storage and framebuffer globals are trusted
 *
 * Sets up a framebuffer sprite, emits bars, masks it with packed color 0x00ff82ff,
 * and finishes with a fullscreen quad.  Setup and mask both receive `(0,0)` to
 * `((width+1)*16,(height+1)*16)` in hidden $t0-$t3 lanes; the mask color is the
 * ninth integer argument at stack slot zero.
 */
void loadingImageBuildSecondaryOverlayPacket_Metropolis(void)
{
    unsigned char *const base = (unsigned char *)0x0022CA30;
    unsigned char *cursor = base;
    int width = DAT_00241608;
    int height = DAT_0024160c;

    loadingGifEmitFramebufferSpriteSetup_Metropolis(
        &cursor, width, height, width >> 6,
        0, 0, (width + 1) << 4, (height + 1) << 4);
    loadingGifEmitFramebufferBars_Metropolis(&cursor, 1);
    loadingGifEmitFramebufferMask_Metropolis(
        &cursor, width, height, width >> 6,
        0, 0, (width + 1) << 4, (height + 1) << 4, 0x00FF82FFu);
    loadingGifEmitTextureSetupAndFullscreenQuad_Metropolis(
        &cursor, DAT_00241630, 256, 256, 0, 1, 128);

    DAT_00241604 = (int)(cursor - base);
}
