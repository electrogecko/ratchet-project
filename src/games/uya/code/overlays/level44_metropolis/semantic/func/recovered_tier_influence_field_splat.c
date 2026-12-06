/* Recovered direct-call influence-field splat with neighbour stitching (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern float g_fieldBiasX;    /* 0x245088 */
extern float g_fieldBiasY;    /* 0x24508c */
extern float g_fieldScaleX;   /* 0x245090 */
extern float g_fieldScaleY;   /* 0x245094 */
extern int   g_fieldRowA;     /* gp-12512 */
extern int   g_fieldRowB;     /* gp-12504 */

#define REC_STRIDE   4496   /* per source record AND per neighbour grid */
#define ROW_STRIDE   1472
#define GRID_HEADER  80
#define TILE_MAX     15     /* a 16x16 grid */
#define NO_NEIGHBOUR 0xFF

#define REC_X        0x0000
#define REC_Y        0x0004
#define LINK_TOP     0x000C
#define LINK_LEFT    0x000D
#define LINK_BOTTOM  0x000E
#define LINK_RIGHT   0x000F
#define LINK_TL      0x0010
#define LINK_TR      0x0011
#define LINK_BL      0x0012
#define LINK_BR      0x0013

/* metropolisRecoveredDirectCall_004c1f38  1436 bytes / 353 instructions
 * proposed : fieldSplatWithNeighbourStitch  == metropolisRecoveredDirectCall_004c1f38 0x4c1f38
 * evidence : callers `mineShotUpdateActiveTargeting` and `mineShotUpdate`; it rasterises an
 *            inverse-distance falloff into a 16x16 tile grid per source record and mirrors the
 *            boundary tiles into up to eight adjacent grids.
 * contract : (unsigned char *records, int count, int additive, float x, float y, float radius,
 *             float strength) -> void
 * confidence: medium
 *            `lui $1` constant materialisation
 * matchable: yes -- scanned clean: no MMI, no trapping arithmetic, all 16 `$at` uses are
 *            `lui $1` constant materialisation
 * risks    : the eight link fields are named by the tile position that selects them (top, left,
 *            bottom-right, ...). That naming is inference from the guards; the **guard/offset
 *            pairings below are transcribed** from `0x4c2230`-`0x4c244c` instruction by
 *            instruction. The stack-sourced values for the corner cases are read from slots
 *            seeded before the loops; what those slots hold is not established.
 *
 * ## AN EARLIER ATTEMPT AT THIS FUNCTION WAS RETRACTED
 *
 * A previous write collapsed these twelve cases into a `for i in 0..6` loop with an invented
 * mapping from guard to offset. It was deleted. The cases are **not** a table -- there are eight
 * link bytes and twelve cases, three of them sharing one link, and the source of the stored value
 * differs per case. See the retraction note in `directcall_cluster_progress.md`.
 *
 * ## THREE LOOP LEVELS
 *
 *     outer   0x4c1f88 .. 0x4c24a0   `count` records; the record pointer advances by 4496
 *       Y     0x4c20b0 .. 0x4c248c   tile rows,    world Y += scaleY per row
 *         X   0x4c2188 .. 0x4c2474   tile columns, world X += scaleX per column
 *
 * The **same 4496 stride serves both the record array and the neighbour array**, which is why the
 * outer loop is easy to miss -- `$7` is reloaded from a slot seeded with `record + 4496`.
 *
 * ## THE FALLOFF LEAVES SUB-UNIT DISTANCES ALONE
 *
 *     d2 = dx*dx + dy*dy;
 *     v  = (d2 < 1.0f) ? strength : strength / sqrtf(d2);
 *
 * The `c.lt.s` against `1.0f` skips the divide rather than clamping, so inside one unit the value
 * is the raw strength. The `sqrt.s` is the canonical encoding (`ft = 0`), unlike the malformed one
 * in `quatFromMatrix3x3Impl`.
 *
 * ## COMBINE IS ADD *OR* MAX-BY-MAGNITUDE
 *
 *     if (additive)  cell += v;
 *     else           cell  = (fabsf(cell) < fabsf(v)) ? v : cell;
 *
 * The non-additive path compares **absolute values**, so a large negative beats a small positive.
 * A plain `max` inverts that for signed fields.
 *
 * ## FOUR `movz` CLAMPS BUILD THE TILE BOX
 *
 * `loX`/`loY` forced to 0 when negative, `hiX`/`hiY` to 15 when above 15 -- all conditional moves.
 * `movz` writes when the condition register is **zero**; reading it the other way inverts all
 * four. An empty range (`hiY < loY`) skips to the next record.
 *
 * ## THE TWELVE STITCH CASES, AS TRANSCRIBED
 *
 * | link | guard | offset | value source |
 * |---|---|---|---|
 * | `+0x0c` | `tileY == 0`  | `1232` | reloaded from the grid |
 * | `+0x0c` | `tileY == 1`  | `1360` | the just-computed `v` |
 * | `+0x0d` | `tileX == 0`  | `1296` | reloaded |
 * | `+0x0d` | `tileX == 1`  | `1424` | reloaded |
 * | `+0x0e` | `tileY == 15` | `1104` | reloaded |
 * | `+0x0f` | `tileX == 15` | `1168` | reloaded (`+60` bias on the row) |
 * | `+0x10` | `tileX == 0 && tileY == 0` | `1500` | reloaded |
 * | `+0x10` | `tileX == 1 && tileY == 0` | `1504` | stack slot |
 * | `+0x10` | `tileX == 0 && tileY == 1` | `1508` | stack slot |
 * | `+0x11` | `tileX == 15 && tileY == 0` | `1496` | stack slot |
 * | `+0x12` | `tileX == 0 && tileY == 15` | `1492` | stack slot |
 * | `+0x13` | `tileX == 15 && tileY == 15` | `1488` | stack slot |
 *
 * Edges are tested **two tiles deep** (`< 2` as well as `== 15`), so the overlap is two cells
 * wide -- consistent with a falloff that must stay continuous across chunk seams. Note `+0x10`
 * carries three cases and the final guard is written `tileY == tileX` rather than `tileY == 15`,
 * which is only equivalent because `tileX == 15` was already established.
 */
