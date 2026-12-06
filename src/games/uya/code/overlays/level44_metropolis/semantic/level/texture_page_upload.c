/* Loading texture-page descriptor construction and upload
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct LevelTexturePageInput {
    int format;
    unsigned int packedDimensions;
    int fallbackDataOffset;
    int dataOffset;
} LevelTexturePageInput;

extern int g_levelTexturePageBase_Metropolis;                           /* 0x1fc5f0 */
extern int g_levelFallbackTexturePageBase_Metropolis;                  /* 0x1fc604 */
extern int g_gsTextureAllocationCursor_Metropolis;                     /* 0x240470 */
extern int g_gsTextureAllocationLimit_Metropolis;                      /* 0x240474 */

extern void func_0x00139ea0(
    void *descriptor, int base, int blockWidth, int format,
    int field8, int field9, int width, int height);
extern void func_0x001264e0(int value);
extern void func_0x0013a1c8(void *descriptor, const void *source);
extern void func_0x001331a0(int arg0, int arg1);

/* levelLoadUploadTexturePages  155 instructions
 * contract : (imageBase,pageCount,fallbackCount,pageTable) -> void; builds and uploads primary and fallback texture descriptors while advancing allocation cursors
 * confidence: high -- eight-lane descriptor ABI, all formats, cursor increments/clamps, record/data offsets, yield/upload/sync order, and fallback-base arithmetic are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : unknown primary formats upload an uninitialized or stale stack descriptor; counts, dimensions, offsets, and signed products are unchecked
 */
void levelLoadUploadTexturePages_Metropolis(
    int imageBase, int pageCount, int fallbackCount,
    const LevelTexturePageInput *pageTable)
{
    unsigned char descriptor[96]; /* deliberately uninitialized */
    int cursor = g_levelTexturePageBase_Metropolis;

    g_gsTextureAllocationLimit_Metropolis = cursor;
    g_gsTextureAllocationCursor_Metropolis = cursor;
    while (pageCount > 0) {
        unsigned int packed = pageTable->packedDimensions;
        unsigned int width = packed & 0xFFFF;
        int height = (int)packed >> 16;

        if (pageTable->format == 0x13) {
            int blocks = (int)width >> 6;
            int allocation = (int)(width * (unsigned int)height);
            if (blocks == 0) blocks = 1;
            func_0x00139ea0(
                descriptor, (short)(cursor >> 8), blocks, 0x13,
                0, 0, (short)width, height);
            if (allocation < 0x100) allocation = 0x100;
            cursor += allocation;
            g_gsTextureAllocationCursor_Metropolis = cursor;
        } else if (pageTable->format == 2) {
            func_0x00139ea0(
                descriptor, (short)(cursor >> 8), 1, 2,
                0, 0, 16, 16);
            cursor += 0x200;
            g_gsTextureAllocationCursor_Metropolis = cursor;
        } else if (pageTable->format == 0) {
            func_0x00139ea0(
                descriptor, (short)(cursor >> 8), 1, 0,
                0, 0, 16, 16);
            cursor += 0x400;
            g_gsTextureAllocationCursor_Metropolis = cursor;
        }

        --pageCount;
        func_0x001264e0(0);
        func_0x0013a1c8(
            descriptor,
            (const void *)(imageBase + pageTable->dataOffset));
        func_0x001331a0(0, 0);
        ++pageTable;
    }

    g_gsTextureAllocationLimit_Metropolis =
        g_gsTextureAllocationCursor_Metropolis;
    if (fallbackCount > 0) {
        int fallbackBase = g_levelFallbackTexturePageBase_Metropolis;
        do {
            unsigned int packed = pageTable->packedDimensions;
            unsigned int width = packed & 0xFFFF;
            int height = (int)packed >> 16;
            int blocks = (int)width >> 6;
            if (blocks == 0) blocks = 1;
            func_0x00139ea0(
                descriptor, (short)(fallbackBase >> 8), blocks, 0x1B,
                0, 0, (short)width, height);
            fallbackBase += (int)(width * (unsigned int)height * 4u);
            --fallbackCount;
            func_0x001264e0(0);
            func_0x0013a1c8(
                descriptor,
                (const void *)(imageBase + pageTable->fallbackDataOffset));
            func_0x001331a0(0, 0);
            ++pageTable;
        } while (fallbackCount != 0);
    }
}
