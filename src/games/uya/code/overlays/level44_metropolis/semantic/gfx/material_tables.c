/* Material register patching, point-light detachment, and TIE color propagation (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_gfxWorldRootIndices_Metropolis[];                           /* 0x2b4c60 */
extern unsigned char *g_gfxWorldContexts_Metropolis[];                   /* 0x2b31e0 */
extern short g_gfxWorldMaterialPatches_Metropolis[][2];                  /* 0x2b4760 */
extern int g_gfxWorldBucketBase_Metropolis;                              /* 0x248f78 */
extern int g_gfxTerrainBucketBase_Metropolis;                            /* 0x249020 */
extern int g_gfxTerrainInstanceBucketBase_Metropolis;                    /* 0x249064 */
extern int g_gfxTerrainInstanceDataBase_Metropolis;                      /* 0x249074 */
extern unsigned char *g_gfxTerrainClassTable_Metropolis[];               /* 0x2b6c00 */
extern int g_gfxTerrainMaterialLists_Metropolis[];                       /* 0x2b6400 */
extern short g_gfxTerrainMaterialPatches_Metropolis[][2];                /* 0x2b6100 */

static unsigned int patchLow14WithSignedShort(unsigned int word, short patch)
{
    return (word & 0xFFFFC000) | (int)patch;
}

/* gfxPatchWorldMaterialTextureRegs  65 instructions
 * contract : () -> void; walks world contexts/submeshes and patches two material register words from byte-indexed mappings
 * confidence: high -- root termination, nested counts/strides, record-base formula, mapping stride, signed patch ORs, and live count reload are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : every table index, context pointer, mesh pointer, and record count is trusted
 *
 * Root indices form a contiguous signed list terminated below zero. Each context has a signed
 * submesh count; each mesh's records begin at `mesh+0x20 + mesh[+0x14]*16` and stride 0x40. A zero
 * first/second mapping leaves record +0x30/+0x20 unchanged respectively. Nonzero signed halfwords
 * are ORed after clearing low 14 bits, so negative mappings sign-fill the whole word.
 */
void gfxPatchWorldMaterialTextureRegs_Metropolis(void)
{
    int *root = g_gfxWorldRootIndices_Metropolis;
    while (*root >= 0) {
        unsigned char *context = g_gfxWorldContexts_Metropolis[*root++];
        int submeshCount = *(short *)(context + 0x28);
        int submesh;
        for (submesh = 0; submesh < submeshCount; ++submesh) {
            unsigned char *mesh = *(unsigned char **)(context + 0x40 + submesh * 8);
            int recordCount = *(int *)(mesh + 0x10);
            unsigned char *record = mesh + 0x20 + *(int *)(mesh + 0x14) * 16;
            int i;
            for (i = 0; i < recordCount; ++i, record += 0x40) {
                short *mapping = g_gfxWorldMaterialPatches_Metropolis[record[0x13]];
                if (mapping[0] != 0)
                    *(unsigned int *)(record + 0x30) =
                        patchLow14WithSignedShort(*(unsigned int *)(record + 0x30), mapping[0]);
                if (mapping[1] != 0)
                    *(unsigned int *)(record + 0x20) =
                        patchLow14WithSignedShort(*(unsigned int *)(record + 0x20), mapping[1]);
            }
        }
    }
}

/* gfxPatchTerrainMaterialRegs  39 instructions
 * contract : () -> void; walks linked terrain record spans and patches two register words from material mappings
 * confidence: high -- node layout, 0x50 record stride, byte index, signed patches, conditional lanes, and termination are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : list pointers/counts and material indices are unchecked
 */
void gfxPatchTerrainMaterialRegs_Metropolis(void)
{
    int *node = g_gfxTerrainMaterialLists_Metropolis;
    if (node[0] != 0) {
        for (;;) {
            unsigned char *record = (unsigned char *)node[0];
            int count = node[1];
            while (count > 0) {
                short *mapping = g_gfxTerrainMaterialPatches_Metropolis[record[0x23]];
                if (mapping[0] != 0)
                    *(unsigned int *)(record + 0x00) =
                        patchLow14WithSignedShort(*(unsigned int *)(record + 0x00), mapping[0]);
                if (mapping[1] != 0)
                    *(unsigned int *)(record + 0x30) =
                        patchLow14WithSignedShort(*(unsigned int *)(record + 0x30), mapping[1]);
                --count;
                record += 0x50;
            }
            if (node[2] == 0) break;
            node += 2;
        }
    }
}

static unsigned short removePackedPointLightSlot(unsigned short slots, unsigned int lightSlot)
{
    unsigned int value = slots;
    if ((value & 0x000F) == lightSlot)
        return (slots >> 4) | 0xF000;
    if ((value & 0x00F0) == lightSlot << 4)
        return (slots >> 4 & 0x0FF0) | (value & 0x000F) | 0xF000;
    if ((value & 0x0F00) == lightSlot << 8)
        return (slots >> 4 & 0x0F00) | (value & 0x00FF) | 0xF000;
    if ((value & 0xF000) == lightSlot << 12)
        return value | 0xF000;
    return slots;
}

