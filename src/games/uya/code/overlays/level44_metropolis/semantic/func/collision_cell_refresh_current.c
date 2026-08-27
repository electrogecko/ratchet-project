/* Current collision-cell selection, neighbor merge, and override tables.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern int g_localPlayerIndex_Metropolis;                 /* 0x241298 */
extern float g_cameraWorldPosition_Metropolis[4];         /* 0x249fc0 */
extern int collisionCellOverrideMode_Metropolis;          /* 0x248210 */
extern int collisionCellUsedFallback_Metropolis;          /* 0x248218 */
extern void *g_collisionCellPerPlayer_Metropolis[];       /* 0x248220 */
extern float *g_collisionCellOctantTable_Metropolis;      /* 0x248204 */
extern float *g_collisionCellAngularTableA_Metropolis;    /* 0x248208 */
extern float *g_collisionCellAngularTableB_Metropolis;    /* 0x24820c */
extern unsigned char g_currentCollisionCellPayload_Metropolis[]; /* 0x25b840 */
extern unsigned char g_mergedCollisionCellPayload_Metropolis[];  /* 0x25b8c0 */

extern void *collisionCellLookupByGridCoords_Metropolis(
    int gridX, int gridY, int gridZ);
extern void *collisionCellLookupAxisNeighbor_Metropolis(
    float axisFraction,
    int firstX, int firstY, int firstZ,
    int secondX, int secondY, int secondZ);
extern void memCopyBlock16_Metropolis(
    void *destination, const void *source, int bytes);
extern void memClearBlock16_Metropolis(void *destination, int bytes);
extern void memCopyReverseBlock16_Metropolis(
    void *destination, const void *left, const void *right, int bytes);
extern void memFill32_Metropolis(
    void *destination, unsigned int value, int bytes);
extern float vaFastArcTan_Metropolis(float y, float x);
extern float vecDistance3_Metropolis(
    const float *first, const float *second);

static int collisionCellAngleBin(float first, float second)
{
    return (int)(vaFastArcTan_Metropolis(first, second) *
                 (32.0f / 3.1415927f));
}

static int collisionCellAngularTableIndex(const float *table)
{
    float dx = g_cameraWorldPosition_Metropolis[0] - table[0];
    float dy = g_cameraWorldPosition_Metropolis[1] - table[1];
    float dz = g_cameraWorldPosition_Metropolis[2] - table[2];
    float radial = dx;
    int index = 0;

    if (dx > 0.0f && dy > 0.0f) {
        index = collisionCellAngleBin(dx, dy) << 6;
        radial = vecDistance3_Metropolis(
            g_cameraWorldPosition_Metropolis, table);
    } else if (dx <= 0.0f && dy > 0.0f) {
        index = 0x400;
        radial = dy;
        if (dx != 0.0f) {
            index += collisionCellAngleBin(dy, -dx) << 6;
            radial = vecDistance3_Metropolis(
                g_cameraWorldPosition_Metropolis, table);
        }
    } else if (dx < 0.0f && dy < 0.0f) {
        index = collisionCellAngleBin(-dy, -dx) << 6;
        radial = -vecDistance3_Metropolis(
            g_cameraWorldPosition_Metropolis, table);
    } else if (dx >= 0.0f && dy < 0.0f) {
        index = 0x400;
        radial = dy;
        if (dx != 0.0f) {
            index += collisionCellAngleBin(-dy, dx) << 6;
            radial = -vecDistance3_Metropolis(
                g_cameraWorldPosition_Metropolis, table);
        }
    }

    if (dz > 0.0f && radial > 0.0f) {
        index += collisionCellAngleBin(dz, radial);
    } else if (dz <= 0.0f && radial > 0.0f) {
        index += 0x10;
        if (dz != 0.0f)
            index += collisionCellAngleBin(radial, -dz);
    } else if (dz < 0.0f && radial <= 0.0f) {
        index += 0x20;
        if (radial != 0.0f)
            index += collisionCellAngleBin(-dz, -radial);
    } else if (dz >= 0.0f && radial < 0.0f) {
        index += 0x30;
        if (dz != 0.0f)
            index += collisionCellAngleBin(-radial, dz);
    }
    return index;
}

static void collisionCellCopyPreviousOrInvalidate(void)
{
    void *previous =
        g_collisionCellPerPlayer_Metropolis[g_localPlayerIndex_Metropolis];

    if (previous == 0) {
        memFill32_Metropolis(
            g_currentCollisionCellPayload_Metropolis, 0xFFFFFFFFu, 0x80);
    } else {
        memCopyBlock16_Metropolis(
            g_currentCollisionCellPayload_Metropolis, previous, 0x80);
    }
}

/* collisionCellRefreshCurrent_Metropolis  698 instructions
 * contract : resolve the camera's exact/neighbor collision cell, apply the
 *            selected fallback table mode, and mark the payload refreshed
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : sparse-cell pointers, local-player index, table centers/indices,
 *            and all 0x80-byte payloads are trusted without bounds checks
 *
 * Grid coordinates truncate world/4 toward zero. Override zero alone merges
 * up to three axis neighbors; modes 0/1 then use previous/invalid data, mode 2
 * selects one of eight octants, and modes 3/4 select a spherical table entry.
 */
