/* shelf-compile-profile: g8_ps2eeas */

/* Dead-reckoning transform-history initialization
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct DrVec4 {
    float x;
    float y;
    float z;
    float w;
}
 DrVec4;


/* transformHistoryInterpolatePositionSegment_Metropolis  40 instructions
 * contract : advance by at least minimumSegmentTicks, return the corresponding
 *            timestamp, and interpolate or extrapolate the segment's xyz lanes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the f12 argument is live in the public ABI but unused; w is not
 *            written, and a zero tick span is not guarded before division
 *
 * ## INTERPOLATES OR EXTRAPOLATES ONE TIMED POSITION SEGMENT
 */
void transformHistoryInterpolatePositionSegment_Metropolis(
    float unusedScale, float minimumSegmentTicks,
    float *outPosition, int *outTick, int baseTick,
    const float *startPosition, const float *endPosition,
    const int *startTick, const int *endTick)
{
    float tickSpan = (float)(*endTick - *startTick);
    float advance;
    float ratio;
    float inverseRatio;

    (void)unusedScale;
    advance = (tickSpan < minimumSegmentTicks) ? minimumSegmentTicks : tickSpan;

    ratio = advance / tickSpan;
    *outTick = baseTick + (int)advance;
    inverseRatio = 1.0f - ratio;
    outPosition[0] =
        inverseRatio * startPosition[0] + ratio * endPosition[0];
    outPosition[1] =
        inverseRatio * startPosition[1] + ratio * endPosition[1];
    outPosition[2] =
        inverseRatio * startPosition[2] + ratio * endPosition[2];
}