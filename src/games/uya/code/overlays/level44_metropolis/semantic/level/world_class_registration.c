/* World-class registration, pointer relocation, and packet patching
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern int g_levelWorldClassCount_Metropolis;                          /* 0x248f70 */
extern unsigned char g_levelWorldIndexByClassId_Metropolis[];          /* 0x2b3360 */
extern short g_levelWorldClassIdByIndex_Metropolis[];                  /* 0x2b32e0 */
extern unsigned char *g_levelWorldClassRecords_Metropolis[];           /* 0x2b31e0 */
extern int g_levelWorldClassRadiusScaled_Metropolis[];                 /* 0x2b4b60 */
extern unsigned char g_levelWorldTextureRemaps_Metropolis[][16];       /* 0x2b5160 */
extern unsigned long long g_mobyFallbackClassResourceGlobals_Metropolis[]; /* 0x264d00 */
extern int g_levelTexturePageBase_Metropolis;                          /* 0x1fc5f0 */
extern int g_gfxTerrainScratchVisibilityCount_Metropolis;              /* 0x249060 */
extern unsigned char g_levelTerrainIndexByClassId_Metropolis[];        /* 0x2b6f00 */
extern short g_levelTerrainClassIdByIndex_Metropolis[];                /* 0x2b6e00 */
extern unsigned char *g_gfxTerrainClassTable_Metropolis[];             /* 0x2b6c00 */
extern int g_gfxTerrainScratchThresholds_Metropolis[];                 /* 0x2bdf00 */
extern unsigned char g_gfxTerrainScratchBucketLists_Metropolis[][16];  /* 0x2be300 */

static int levelWorldPlzcwScalar(int value)
{
    unsigned int bits = value < 0 ? ~(unsigned int)value : (unsigned int)value;
    int count = 0;
    int bit;
    for (bit = 31; bit >= 0 && ((bits >> bit) & 1) == 0; --bit)
        ++count;
    return count - 1;
}

static unsigned long long levelWorldPacketXy(
    int x, int y, int baseField)
{
    return ((unsigned long long)(long long)(baseField - 1) << 2) |
        ((unsigned long long)(long long)y << 6) | 0x20ULL |
        ((unsigned long long)(long long)x << 32);
}

/* levelLoadRegisterWorldClassRecord  358 instructions
 * contract : (record,spriteBase,textureRemap,primarySprite,classId) -> void; registers one world class, relocates its child pointers, builds its primary packet, copies the remap, and patches every nested packet
 * confidence: high -- hidden fifth lane, bidirectional maps, scale rounding, pointer strides, fallback scan, primary/nested packet layouts, remap lookup, both sprite paths, and live counts are proven
 * matchable: NO -- retail uses MMI `plzcw` for primary and nested sprite dimensions
 * risks    : class ids/counts, offsets, remap indices, fallback scans, and sprite indices are unchecked; repeated invocation relocates pointers again
 */