void fieldSplatWithNeighbourStitch_Metropolis(unsigned char *records, int count, int additive,
                                              float x, float y, float radius, float strength)
{
    unsigned char *record = records;
    int r;

    if (count <= 0) {
        return;
    }

    for (r = 0; r < count; r++) {
        float originY = *(float *)(record + REC_Y) + g_fieldBiasY;
        float originX = *(float *)(record + REC_X) + g_fieldBiasX;
        float ty = (y - originY) / g_fieldScaleY;
        float tx = (x - originX) / g_fieldScaleX;
        int loY = (int)(ty - radius);
        int hiY = (int)(ty + radius);
        int loX = (int)(tx - radius);
        int hiX = (int)(tx + radius);
        unsigned char *grid = record + g_fieldRowA * ROW_STRIDE + GRID_HEADER;
        float rowY;
        int tileY;

        if (loY < 0)        { loY = 0; }
        if (hiY > TILE_MAX) { hiY = TILE_MAX; }
        if (loX < 0)        { loX = 0; }
        if (hiX > TILE_MAX) { hiX = TILE_MAX; }
        if (hiY < loY) {
            record += REC_STRIDE;
            continue;
        }

        rowY = originY + g_fieldScaleY * (float)loY;

        for (tileY = loY; tileY <= hiY; tileY++) {
            float colX = originX + g_fieldScaleX * (float)loX;
            float dy = y - rowY;
            float dy2 = dy * dy;
            int tileX;

            for (tileX = loX; tileX <= hiX; tileX++) {
                float dx = x - colX;
                float d2 = dx * dx + dy2;
                float v = (d2 < 1.0f) ? strength : strength / __builtin_sqrtf(d2);
                float *cell = (float *)(grid + tileY * 64 + tileX * 4);
                unsigned char link;

                if (additive) {
                    v = v + *cell;
                } else {
                    float a = v < 0.0f ? -v : v;
                    float b = *cell < 0.0f ? -*cell : *cell;

                    if (a < b) {
                        v = *cell;
                    }
                }
                *cell = v;

                /* --- twelve stitch cases, one per transcribed guard/offset pair --- */

                if (tileY < 2) {
                    link = record[LINK_TOP];
                    if (link != NO_NEIGHBOUR) {
                        unsigned char *nb = records + link * REC_STRIDE;

                        if (tileY == 0) {
                            *(float *)(nb + 1232 + tileX * 4) = *cell;
                        } else {
                            *(float *)(nb + 1360 + tileX * 4) = v;
                        }
                    }
                }

                if (tileX < 2) {
                    link = record[LINK_LEFT];
                    if (link != NO_NEIGHBOUR) {
                        unsigned char *nb = records + link * REC_STRIDE;

                        if (tileX == 0) {
                            *(float *)(nb + 1296 + tileY * 4) = *cell;
                        } else {
                            *(float *)(nb + 1424 + tileY * 4) = *cell;
                        }
                    }
                }

                if (tileY == TILE_MAX) {
                    link = record[LINK_BOTTOM];
                    if (link != NO_NEIGHBOUR) {
                        *(float *)(records + link * REC_STRIDE + 1104 + tileX * 4) = *cell;
                    }
                }

                if (tileX == TILE_MAX) {
                    link = record[LINK_RIGHT];
                    if (link != NO_NEIGHBOUR) {
                        *(float *)(records + link * REC_STRIDE + 1168 + tileY * 4) = *cell;
                    }
                }

                link = record[LINK_TL];
                if (link != NO_NEIGHBOUR) {
                    unsigned char *nb = records + link * REC_STRIDE;

                    if (tileX == 0 && tileY == 0) {
                        *(float *)(nb + 1500) = *cell;
                    }
                    if (tileX == 1 && tileY == 0) {
                        *(float *)(nb + 1504) = *cell;
                    }
                    if (tileX == 0 && tileY == 1) {
                        *(float *)(nb + 1508) = *cell;
                    }
                }

                link = record[LINK_TR];
                if (link != NO_NEIGHBOUR && tileX == TILE_MAX && tileY == 0) {
                    *(float *)(records + link * REC_STRIDE + 1496) = *cell;
                }

                link = record[LINK_BL];
                if (link != NO_NEIGHBOUR && tileX == 0 && tileY == TILE_MAX) {
                    *(float *)(records + link * REC_STRIDE + 1492) = *cell;
                }

                link = record[LINK_BR];
                if (link != NO_NEIGHBOUR && tileX == TILE_MAX && tileY == tileX) {
                    *(float *)(records + link * REC_STRIDE + 1488) = *cell;
                }

                colX += g_fieldScaleX;
            }
            rowY += g_fieldScaleY;
        }

        record += REC_STRIDE;
    }
}
