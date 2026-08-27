/* Terrain-record and embedded GS-packet relocation
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_levelTerrainRecordBegin_Metropolis;            /* 0x249020 */
extern int g_levelTerrainRecordCount_Metropolis;                       /* 0x249024 */
extern float g_levelTerrainScale_Metropolis;                           /* 0x24902c */
extern float g_levelTerrainScaleTimes6_Metropolis;                     /* 0x249030 */
extern float g_levelTerrainScaleTimes4_Metropolis;                     /* 0x249034 */
extern float g_levelTerrainScaleTimes2_Metropolis;                     /* 0x249038 */
extern int g_levelTerrainHeaderWord_Metropolis;                        /* 0x264e98 */
extern int g_levelTexturePageBase_Metropolis;                          /* 0x1fc5f0 */
extern void gfxRebuildTerrainLodCurve_Metropolis(void);

static int levelTerrainPlzcwScalar(int value)
{
    unsigned int bits = value < 0 ? ~(unsigned int)value : (unsigned int)value;
    int count = 0;
    int bit;
    for (bit = 31; bit >= 0 && ((bits >> bit) & 1) == 0; --bit)
        ++count;
    return count - 1;
}

/* levelLoadRelocateTerrainPackets  177 instructions
 * contract : (terrainHeader,spriteRecordBase) -> void; publishes terrain scale/count state, relocates record packet pointers, and rewrites each 0x50-byte embedded GS packet from its indexed sprite descriptor
 * confidence: high -- header globals, scale multiples, pointer base, both loop strides/counts, overlapping packet reads, sprite offsets, plzcw exponents, clamps, and six qword writes are proven
 * matchable: NO -- retail uses MMI `plzcw` for sprite width and height in every embedded packet
 * risks    : every count, pointer, packet offset, and sprite index is unchecked; repeated invocation relocates record pointers again
 */
void levelLoadRelocateTerrainPackets_Metropolis(
    unsigned char *terrainHeader, unsigned char *spriteRecordBase)
{
    unsigned char *records;
    int i;

    g_levelTerrainRecordCount_Metropolis = *(int *)(terrainHeader + 4);
    g_levelTerrainScale_Metropolis = *(float *)(terrainHeader + 8);
    g_levelTerrainScaleTimes6_Metropolis = g_levelTerrainScale_Metropolis * 6.0f;
    g_levelTerrainScaleTimes4_Metropolis = g_levelTerrainScale_Metropolis * 4.0f;
    g_levelTerrainHeaderWord_Metropolis = *(int *)(terrainHeader + 0x0C);
    g_levelTerrainScaleTimes2_Metropolis =
        g_levelTerrainScale_Metropolis + g_levelTerrainScale_Metropolis;
    gfxRebuildTerrainLodCurve_Metropolis();

    records = terrainHeader + *(unsigned int *)terrainHeader;
    g_levelTerrainRecordBegin_Metropolis = records;
    for (i = 0; i < g_levelTerrainRecordCount_Metropolis; ++i) {
        unsigned char *record = records + i * 0x40;
        *(unsigned char **)(record + 0x10) =
            records + *(unsigned int *)(record + 0x10);
    }

    for (i = 0; i < g_levelTerrainRecordCount_Metropolis; ++i) {
        unsigned char *record = records + i * 0x40;
        int packetCount = record[0x28];
        int j;
        for (j = 0; j < packetCount; ++j) {
            unsigned long long *packet = (unsigned long long *)(
                *(unsigned char **)(record + 0x10) +
                *(unsigned short *)(record + 0x1C) + j * 0x50);
            unsigned long long old0 = packet[0];
            unsigned long long old2 = packet[2];
            unsigned long long old4 = packet[4];
            int spriteIndex = (int)old0;
            unsigned char *sprite = spriteRecordBase + spriteIndex * 0x10;
            int signedWidth = *(short *)(sprite + 4);
            int widthLog2 = 30 - levelTerrainPlzcwScalar(signedWidth);
            int heightLog2 =
                30 - levelTerrainPlzcwScalar(*(short *)(sprite + 6));
            int widthBlocks64 = signedWidth >> 6;
            int widthBlocks128 = signedWidth >> 7;
            int pageBase = g_levelTexturePageBase_Metropolis >> 8;
            if (widthBlocks64 < 1) widthBlocks64 = 1;
            if (widthBlocks128 < 1) widthBlocks128 = 1;

            packet[0] =
                ((unsigned long long)(long long)widthBlocks64 << 14) |
                ((unsigned long long)(long long)widthLog2 << 26) |
                0x1300000ULL |
                ((unsigned long long)(long long)heightLog2 << 30) |
                ((unsigned long long)(long long)
                    (*(short *)(sprite + 0x0A) + pageBase) << 37) |
                0x400000000ULL | 0x8000000000000000ULL;
            packet[2] =
                ((unsigned long long)(long long)
                    (*(short *)(sprite + 8) - 1) << 2) |
                ((unsigned long long)(long long)
                    *(int *)((unsigned char *)packet + 0x14) << 6) |
                0x20ULL | ((unsigned long long)(long long)(int)old2 << 32);
            packet[4] = (unsigned long long)(long long)(int)old4 |
                ((unsigned long long)(long long)
                    *(int *)((unsigned char *)packet + 0x24) << 2) |
                ((unsigned long long)(long long)spriteIndex << 24);
            packet[6] =
                ((unsigned long long)(long long)widthBlocks128 << 14) |
                ((unsigned long long)(long long)
                    (*(short *)(sprite + 0x0C) + pageBase) << 20) |
                ((unsigned long long)(long long)
                    (*(short *)(sprite + 0x0E) + pageBase) << 40) |
                0x400000000ULL | 0x40000000000000ULL;
            packet[8] = 0;
        }
    }
}
