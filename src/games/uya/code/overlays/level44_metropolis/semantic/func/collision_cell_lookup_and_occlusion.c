/* Collision-cell hierarchy lookup and occlusion refresh dispatch
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_collisionCellIndexBase_Metropolis; /* 0x248200 */
extern int vaOcclusionAddr_Metropolis;                     /* 0x248214 */
extern unsigned char g_currentCollisionCellPayload_Metropolis[]; /* 0x25b840 */

extern void memFill32_Metropolis(
    void *destination, unsigned int value, int bytes);
extern void collisionCellRefreshCurrent_Metropolis(void);

/* collisionCellLookupByGridCoords_Metropolis  53 instructions
 * contract : traverse the z/y/x sparse index hierarchy and resolve one 0x80-byte cell
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the global index pointer and every relative table offset are trusted;
 *            origins/counts/entries are unsigned 16-bit values
 *
 * ## Z AND Y CHILD OFFSETS ARE WORD INDICES (SHIFTED BY TWO), NOT BYTE OFFSETS
 */
void *collisionCellLookupByGridCoords_Metropolis(
    int gridX, int gridY, int gridZ)
{
    unsigned char *base = g_collisionCellIndexBase_Metropolis;
    unsigned char *zHeader = base + 4;
    unsigned char *yHeader;
    unsigned char *xHeader;
    unsigned short childOffset;
    unsigned short cellIndex;
    int index;

    index = gridZ - *(unsigned short *)(base + 4);
    if (index < 0 || index >= *(unsigned short *)(base + 6))
        return 0;
    childOffset = *(unsigned short *)(zHeader + 4 + index * 2);
    if (childOffset == 0)
        return 0;
    yHeader = base + childOffset * 4u;

    index = gridY - *(unsigned short *)(yHeader + 0);
    if (index < 0 || index >= *(unsigned short *)(yHeader + 2))
        return 0;
    childOffset = *(unsigned short *)(yHeader + 4 + index * 2);
    if (childOffset == 0)
        return 0;
    xHeader = base + childOffset * 4u;

    index = gridX - *(unsigned short *)(xHeader + 0);
    if (index < 0 || index >= *(unsigned short *)(xHeader + 2))
        return 0;
    cellIndex = *(unsigned short *)(xHeader + 4 + index * 2);
    if (cellIndex == 0xFFFFu)
        return 0;
    return base + *(int *)(base + 0) + cellIndex * 0x80u;
}

/* collisionCellLookupAxisNeighbor_Metropolis  46 instructions
 * contract : probe the cell on the fraction-selected side of one axis, then
 *            fall back to the complete coordinate triple on the opposite side
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : NaN takes the second-coordinate arm because the comparison is ordered
 *
 * ## F12 CARRIES FRACTION; SIX INTEGER COORDINATES OCCUPY A0 THROUGH T1
 */
void *collisionCellLookupAxisNeighbor_Metropolis(
    float axisFraction,
    int firstX, int firstY, int firstZ,
    int secondX, int secondY, int secondZ)
{
    void *cell;

    if (axisFraction < 0.5f) {
        cell = collisionCellLookupByGridCoords_Metropolis(
            firstX, firstY, firstZ);
        if (cell == 0)
            cell = collisionCellLookupByGridCoords_Metropolis(
                secondX, secondY, secondZ);
    } else {
        cell = collisionCellLookupByGridCoords_Metropolis(
            secondX, secondY, secondZ);
        if (cell == 0)
            cell = collisionCellLookupByGridCoords_Metropolis(
                firstX, firstY, firstZ);
    }
    return cell;
}

/* collisionCellRefreshForOcclusion_Metropolis  20 instructions
 * contract : invalidate the current cell for occlusion mode zero, refresh it
 *            for mode two, and leave it untouched for every other mode
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : invalidation fills exactly 0x80 bytes with all-one words
 *
 * ## OCCLUSION MODES OTHER THAN ZERO/TWO DELIBERATELY DO NOTHING
 */
void collisionCellRefreshForOcclusion_Metropolis(void)
{
    if (vaOcclusionAddr_Metropolis == 0) {
        memFill32_Metropolis(
            g_currentCollisionCellPayload_Metropolis, 0xFFFFFFFFu, 0x80);
    } else if (vaOcclusionAddr_Metropolis == 2) {
        collisionCellRefreshCurrent_Metropolis();
    }
}