void levelLoadRegisterWorldClassRecord_Metropolis(
    unsigned char *record, unsigned char *spriteBase,
    const unsigned char textureRemap[16], const short *primarySprite,
    int classId)
{
    int worldIndex = g_levelWorldClassCount_Metropolis;
    unsigned char *primaryPacket;
    int group;

    g_levelWorldIndexByClassId_Metropolis[classId] = (unsigned char)worldIndex;
    g_levelWorldClassIdByIndex_Metropolis[worldIndex] = (short)classId;
    g_levelWorldClassRecords_Metropolis[worldIndex] = record;
    *(short *)(record + 0x26) = (short)worldIndex;
    g_levelWorldClassRadiusScaled_Metropolis[worldIndex] =
        (int)lrintf(*(float *)(record + 0x10) * 1024.0f);
    g_levelWorldClassCount_Metropolis = worldIndex + 1;
    *(int *)(record + 0x18) = 0;
    *(short *)(record + 0x16) = 0;
    if (*(unsigned int *)(record + 0x2C) != 0)
        *(unsigned char **)(record + 0x2C) =
            record + *(unsigned int *)(record + 0x2C);
    for (group = 0; group < *(short *)(record + 0x28); ++group) {
        unsigned int *pointer = (unsigned int *)(record + 0x40 + group * 8);
        *pointer += (unsigned int)record;
    }

    primaryPacket = record + *(unsigned int *)(record + 0x1C);
    if (*(unsigned int *)(record + 0x1C) != 0) {
        int x;
        int y;
        *(unsigned char **)(record + 0x1C) = primaryPacket;
        x = *(int *)(primaryPacket + 0x10);
        y = *(int *)(primaryPacket + 0x14);
        if (primarySprite == 0) {
            int fallbackIndex = 0;
            unsigned long long *probe =
                g_mobyFallbackClassResourceGlobals_Metropolis + 3;
            while (*probe != 0) {
                ++fallbackIndex;
                probe += 3;
            }
            *(unsigned long long *)(primaryPacket + 0x10) =
                (g_mobyFallbackClassResourceGlobals_Metropolis[
                    fallbackIndex * 3 + 1] & 0x1C) |
                ((unsigned long long)(long long)y << 6) | 0x20ULL |
                ((unsigned long long)(long long)x << 32);
            *(unsigned long long *)(primaryPacket + 0x20) =
                g_mobyFallbackClassResourceGlobals_Metropolis[
                    fallbackIndex * 3 + 0];
            *(unsigned long long *)(primaryPacket + 0x30) =
                g_mobyFallbackClassResourceGlobals_Metropolis[
                    fallbackIndex * 3 + 2];
        } else {
            int blocks[4];
            int pageBase = g_levelTexturePageBase_Metropolis >> 8;
            int i;
            int widthLog2 = 30 - levelWorldPlzcwScalar(primarySprite[0]);
            int heightLog2 = 30 - levelWorldPlzcwScalar(primarySprite[1]);
            for (i = 0; i < 4; ++i) {
                blocks[i] = primarySprite[0] >> (i + 6);
                if (blocks[i] < 1) blocks[i] = 1;
            }
            *(unsigned long long *)(primaryPacket + 0x10) =
                levelWorldPacketXy(x, y, primarySprite[2]);
            *(unsigned long long *)(primaryPacket + 0x20) =
                (unsigned long long)(long long)(primarySprite[4] + pageBase) |
                ((unsigned long long)(long long)blocks[0] << 14) |
                ((unsigned long long)(long long)widthLog2 << 26) |
                0x1300000ULL |
                ((unsigned long long)(long long)heightLog2 << 30) |
                ((unsigned long long)(long long)(primarySprite[3] + pageBase) << 37) |
                0x400000000ULL | 0x8000000000000000ULL;
            *(unsigned long long *)(primaryPacket + 0x30) =
                (unsigned long long)(long long)(primarySprite[5] + pageBase) |
                ((unsigned long long)(long long)blocks[1] << 14) |
                ((unsigned long long)(long long)(primarySprite[6] + pageBase) << 20) |
                ((unsigned long long)(long long)blocks[2] << 34) |
                ((unsigned long long)(long long)(primarySprite[7] + pageBase) << 40) |
                ((unsigned long long)(long long)blocks[3] << 54);
        }
    }

    worldIndex = g_levelWorldIndexByClassId_Metropolis[classId];
    *(unsigned long long *)&g_levelWorldTextureRemaps_Metropolis[worldIndex][0] =
        *(const unsigned long long *)&textureRemap[0];
    *(unsigned long long *)&g_levelWorldTextureRemaps_Metropolis[worldIndex][8] =
        *(const unsigned long long *)&textureRemap[8];

    for (group = 0; group < *(short *)(record + 0x28); ++group) {
        unsigned char *groupRecord = *(unsigned char **)(record + 0x40 + group * 8);
        int packetCount = *(int *)(groupRecord + 0x10);
        unsigned long long *packet = (unsigned long long *)(
            groupRecord + 0x20 + *(int *)(groupRecord + 0x14) * 0x10);
        int packetIndex;
        for (packetIndex = 0; packetIndex < packetCount;
             ++packetIndex, packet += 8) {
            int sourceIndex = (int)packet[4];
            unsigned char remapped =
                g_levelWorldTextureRemaps_Metropolis[worldIndex][sourceIndex];
            int x = (int)packet[0];
            int y = *(int *)((unsigned char *)packet + 4);
            int field10 = (int)packet[2];
            int field14 = *(int *)((unsigned char *)packet + 0x14);
            if (spriteBase == 0) {
                unsigned long long *resource =
                    g_mobyFallbackClassResourceGlobals_Metropolis + remapped * 3;
                packet[0] = (resource[1] & 0x1C) |
                    ((unsigned long long)(long long)y << 6) | 0x20ULL |
                    ((unsigned long long)(long long)x << 32);
                packet[2] = (unsigned long long)(long long)field10 |
                    ((unsigned long long)(long long)field14 << 2) |
                    ((unsigned long long)remapped << 24);
                packet[4] = resource[2];
                packet[6] = resource[0];
            } else {
                unsigned char *sprite = spriteBase + remapped * 0x10;
                int width = *(short *)(sprite + 4);
                int blocks64 = width >> 6;
                int blocks128 = width >> 7;
                int widthLog2 = 30 - levelWorldPlzcwScalar(width);
                int heightLog2 =
                    30 - levelWorldPlzcwScalar(*(short *)(sprite + 6));
                int pageBase = g_levelTexturePageBase_Metropolis >> 8;
                if (blocks64 < 1) blocks64 = 1;
                if (blocks128 < 1) blocks128 = 1;
                packet[0] = levelWorldPacketXy(
                    x, y, *(short *)(sprite + 8));
                packet[2] = (unsigned long long)(long long)field10 |
                    ((unsigned long long)(long long)field14 << 2) |
                    ((unsigned long long)remapped << 24);
                packet[4] =
                    ((unsigned long long)(long long)blocks128 << 14) |
                    ((unsigned long long)(long long)
                        (*(short *)(sprite + 0x0C) + pageBase) << 20) |
                    ((unsigned long long)(long long)
                        (*(short *)(sprite + 0x0E) + pageBase) << 40) |
                    0x400000000ULL | 0x40000000000000ULL;
                packet[6] =
                    ((unsigned long long)(long long)blocks64 << 14) |
                    ((unsigned long long)(long long)widthLog2 << 26) |
                    0x1300000ULL |
                    ((unsigned long long)(long long)heightLog2 << 30) |
                    ((unsigned long long)(long long)
                        (*(short *)(sprite + 0x0A) + pageBase) << 37) |
                    0x400000000ULL | 0x8000000000000000ULL;
            }
        }
    }
}

