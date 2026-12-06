/* Static collision segment-clear wrapper
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct CollisionVec4 {
    float x;
    float y;
    float z;
    float w;
} CollisionVec4;

extern int collisionClipSegmentAgainstStaticPolygonList_Metropolis(
    const CollisionVec4 *start,
    const CollisionVec4 *end,
    CollisionVec4 *outClippedEnd);
extern int collisionClipSegmentAgainstStaticEdgeList_Metropolis(
    const CollisionVec4 *start,
    const CollisionVec4 *end,
    CollisionVec4 *outClippedEnd);

/* collisionSegmentIsClear_Metropolis  39 instructions
 * contract : require both the static-polygon and static-edge passes to leave
 *            the segment clear, optionally returning the nearest clipped end
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : with an output, the edge pass always runs against the polygon
 *            pass's temporary endpoint even when the polygon pass returned 0
 *
 * ## TESTS ONE SEGMENT AGAINST BOTH STATIC COLLISION LISTS
 */
int collisionSegmentIsClear_Metropolis(
    const CollisionVec4 *start,
    const CollisionVec4 *end,
    CollisionVec4 *outNearestHit)
{
    int polygonClear;

    if (outNearestHit != 0) {
        CollisionVec4 clippedEnd;
        int edgeClear;

        polygonClear = collisionClipSegmentAgainstStaticPolygonList_Metropolis(
            start, end, &clippedEnd);
        edgeClear = collisionClipSegmentAgainstStaticEdgeList_Metropolis(
            start, &clippedEnd, &clippedEnd);
        *outNearestHit = clippedEnd;
        return polygonClear & edgeClear;
    }

    polygonClear = collisionClipSegmentAgainstStaticPolygonList_Metropolis(
        start, end, 0);
    if (polygonClear == 0)
        return 0;
    if (collisionClipSegmentAgainstStaticEdgeList_Metropolis(start, end, 0) == 0)
        return 0;
    return 1;
}
