/* Loading-screen GIF packet framebuffer setup, bar, and mask emitters.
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

extern int DAT_001fc5d4;    /* 0x001FC5D4 */
extern int DAT_001fc5d8;    /* 0x001FC5D8 */

/* loadingGifEmitFramebufferSpriteSetup_Metropolis  0x004d2668  732 bytes / 183 instructions
 * contract : (LoadingGifCursor *cursor, int width, int height, int textureWidthBlocks, int x0, int y0, int x1, int y1) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : global framebuffer pointer at 0x1fc5d8 is trusted
 *
 * ## EMITS FRAMEBUFFER SPRITE SETUP AND INITIAL QUAD
 *
 * Configures SCISSOR_1, TEST_1, FRAME_1, TEX0_1, TEX1_1, MIPBLKP_1, CLAMP_1, and PRIM registers
 * targeting the secondary overlay framebuffer, emits one color-filled sprite quad between (x0, y0)
 * and (x1, y1), and terminates with MIPBLKP restoration.
 *
 * Signed arithmetic right shifts match retail `dsra $2,$2,0xd` (0x4d278c, 64-bit global descriptor
 * shift) and `sra $2,$2,0xd` (0x4d2808 / 0x4d28f0).
 */
void loadingGifEmitFramebufferSpriteSetup_Metropolis(
    LoadingGifCursor *cursor, int width, int height, int textureWidthBlocks,
    int x0, int y0, int x1, int y1)
{
    LoadingGifU64 frameTag;
    LoadingGifU64 tex0Tag;
    LoadingGifU64 mipblkTag;
    LoadingGifU64 restoreMipblkTag;
    LoadingGifU64 prim0Tag;
    LoadingGifU64 prim1Tag;

    frameTag = ((LoadingGifU64)(unsigned int)(width - 1) << 16)
             | ((LoadingGifU64)(unsigned int)(height - 1) << 48);

    tex0Tag = (LoadingGifU64)((int)DAT_001fc5d8 >> 13)
            | ((LoadingGifU64)(unsigned int)textureWidthBlocks << 16)
            | 0xFF00000001000000ULL;

    mipblkTag = (LoadingGifU64)((int)DAT_001fc5d8 >> 13)
              | 0x131000000ULL;

    restoreMipblkTag = (LoadingGifU64)((int)DAT_001fc5d8 >> 13)
                     | 0x31000000ULL;

    prim0Tag = (LoadingGifU64)(unsigned int)x0
             | ((LoadingGifU64)(unsigned int)y0 << 16);

    prim1Tag = (LoadingGifU64)(unsigned int)x1
             | ((LoadingGifU64)(unsigned int)y1 << 16);

    LOADING_GIF_EMIT(cursor, 0x7000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x19ULL);
    LOADING_GIF_EMIT(cursor, frameTag);
    LOADING_GIF_EMIT(cursor, 0x41ULL);
    LOADING_GIF_EMIT(cursor, tex0Tag);
    LOADING_GIF_EMIT(cursor, 0x4DULL);
    LOADING_GIF_EMIT(cursor, 0x30802ULL);
    LOADING_GIF_EMIT(cursor, 0x48ULL);
    LOADING_GIF_EMIT(cursor, mipblkTag);
    LOADING_GIF_EMIT(cursor, 0x4FULL);
    LOADING_GIF_EMIT(cursor, 0x80000000A4ULL);
    LOADING_GIF_EMIT(cursor, 0x43ULL);
    LOADING_GIF_EMIT(cursor, 0x4400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0x5510ULL);
    LOADING_GIF_EMIT(cursor, 0x346ULL);
    LOADING_GIF_EMIT(cursor, 0xFFFFFFFFULL);
    LOADING_GIF_EMIT(cursor, prim0Tag);
    LOADING_GIF_EMIT(cursor, prim1Tag);
    LOADING_GIF_EMIT(cursor, 0x3000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
    LOADING_GIF_EMIT(cursor, restoreMipblkTag);
    LOADING_GIF_EMIT(cursor, 0x4FULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
}

/* loadingGifEmitFramebufferBars_Metropolis  0x004d2948  856 bytes / 214 instructions
 * contract : (LoadingGifCursor *cursor, int variant) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : global framebuffer descriptors at 0x1fc5d4 and 0x1fc5d8 are trusted
 *
 * ## EMITS 32 HORIZONTAL OVERLAY BAR PRIMITIVES ACROSS THE SCREEN
 *
 * Emits a 32-primitive strip of horizontal bars with variant-dependent palette selection
 * and color tinting (variant 0: 0x3f80000080808080, variant 1: 0x3f80000040808080).
 *
 * In variant 0 retail emits 7 before varTag (0x4d2b14..0x4d2b48), whereas variant != 0
 * emits varTag before 7 (0x4d2ad8..0x4d2b10). Both arms transcribed verbatim.
 *
 * Signed arithmetic right shifts match retail `sra $2,$2,0xd` (0x4d2a18 / 0x4d2a5c) and
 * `sra $2,$2,0x8` (0x4d2aec / 0x4d2b38).
 */
void loadingGifEmitFramebufferBars_Metropolis(
    LoadingGifCursor *cursor, int variant)
{
    LoadingGifU64 tex0Tag;
    LoadingGifU64 mipblkTag;
    LoadingGifU64 colorTag;
    int i;
    int u0;
    int u1;
    int u2;
    int y;

    tex0Tag = (LoadingGifU64)((int)DAT_001fc5d4 >> 13)
            | 0x3FFF02080000ULL;

    mipblkTag = (LoadingGifU64)((int)DAT_001fc5d8 >> 13)
              | 0x131000000ULL;

    LOADING_GIF_EMIT(cursor, 0x8000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, tex0Tag);
    LOADING_GIF_EMIT(cursor, 0x4DULL);
    LOADING_GIF_EMIT(cursor, mipblkTag);
    LOADING_GIF_EMIT(cursor, 0x4FULL);
    LOADING_GIF_EMIT(cursor, 0x30000ULL);
    LOADING_GIF_EMIT(cursor, 0x48ULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x19ULL);
    LOADING_GIF_EMIT(cursor, 0x33F000001FF0000ULL);
    LOADING_GIF_EMIT(cursor, 0x41ULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x15ULL);

    if (variant == 0) {
        LoadingGifU64 varTag = (LoadingGifU64)((int)DAT_001fc5d8 >> 8)
                             | 0xEAB220000ULL;
        LOADING_GIF_EMIT(cursor, 7ULL);
        LOADING_GIF_EMIT(cursor, varTag);
    } else {
        LoadingGifU64 varTag = (LoadingGifU64)((int)DAT_001fc5d8 >> 8)
                             | 0x6AB220000ULL;
        LOADING_GIF_EMIT(cursor, varTag);
        LOADING_GIF_EMIT(cursor, 7ULL);
    }

    colorTag = (variant == 0) ? 0x3F80000080808080ULL : 0x3F80000040808080ULL;

    LOADING_GIF_EMIT(cursor, 0x2400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 1ULL);
    LOADING_GIF_EMIT(cursor, colorTag);
    LOADING_GIF_EMIT(cursor, 0x316ULL);

    LOADING_GIF_EMIT(cursor, 0x4400000000008020ULL);
    LOADING_GIF_EMIT(cursor, 0x5353ULL);

    u0 = 8;
    u1 = 0x88;
    u2 = 0x100;
    y = 8;

    for (i = 31; i >= 0; --i) {
        LOADING_GIF_EMIT(cursor, (LoadingGifU64)(unsigned int)u0 | 0x80000ULL);
        LOADING_GIF_EMIT(cursor, (LoadingGifU64)(unsigned int)(y << 4));
        LOADING_GIF_EMIT(cursor, (LoadingGifU64)(unsigned int)u1 | 0x34080000ULL);
        LOADING_GIF_EMIT(cursor, (LoadingGifU64)(unsigned int)u2 | 0x34000000ULL);
        u0 += 256;
        u1 += 256;
        u2 += 256;
        y += 16;
    }
}

/* loadingGifEmitFramebufferMask_Metropolis  0x004d2ca0  720 bytes / 180 instructions
 * contract : (LoadingGifCursor *cursor, int width, int height, int textureWidthBlocks, int x0, int y0, int x1, int y1, unsigned int color) -> void
 * confidence: high
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : 9th parameter is consumed from stack slot 0 as high-dword vertex payload
 *
 * ## EMITS FRAMEBUFFER MASK WITH PER-VERTEX COLOR PACKING
 *
 * Configures SCISSOR_1, TEST_1, FRAME_1, TEX0_1, and TEX1_1, then emits a two-vertex primitive
 * where the 9th argument (`color`) is packed into the high 32 bits of each XYZ2 payload alongside
 * the 16-bit packed coordinates. Finishes with dual GIF teardown tags.
 *
 * Signed right shifts match retail `sra $2,$2,0xd` (0x4d2d07) and `dsra $2,$2,0xd` (0x4d2e3c,
 * 64-bit global descriptor shift).
 */
void loadingGifEmitFramebufferMask_Metropolis(
    LoadingGifCursor *cursor, int width, int height, int textureWidthBlocks,
    int x0, int y0, int x1, int y1, unsigned int color)
{
    LoadingGifU64 mipblkTag;
    LoadingGifU64 frameTag;
    LoadingGifU64 tex0Tag;
    LoadingGifU64 prim0Tag;
    LoadingGifU64 prim1Tag;

    mipblkTag = (LoadingGifU64)((int)DAT_001fc5d8 >> 13)
              | 0x31000000ULL;

    frameTag = ((LoadingGifU64)(unsigned int)(width - 1) << 16)
             | ((LoadingGifU64)(unsigned int)(height - 1) << 48);

    tex0Tag = (LoadingGifU64)((int)DAT_001fc5d4 >> 13)
            | ((LoadingGifU64)(unsigned int)textureWidthBlocks << 16)
            | 0xFFFFFF00000000ULL;

    prim0Tag = (LoadingGifU64)(unsigned int)x0
             | ((LoadingGifU64)(unsigned int)y0 << 16)
             | ((LoadingGifU64)color << 32);

    prim1Tag = (LoadingGifU64)(unsigned int)x1
             | ((LoadingGifU64)(unsigned int)y1 << 16)
             | ((LoadingGifU64)color << 32);

    LOADING_GIF_EMIT(cursor, 0x2000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
    LOADING_GIF_EMIT(cursor, mipblkTag);
    LOADING_GIF_EMIT(cursor, 0x4FULL);
    LOADING_GIF_EMIT(cursor, 0x4000000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x19ULL);
    LOADING_GIF_EMIT(cursor, frameTag);
    LOADING_GIF_EMIT(cursor, 0x41ULL);
    LOADING_GIF_EMIT(cursor, tex0Tag);
    LOADING_GIF_EMIT(cursor, 0x4DULL);
    LOADING_GIF_EMIT(cursor, 0x70802ULL);
    LOADING_GIF_EMIT(cursor, 0x48ULL);
    LOADING_GIF_EMIT(cursor, 0x4400000000000001ULL);
    LOADING_GIF_EMIT(cursor, 0x5510ULL);
    LOADING_GIF_EMIT(cursor, 0x306ULL);
    LOADING_GIF_EMIT(cursor, 0xFFFFFFULL);
    LOADING_GIF_EMIT(cursor, prim0Tag);
    LOADING_GIF_EMIT(cursor, prim1Tag);
    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0xEEEEEEEEEEEEEEEEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
    LOADING_GIF_EMIT(cursor, 0x1000000000008001ULL);
    LOADING_GIF_EMIT(cursor, 0xEULL);
    LOADING_GIF_EMIT(cursor, 0ULL);
    LOADING_GIF_EMIT(cursor, 0x3FULL);
}

#undef LOADING_GIF_EMIT