/* func_00460908  245 instructions
 * contract : (terrain record, sprite table or null, 16-byte remap, class id) -> registered record
 * confidence: high
 * risks    : counts, offsets, class/remap indices, sprite dimensions, and packet storage are unchecked; repeat calls relocate twice
 * matchable : no -- retail uses R5900 MMI `plzcw` for both sprite dimensions;
 *             the portable scalar helper preserves its values but not its opcode
 *
 * ## REGISTERS AND RELOCATES A TERRAIN CLASS, THEN PATCHES EVERY MATERIAL PACKET
 *
 * This is the terrain sibling of `levelLoadRegisterWorldClassRecord`. It publishes
 * both class maps, rounds radius times 1024 with `cvt.w.s`, relocates three nested
 * list families plus the packet list, installs default bounds for absent families,
 * copies the 16-byte material remap, and rewrites every 0x50-byte packet from either
 * the fallback resource table or the supplied 0x10-byte sprite table.
 */
void func_00460908(
    unsigned char *record,
    const unsigned char *spriteBase,
    const unsigned char textureRemap[16],
    int classId)
{
    int terrainIndex = g_gfxTerrainScratchVisibilityCount_Metropolis;
    int group;
    unsigned char *packet;

    g_levelTerrainIndexByClassId_Metropolis[classId] = (unsigned char)terrainIndex;
    g_levelTerrainClassIdByIndex_Metropolis[terrainIndex] = (short)classId;
    g_gfxTerrainClassTable_Metropolis[terrainIndex] = record;
    *(short *)(record + 0x46) = (short)terrainIndex;
    g_gfxTerrainScratchThresholds_Metropolis[terrainIndex] =
        (int)lrintf(*(float *)(record + 0x48) * 1024.0f);
    g_gfxTerrainScratchVisibilityCount_Metropolis = terrainIndex + 1;

    *(int *)(record + 0x20) = -1;
    *(short *)(record + 0x3E) = 0;
    for (group = 0; group < 3; ++group) {
        int *listPointer = (int *)(record + group * 4);
        if (*listPointer != 0) {
            unsigned char *list = record + *listPointer;
            int item;
            *listPointer = (int)list;
            for (item = 0; item < record[0x0C + group]; ++item) {
                int *relative = (int *)(list + item * 0x10);
                *relative += (int)list;
            }
        }
    }

    if (record[0x0D] == 0)
        *(unsigned int *)(record + 0x14) = 0x45FFF000u;
    if (record[0x0E] == 0)
        *(unsigned int *)(record + 0x18) = 0x46000000u;
    *(int *)(record + 0x30) = 0;
    *(unsigned char **)(record + 0x34) = record + *(unsigned int *)(record + 0x34);
    *(unsigned char **)(record + 0x1C) = record + *(unsigned int *)(record + 0x1C);

    terrainIndex = g_levelTerrainIndexByClassId_Metropolis[classId];
    *(unsigned long long *)&g_gfxTerrainScratchBucketLists_Metropolis[terrainIndex][0] =
        *(const unsigned long long *)&textureRemap[0];
    *(unsigned long long *)&g_gfxTerrainScratchBucketLists_Metropolis[terrainIndex][8] =
        *(const unsigned long long *)&textureRemap[8];

    packet = *(unsigned char **)(record + 0x1C);
    for (group = 0; group < record[0x0F]; ++group, packet += 0x50) {
        unsigned char remapped =
            g_gfxTerrainScratchBucketLists_Metropolis[terrainIndex][packet[0x33]];
        unsigned long long *words = (unsigned long long *)packet;
        int field10 = *(int *)(packet + 0x10);
        int field14 = *(int *)(packet + 0x14);
        int field30 = *(int *)(packet + 0x30);
        int field34 = *(int *)(packet + 0x34);

        if (spriteBase == 0) {
            unsigned long long *resource =
                g_mobyFallbackClassResourceGlobals_Metropolis + remapped * 3;
            words[0] = resource[0];
            words[2] = (resource[1] & 0x1CULL) |
                ((unsigned long long)(long long)field14 << 6) | 0x20ULL |
                ((unsigned long long)(long long)field10 << 32);
            words[4] = resource[2];
            words[6] = (unsigned long long)(long long)field30 |
                ((unsigned long long)(long long)field34 << 2) |
                ((unsigned long long)remapped << 24);
        } else {
            const unsigned char *sprite = spriteBase + remapped * 0x10;
            int width = *(const unsigned short *)(sprite + 4);
            int height = *(const short *)(sprite + 6);
            int blocks64 = width >> 6;
            int blocks128 = width >> 7;
            int widthLog2 = 30 - levelWorldPlzcwScalar(width);
            int heightLog2 = 30 - levelWorldPlzcwScalar(height);
            int pageBase = g_levelTexturePageBase_Metropolis >> 8;

            if (blocks64 < 1) blocks64 = 1;
            if (blocks128 < 1) blocks128 = 1;
            words[0] = ((unsigned long long)(long long)blocks64 << 14) |
                ((unsigned long long)(long long)widthLog2 << 26) | 0x1300000ULL |
                ((unsigned long long)(long long)heightLog2 << 30) |
                ((unsigned long long)(long long)
                    (*(const short *)(sprite + 0x0A) + pageBase) << 37) |
                0x400000000ULL | 0x8000000000000000ULL;
            words[2] = ((unsigned long long)(long long)
                    (*(const short *)(sprite + 8) - 1) << 2) |
                ((unsigned long long)(long long)field14 << 6) | 0x20ULL |
                ((unsigned long long)(long long)field10 << 32);
            words[4] = ((unsigned long long)(long long)blocks128 << 14) |
                ((unsigned long long)(long long)
                    (*(const short *)(sprite + 0x0C) + pageBase) << 20) |
                ((unsigned long long)(long long)
                    (*(const short *)(sprite + 0x0E) + pageBase) << 40) |
                0x400000000ULL | 0x40000000000000ULL;
            words[6] = (unsigned long long)(long long)field30 |
                ((unsigned long long)(long long)field34 << 2) |
                ((unsigned long long)remapped << 24);
        }
    }
}