static void removePointLightFromObjects(
    unsigned short *begin, unsigned short *end, unsigned int lightSlot,
    int recordBase, int stride, int slotsOffset, int emptyFlagOffset, int orEmptyFlag)
{
    for (;;) {
        unsigned short index = *begin; /* retail preloads once even when begin == end */
        unsigned char *record;
        unsigned short oldSlots;
        unsigned short newSlots;
        if (begin == end) return;
        ++begin;
        record = (unsigned char *)(recordBase + index * stride);
        oldSlots = *(unsigned short *)(record + slotsOffset);
        newSlots = removePackedPointLightSlot(oldSlots, lightSlot);
        if (newSlots != oldSlots ||
            ((oldSlots & 0xF000) == lightSlot << 12)) {
            *(unsigned short *)(record + slotsOffset) = newSlots;
            if (newSlots == 0xFFFF) {
                if (orEmptyFlag) record[emptyFlagOffset] |= 1;
                else record[emptyFlagOffset] = 1;
            }
        }
    }
}

/* ShrubDetachPointLight  66 instructions
 * contract : (begin,end,slot) -> void; removes a light-slot nibble from each shrub (+0x1e mask, +0x1b dirty)
 * confidence: high -- preload-before-end-test, 0x20 stride, offsets, four priority cases, compaction, and empty flag are proven
 * matchable: NO -- mechanical retail classes: trapping-arithmetic:add,trapping-arithmetic:addi; evidence: Trapping arithmetic — NO
 * risks    : ranges, indices, and slot are unchecked; only the first matching occurrence is removed
 */
void ShrubDetachPointLight_Metropolis(
    unsigned short *begin, unsigned short *end, unsigned int slot)
{
    removePointLightFromObjects(begin, end, slot, g_gfxWorldBucketBase_Metropolis,
                              0x20, 0x1E, 0x1B, 0);
}

/* TfragDetachPointLight  66 instructions
 * contract : (begin,end,slot) -> void; removes a light-slot nibble from each tfrag (+0x36 mask, +0x35 dirty)
 * confidence: high -- preload-before-end-test, 0x40 stride, offsets, four priority cases, compaction, and empty flag are proven
 * matchable: NO -- mechanical retail classes: trapping-arithmetic:add,trapping-arithmetic:addi; evidence: Trapping arithmetic — NO
 * risks    : ranges, indices, and slot are unchecked; only the first matching occurrence is removed
 */
void TfragDetachPointLight_Metropolis(
    unsigned short *begin, unsigned short *end, unsigned int slot)
{
    removePointLightFromObjects(begin, end, slot, g_gfxTerrainBucketBase_Metropolis,
                              0x40, 0x36, 0x35, 0);
}

/* TieDetachPointLight  66 instructions
 * contract : (begin,end,slot) -> void; removes a TIE light-slot nibble (+0x1a mask, +0x1e dirty bit 0)
 * confidence: high -- preload-before-end-test, 0x20 stride, offsets, priority/compaction, and OR flag are proven
 * matchable: NO -- mechanical retail classes: trapping-arithmetic:add,trapping-arithmetic:addi; evidence: Trapping arithmetic — NO
 * risks    : ranges, indices, and slot are unchecked; only the first matching occurrence is removed
 */
void TieDetachPointLight_Metropolis(
    unsigned short *begin, unsigned short *end, unsigned int slot)
{
    removePointLightFromObjects(begin, end, slot, g_gfxTerrainInstanceBucketBase_Metropolis,
                              0x20, 0x1A, 0x1E, 1);
}

/* gfxSetTerrainInstanceRgb  62 instructions
 * contract : (instance,red,green,blue) -> void; stores quarter-resolution RGB and propagates a packed color to referenced instance words
 * confidence: high -- flag, unmasked channel shifts, sentinel, class indirection, offset list, packed word, and loop are proven
 * matchable: NO -- hand-written assembly uses trapping `addi`/`add` throughout and works from `$at/$v0/$v1`
 * risks    : channels above 255 contaminate neighboring fields; all class/list offsets are trusted
 */
void gfxSetTerrainInstanceRgb_Metropolis(
    unsigned char *instance, unsigned int red, unsigned int green, unsigned int blue)
{
    unsigned int redQuarter = red >> 2;
    unsigned int greenQuarter = green >> 2;
    unsigned int blueQuarter = blue >> 2;
    unsigned short instanceIndex;
    unsigned char *classData;
    unsigned short listOffset;
    unsigned short *list;
    unsigned int count;
    unsigned int packed;
    int targetBase;

    instance[0x1E] |= 2;
    *(unsigned int *)(instance + 0) = (*(unsigned int *)(instance + 0) & 0xFFFFFFC0) | redQuarter;
    *(unsigned int *)(instance + 4) = (*(unsigned int *)(instance + 4) & 0xFFFFFFC0) | greenQuarter;
    *(unsigned int *)(instance + 8) = (*(unsigned int *)(instance + 8) & 0xFFFFFFC0) | blueQuarter;
    instanceIndex = *(unsigned short *)(instance + 0x14);
    if (instanceIndex == 0xFFFF) return;

    targetBase = g_gfxTerrainInstanceDataBase_Metropolis + instanceIndex * 0x10;
    classData = g_gfxTerrainClassTable_Metropolis[instance[0x1D]];
    listOffset = *(unsigned short *)(classData + instance[0x1F] * 2 + 0x78);
    if (listOffset == 0) return;
    list = (unsigned short *)(*(int *)(classData + 0x34) + listOffset);
    count = *list++;
    packed = (redQuarter << 2) | (greenQuarter << 10) |
             (blueQuarter << 18) | 0x80000000;
    while (count-- > 0) {
        unsigned short targetOffset = *list++;
        *(unsigned int *)(targetBase + targetOffset) = packed;
    }
}
