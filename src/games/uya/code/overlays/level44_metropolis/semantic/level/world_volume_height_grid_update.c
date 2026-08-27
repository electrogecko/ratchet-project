/* World-volume height-grid update and seam propagation
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern int g_worldVolumeWriteBank_Metropolis;                           /* 0x245060 */
extern int g_worldVolumeReadBank_Metropolis;                            /* 0x245068 */
extern float g_worldGridOffsetX_Metropolis;                             /* 0x245088 */
extern float g_worldGridOffsetZ_Metropolis;                             /* 0x24508c */
extern float g_worldGridCellX_Metropolis;                               /* 0x245090 */
extern float g_worldGridCellZ_Metropolis;                               /* 0x245094 */

enum {
    WORLD_VOLUME_STRIDE = 0x1190,
    WORLD_GRID_BANK_STRIDE = 0x5C0,
    WORLD_GRID_OFFSET = 0x50
};

static float *funcWorldGridCell(
    unsigned char *volume, int bank, int row, int column)
{
    return (float *)(volume + bank * WORLD_GRID_BANK_STRIDE +
        WORLD_GRID_OFFSET + row * 0x40 + column * 4);
}

static unsigned char *funcWorldNeighbor(
    unsigned char *root, unsigned char index)
{
    return root + (unsigned int)index * WORLD_VOLUME_STRIDE;
}

static void funcWorldStoreSeam(
    unsigned char *volume, int bank, int offset, int index, float value)
{
    *(float *)(volume + bank * WORLD_GRID_BANK_STRIDE + offset + index * 4) = value;
}

/* func_004C1F38  359 instructions
 * contract : (volumes,count,additive,x,z,radius,value) -> void; apply a radial height influence to each intersected 16x16 volume grid and mirror touched seams into linked volumes
 * confidence: high -- 0x1190/0x5c0 layouts, truncation/clamps, radial falloff, strict magnitude replacement, read/write banks, eight neighbor bytes, edge strips, corner slots, and loop bounds are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : count, bank indexes, cell divisors, neighbor indexes, and every record pointer are unchecked; zero cell sizes divide by zero
 */
void func_004C1F38(unsigned char *volumes, int count, int additive,
    float x, float z, float radius, float value)
{
    unsigned char *volume = volumes;
    int volumeIndex;

    for (volumeIndex = 0; volumeIndex < count;
         ++volumeIndex, volume += WORLD_VOLUME_STRIDE) {
        float originX = *(float *)(volume + 0x00) + g_worldGridOffsetX_Metropolis;
        float originZ = *(float *)(volume + 0x04) + g_worldGridOffsetZ_Metropolis;
        float normalizedX = (x - originX) / g_worldGridCellX_Metropolis;
        float normalizedZ = (z - originZ) / g_worldGridCellZ_Metropolis;
        int minColumn = (int)(normalizedX - radius);
        int maxColumn = (int)(normalizedX + radius);
        int minRow = (int)(normalizedZ - radius);
        int maxRow = (int)(normalizedZ + radius);
        int row;
        float gridZ;

        if (minColumn < 0) minColumn = 0;
        if (minRow < 0) minRow = 0;
        if (maxColumn >= 16) maxColumn = 15;
        if (maxRow >= 16) maxRow = 15;

        gridZ = originZ + g_worldGridCellZ_Metropolis * (float)minRow;
        for (row = minRow; row <= maxRow;
             ++row, gridZ += g_worldGridCellZ_Metropolis) {
            int column;
            float gridX = originX +
                g_worldGridCellX_Metropolis * (float)minColumn;

            for (column = minColumn; column <= maxColumn;
                 ++column, gridX += g_worldGridCellX_Metropolis) {
                float dx = x - gridX;
                float dz = z - gridZ;
                float distanceSquared = dx * dx + dz * dz;
                float influence = value;
                float result;
                float *writeCell = funcWorldGridCell(
                    volume, g_worldVolumeWriteBank_Metropolis, row, column);

                if (!(distanceSquared < 1.0f))
                    influence = value / sqrtf(distanceSquared);

                if (additive == 0) {
                    result = influence;
                    if (fabsf(influence) < fabsf(*writeCell))
                        result = *writeCell;
                } else {
                    result = influence + *funcWorldGridCell(
                        volume, g_worldVolumeReadBank_Metropolis, row, column);
                }
                *writeCell = result;

                if (row < 2 && volume[0x0C] != 0xFF) {
                    funcWorldStoreSeam(funcWorldNeighbor(volumes, volume[0x0C]),
                        g_worldVolumeWriteBank_Metropolis,
                        row == 0 ? 0x4D0 : 0x550, column, result);
                }
                if (column < 2 && volume[0x0D] != 0xFF) {
                    funcWorldStoreSeam(funcWorldNeighbor(volumes, volume[0x0D]),
                        g_worldVolumeWriteBank_Metropolis,
                        column == 0 ? 0x510 : 0x590, row, result);
                }
                if (row == 15 && volume[0x0E] != 0xFF) {
                    funcWorldStoreSeam(funcWorldNeighbor(volumes, volume[0x0E]),
                        g_worldVolumeWriteBank_Metropolis, 0x450, column, result);
                }
                if (column == 15 && volume[0x0F] != 0xFF) {
                    funcWorldStoreSeam(funcWorldNeighbor(volumes, volume[0x0F]),
                        g_worldVolumeWriteBank_Metropolis, 0x490, row, result);
                }

                if (volume[0x10] != 0xFF) {
                    unsigned char *neighbor = funcWorldNeighbor(volumes, volume[0x10]);
                    if (column == 0 && row == 0)
                        funcWorldStoreSeam(neighbor, g_worldVolumeWriteBank_Metropolis,
                            0x5DC, 0, result);
                    if (column == 1 && row == 0)
                        funcWorldStoreSeam(neighbor, g_worldVolumeWriteBank_Metropolis,
                            0x5E0, 0, result);
                    if (column == 0 && row == 1)
                        funcWorldStoreSeam(neighbor, g_worldVolumeWriteBank_Metropolis,
                            0x5E4, 0, result);
                }
                if (volume[0x11] != 0xFF && column == 15 && row == 0) {
                    funcWorldStoreSeam(funcWorldNeighbor(volumes, volume[0x11]),
                        g_worldVolumeWriteBank_Metropolis, 0x5D8, 0, result);
                }
                if (volume[0x12] != 0xFF && column == 0 && row == 15) {
                    funcWorldStoreSeam(funcWorldNeighbor(volumes, volume[0x12]),
                        g_worldVolumeWriteBank_Metropolis, 0x5D4, 0, result);
                }
                if (volume[0x13] != 0xFF && column == 15 && row == 15) {
                    funcWorldStoreSeam(funcWorldNeighbor(volumes, volume[0x13]),
                        g_worldVolumeWriteBank_Metropolis, 0x5D0, 0, result);
                }
            }
        }
    }
}