void collisionCellRefreshCurrent_Metropolis(void)
{
    float scaledX = g_cameraWorldPosition_Metropolis[0] * 0.25f;
    float scaledY = g_cameraWorldPosition_Metropolis[1] * 0.25f;
    float scaledZ = g_cameraWorldPosition_Metropolis[2] * 0.25f;
    int gridX = (int)scaledX;
    int gridY = (int)scaledY;
    int gridZ = (int)scaledZ;
    void *cell = collisionCellLookupByGridCoords_Metropolis(
        gridX, gridY, gridZ);

    if (cell != 0) {
        collisionCellUsedFallback_Metropolis = 0;
        memCopyBlock16_Metropolis(
            g_currentCollisionCellPayload_Metropolis, cell, 0x80);
        g_collisionCellPerPlayer_Metropolis[g_localPlayerIndex_Metropolis] = cell;
    } else {
        void *selected = 0;

        collisionCellUsedFallback_Metropolis = 1;
        if (collisionCellOverrideMode_Metropolis == 0) {
            void *xNeighbor = collisionCellLookupAxisNeighbor_Metropolis(
                scaledX - (float)gridX,
                gridX - 1, gridY, gridZ,
                gridX + 1, gridY, gridZ);
            void *yNeighbor = collisionCellLookupAxisNeighbor_Metropolis(
                scaledY - (float)gridY,
                gridX, gridY - 1, gridZ,
                gridX, gridY + 1, gridZ);
            void *zNeighbor = collisionCellLookupAxisNeighbor_Metropolis(
                scaledZ - (float)gridZ,
                gridX, gridY, gridZ - 1,
                gridX, gridY, gridZ + 1);

            if (xNeighbor != 0 || yNeighbor != 0 || zNeighbor != 0) {
                selected = g_mergedCollisionCellPayload_Metropolis;
                memClearBlock16_Metropolis(selected, 0x80);
                if (xNeighbor != 0)
                    memCopyReverseBlock16_Metropolis(
                        selected, selected, xNeighbor, 0x80);
                if (yNeighbor != 0)
                    memCopyReverseBlock16_Metropolis(
                        selected, selected, yNeighbor, 0x80);
                if (zNeighbor != 0)
                    memCopyReverseBlock16_Metropolis(
                        selected, selected, zNeighbor, 0x80);
                g_collisionCellPerPlayer_Metropolis[
                    g_localPlayerIndex_Metropolis] = selected;
                memCopyBlock16_Metropolis(
                    g_currentCollisionCellPayload_Metropolis,
                    selected, 0x80);
            }
        }

        if (selected == 0) {
            switch (collisionCellOverrideMode_Metropolis) {
            case 0:
                collisionCellCopyPreviousOrInvalidate();
                break;
            case 1:
                memFill32_Metropolis(
                    g_currentCollisionCellPayload_Metropolis,
                    0xFFFFFFFFu, 0x80);
                break;
            case 2:
                if (g_collisionCellOctantTable_Metropolis != 0) {
                    float *table = g_collisionCellOctantTable_Metropolis;
                    int octant =
                        (g_cameraWorldPosition_Metropolis[2] - table[2] > 0.0f) |
                        ((g_cameraWorldPosition_Metropolis[1] - table[1] > 0.0f) << 1) |
                        ((g_cameraWorldPosition_Metropolis[0] - table[0] > 0.0f) << 2);

                    memCopyBlock16_Metropolis(
                        g_currentCollisionCellPayload_Metropolis,
                        (unsigned char *)table + 0x10 + octant * 0x80,
                        0x80);
                } else {
                    collisionCellCopyPreviousOrInvalidate();
                }
                break;
            case 3:
                if (g_collisionCellAngularTableA_Metropolis != 0) {
                    int index = collisionCellAngularTableIndex(
                        g_collisionCellAngularTableA_Metropolis);

                    memCopyBlock16_Metropolis(
                        g_currentCollisionCellPayload_Metropolis,
                        (unsigned char *)g_collisionCellAngularTableA_Metropolis +
                            0x10 + index * 0x80,
                        0x80);
                } else {
                    collisionCellCopyPreviousOrInvalidate();
                }
                break;
            case 4:
                if (g_collisionCellAngularTableB_Metropolis != 0) {
                    int index = collisionCellAngularTableIndex(
                        g_collisionCellAngularTableB_Metropolis);

                    memCopyBlock16_Metropolis(
                        g_currentCollisionCellPayload_Metropolis,
                        (unsigned char *)g_collisionCellAngularTableB_Metropolis +
                            0x10 + index * 0x80,
                        0x80);
                } else {
                    collisionCellCopyPreviousOrInvalidate();
                }
                break;
            default:
                break;
            }
        }
    }

    g_currentCollisionCellPayload_Metropolis[0x7F] |= 0x80u;
}
