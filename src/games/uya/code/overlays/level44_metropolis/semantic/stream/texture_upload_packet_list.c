/* Texture upload packet-list construction (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamCopyEmitUploadAndStatusTextDma_Metropolis(
    unsigned int *packet, int ignoredMode);                                  /* 0x485b28 */
extern int g_streamTexturePacketTemplateWord_Metropolis;                    /* 0x1fc5d4 */
extern unsigned int g_streamUploadBufferAddresses_Metropolis[];             /* 0x249298 */

/* streamCopyBuildTextureUploadPacketList  424 bytes / 106 instructions
 * contract : (packet,textureBase,bufferIndex,height,width) -> void
 * confidence: high -- hidden width lane, header, tile loops, 96-byte records, terminator, and emit call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet constants remain numerically exact but protocol-neutral pending typed GIF/DMA tags
 *
 * ## DIMENSIONS ARE TRUNCATED TO WHOLE 16-BY-16 TILES
 *
 * Ghidra omitted live `$t0`: width is the fifth argument. Retail uses signed `height>>4` and
 * `width>>4`; nonpositive results produce no tile records, and partial edge tiles are discarded.
 * Each row-major tile emits a 0x60-byte record and advances texture source by 0x400 bytes.
 *
 * The tile's final request qword is assembled from two separate words:
 * `{0x30000040, textureBase&0x0fffffff}`. After all tiles a 16-byte terminator references the
 * buffer selected by unchecked `bufferIndex`, then that same address is converted to its uncached
 * physical alias and passed to the upload/status emitter with its otherwise ignored mode set to one.
 */
void streamCopyBuildTextureUploadPacketList_Metropolis(
    unsigned char *packet, unsigned int textureBase, int bufferIndex,
    int height, int width)
{
    unsigned char *cursor;
    int tileRows = height >> 4;
    int tileColumns = width >> 4;
    int row;

    *(unsigned long long *)(packet + 0x00) = 0x0000000010000003ULL;
    *(unsigned long long *)(packet + 0x08) = 0;
    *(unsigned long long *)(packet + 0x10) = 0x1000000000000002ULL;
    *(unsigned long long *)(packet + 0x18) = 0x000000000000000EULL;
    *(unsigned long long *)(packet + 0x20) =
        ((unsigned long long)((long long)g_streamTexturePacketTemplateWord_Metropolis >> 8)
         << 32) | 0x0008000000000000ULL;
    *(unsigned long long *)(packet + 0x28) = 0x0000000000000050ULL;
    *(unsigned long long *)(packet + 0x30) = 0x0000001000000010ULL;
    *(unsigned long long *)(packet + 0x38) = 0x0000000000000052ULL;

    cursor = packet + 0x40;
    for (row = 0; row < tileRows; ++row) {
        int column;

        for (column = 0; column < tileColumns; ++column) {
            *(unsigned long long *)(cursor + 0x00) = 0x0000000010000004ULL;
            *(unsigned long long *)(cursor + 0x08) = 0;
            *(unsigned long long *)(cursor + 0x10) = 0x1000000000000002ULL;
            *(unsigned long long *)(cursor + 0x18) = 0x000000000000000EULL;
            *(unsigned long long *)(cursor + 0x20) =
                ((unsigned long long)(unsigned int)(row << 4) << 32) |
                ((unsigned long long)(unsigned int)(column << 4) << 48);
            *(unsigned long long *)(cursor + 0x28) = 0x0000000000000051ULL;
            *(unsigned long long *)(cursor + 0x30) = 0;
            *(unsigned long long *)(cursor + 0x38) = 0x0000000000000053ULL;
            *(unsigned long long *)(cursor + 0x40) = 0x0800000000000040ULL;
            *(unsigned long long *)(cursor + 0x48) = 0;
            *(unsigned int *)(cursor + 0x50) = 0x30000040u;
            *(unsigned int *)(cursor + 0x54) = textureBase & 0x0FFFFFFFu;
            *(unsigned long long *)(cursor + 0x58) = 0;

            textureBase += 0x400;
            cursor += 0x60;
        }
    }

    *(unsigned int *)(cursor + 0x00) = 0x20000000u;
    *(unsigned int *)(cursor + 0x04) =
        g_streamUploadBufferAddresses_Metropolis[bufferIndex];
    *(unsigned int *)(cursor + 0x08) = 0;
    *(unsigned int *)(cursor + 0x0C) = 0;

    streamCopyEmitUploadAndStatusTextDma_Metropolis(
        (unsigned int *)((g_streamUploadBufferAddresses_Metropolis[bufferIndex]
                          & 0x0FFFFFFFu) | 0x20000000u),
        1);
}
