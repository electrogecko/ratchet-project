/* World volume-mask lookup, height interpolation, and normal query.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern float D_245088;
extern float D_24508C;
extern int D_245068;
extern float D_245090;
extern float D_245094;
extern float *D_249170;
extern int *D_249174;
extern int D_249178;

extern void vecCross_Metropolis(
    float *out, const float *first, const float *second);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);

/* worldFindContainingVolumeMask_Metropolis  87 instructions
 * contract : find the first bounds-and-mask volume containing one xyz point
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : volume counts/pointers, extents, cell sizes, and truncation range are trusted
 *
 * ## THREE FLOAT LANES, NOT GHIDRA'S X/Z PAIR; ALL CONVERSIONS ARE TRUNC.W.S
 * Coordinates are scaled by 1024 and tested against signed xyz minima, unsigned xy
 * extents, and fixed z depth 0x800. Passing volumes map x/y into a coarse 4x4 bit:
 * ((xCell >> 2)&3) | (yCell&12), read from the volume halfword at +0x1e.
 */
int worldFindContainingVolumeMask_Metropolis(float x, float y, float z)
{
    int scaledX = (int)(x * 1024.0f);
    int scaledY = (int)(y * 1024.0f);
    int scaledZ = (int)(z * 1024.0f);
    int index;

    for (index = 0; index < D_249178; ++index) {
        int *bounds = D_249174 + index * 4;
        unsigned char *volume =
            (unsigned char *)D_249170 + index * 0x1190;
        unsigned int width = *(unsigned short *)
            ((unsigned char *)bounds + 0x0C);
        unsigned int height = *(unsigned short *)
            ((unsigned char *)bounds + 0x0E);

        if (scaledX < bounds[0] || scaledY < bounds[1] ||
            scaledZ < bounds[2] ||
            !(scaledX < bounds[0] + (int)width) ||
            !(scaledY < bounds[1] + (int)height) ||
            !(scaledZ < bounds[2] + 0x800))
            continue;
        {
            int cellX = (int)((x -
                (*(float *)(volume + 0x00) + D_245088)) / D_245090);
            int cellY = (int)((y -
                (*(float *)(volume + 0x04) + D_24508C)) / D_245094);
            int bit = ((cellX >> 2) & 3) | (cellY & 0x0C);
            unsigned int mask = *(unsigned short *)(volume + 0x1E);

            if ((mask & (1u << bit)) != 0)
                return index;
        }
    }
    return -1;
}

static float worldVolumeGridHeight(
    const float *volume, int bank, int x, int y)
{
    int bankOffset = bank * 0x170;

    if (x == 16 && y == 16)
        return volume[bankOffset + 0x177];
    if (x == 16)
        return volume[bankOffset + y + 0x144];
    if (y == 16)
        return volume[bankOffset + x + 0x134];
    return volume[bankOffset + y * 0x10 + x + 0x14];
}

/* worldTestContainingVolumeMask_Metropolis  184 instructions
 * contract : query mask membership and optionally bilerp height and derive a normal
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the containing-mask result is trusted to imply cell indices 0..15;
 *            selected bank and every edge shelf are unchecked
 *
 * ## F12-F14 ARE XYZ; A0/A1 ARE OPTIONAL HEIGHT/NORMAL OUTPUTS
 * The selected volume has a 16x16 banked core and separate x=16, y=16, and corner
 * shelves. Height is bilinear over the four samples plus volume base height +8.
 * Normal is normalize(cross({cellX,0,h10-h00,1},
 *                           {0,cellY,h01-h00,1})).
 */
int worldTestContainingVolumeMask_Metropolis(
    float x, float y, float z, float *heightOut, float *normalOut)
{
    int volumeIndex = worldFindContainingVolumeMask_Metropolis(x, y, z);
    float *volume;
    float localX;
    float localY;
    int cellX;
    int cellY;
    float fractionX;
    float fractionY;
    float h00;
    float h10;
    float h01;
    float h11;

    if (volumeIndex < 0)
        return 0;
    volume = (float *)((unsigned char *)D_249170 +
        volumeIndex * 0x1190);
    localX = x - (volume[0] + D_245088);
    localY = y - (volume[1] + D_24508C);
    cellX = (int)(localX / D_245090);
    cellY = (int)(localY / D_245094);
    fractionX = (localX - (float)cellX * D_245090) / D_245090;
    fractionY = (localY - (float)cellY * D_245094) / D_245094;

    h00 = worldVolumeGridHeight(
        volume, D_245068, cellX, cellY);
    h10 = worldVolumeGridHeight(
        volume, D_245068, cellX + 1, cellY);
    h01 = worldVolumeGridHeight(
        volume, D_245068, cellX, cellY + 1);
    h11 = worldVolumeGridHeight(
        volume, D_245068, cellX + 1, cellY + 1);

    if (heightOut != 0) {
        float row0 = h00 + (h10 - h00) * fractionX;
        float row1 = h01 + (h11 - h01) * fractionX;

        *heightOut = row0 + (row1 - row0) * fractionY + volume[2];
    }
    if (normalOut != 0) {
        float acrossX[4];
        float acrossY[4];

        acrossX[0] = D_245090;
        acrossX[1] = 0.0f;
        acrossX[2] = h10 - h00;
        acrossX[3] = 1.0f;
        acrossY[0] = 0.0f;
        acrossY[1] = D_245094;
        acrossY[2] = h01 - h00;
        acrossY[3] = 1.0f;
        vecCross_Metropolis(normalOut, acrossX, acrossY);
        vecNormalizeToLength_Metropolis(1.0f, normalOut, normalOut);
    }
    return 1;
}
