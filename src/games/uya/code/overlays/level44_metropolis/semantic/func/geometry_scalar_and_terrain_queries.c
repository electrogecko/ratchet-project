/* Scalar geometry packing/tests and terrain-instance nearest queries.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern unsigned short **D_242B64; /* terrain-instance group-list table */
extern int D_242B68;              /* group-list count */
extern unsigned char *D_24906C;   /* 0x40-byte instance matrices */

extern int vecToPackedBytes_Metropolis(float *components);
extern float vecDistance_Metropolis(float *a, float *b);

/* polylineTestCrossesScanline  51 instructions
 * contract : test a point against a closed XY polyline by ray-crossing parity
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : vertices are trusted 0x10-byte float records; zero/negative counts
 *            return false without touching either pointer
 *
 * Each edge uses the asymmetric half-open Y test `a.y < p.y <= b.y` (or its
 * reverse) so shared vertices are counted once.  An intersection strictly left
 * of point.x toggles the result; a hit exactly at point.x does not.
 */
int polylineTestCrossesScanline_Metropolis(
    const float *point, const float *polyline, int vertexCount)
{
    int inside = 0;
    int current;

    if (vertexCount <= 0)
        return 0;

    for (current = 0; current < vertexCount; ++current) {
        int next = current + 1;
        const float *a = polyline + current * 4;
        const float *b;
        float intersectionX;

        if (next == vertexCount)
            next = 0;
        b = polyline + next * 4;

        if (!((a[1] < point[1] && point[1] <= b[1]) ||
              (b[1] < point[1] && point[1] <= a[1]))) {
            continue;
        }

        intersectionX = a[0] +
            ((point[1] - a[1]) / (b[1] - a[1])) * (b[0] - a[0]);
        if (intersectionX < point[0])
            inside = !inside;
    }
    return inside;
}

/* vecPackSignedUnitVector  66 instructions
 * contract : quantize XYZ around byte midpoint 127 and pack scale in lane four
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : truncation is toward zero; NaNs follow the raw ordered-comparison
 *            behavior and are not sanitized before integer conversion
 *
 * The largest absolute component selects `trunc(max*10000/63)`, clamped to
 * 1..255.  XYZ are multiplied by `1/(scale*0.0001)` and biased by 127; the
 * floating scale itself occupies the fourth input lane to vecToPackedBytes.
 */
void vecPackSignedUnitVector_Metropolis(const float *vector, int *outPacked)
{
    float components[4];
    float maximum = __builtin_fabsf(vector[0]);
    float candidate = __builtin_fabsf(vector[1]);
    int scale;
    float reciprocal;

    if (maximum < candidate)
        maximum = candidate;
    candidate = __builtin_fabsf(vector[2]);
    if (maximum <= candidate)
        maximum = candidate;

    scale = (int)((maximum * 10000.0f) / 63.0f);
    if (scale > 255)
        scale = 255;
    if (scale < 1)
        scale = 1;

    components[3] = (float)scale;
    reciprocal = 1.0f / (components[3] * 0.0001f);
    components[0] = vector[0] * reciprocal + 127.0f;
    components[1] = vector[1] * reciprocal + 127.0f;
    components[2] = vector[2] * reciprocal + 127.0f;
    *outPacked = vecToPackedBytes_Metropolis(components);
}

static int scanTerrainInstanceGroup(
    Moby *moby, int group, float *nearestDistance, int nearestIndex)
{
    unsigned short *first = D_242B64[group];
    unsigned short *cursor = first;

    while (cursor != 0) {
        unsigned int instanceIndex;
        unsigned char *matrix;
        float distance;

        if ((short)cursor[-1] < 0 && cursor != first)
            break;

        instanceIndex = *cursor & 0x7FFFu;
        matrix = D_24906C + instanceIndex * 0x40;
        if (matrix == 0)
            break;

        distance = vecDistance_Metropolis(
            (float *)(matrix + 0x30), moby->position);
        if (distance < *nearestDistance) {
            *nearestDistance = distance;
            nearestIndex = (int)instanceIndex;
        }
        ++cursor;
    }
    return nearestIndex;
}

/* terrainInstanceFindNearestInGroup  58 instructions
 * contract : return the nearest instance index from one encoded group list
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor[-1] is read even for the first element; index bit 15 is a
 *            list marker and is masked before the 0x40-byte matrix lookup
 *
 * A negative preceding halfword terminates traversal except at the group's first
 * pointer.  Distances are measured from matrix +0x30 to the moby's position and
 * must be strictly below the initial 9999.0 threshold to replace the result.
 */
int terrainInstanceFindNearestInGroup_Metropolis(Moby *moby, int instanceGroup)
{
    float nearestDistance = 9999.0f;

    if (instanceGroup == -1)
        return -1;
    return scanTerrainInstanceGroup(
        moby, instanceGroup, &nearestDistance, -1);
}

/* terrainInstanceFindNearestFallbackAnyGroup  114 instructions
 * contract : search the requested group, then every group only if no hit exists
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fallback includes the originally requested group again and trusts
 *            both the global group count and every list pointer
 *
 * A valid requested-group result returns immediately.  Otherwise the 9999.0
 * threshold is reset and all groups are scanned in ascending order, sharing one
 * nearest-distance accumulator so strict ties retain the earlier instance.
 */
int terrainInstanceFindNearestFallbackAnyGroup_Metropolis(
    Moby *moby, int instanceGroup)
{
    float nearestDistance = 9999.0f;
    int nearestIndex = -1;
    int group;

    if (instanceGroup != -1) {
        nearestIndex = scanTerrainInstanceGroup(
            moby, instanceGroup, &nearestDistance, nearestIndex);
    }
    if (nearestIndex != -1)
        return nearestIndex;

    nearestDistance = 9999.0f;
    for (group = 0; group < D_242B68; ++group) {
        nearestIndex = scanTerrainInstanceGroup(
            moby, group, &nearestDistance, nearestIndex);
    }
    return nearestIndex;
}
