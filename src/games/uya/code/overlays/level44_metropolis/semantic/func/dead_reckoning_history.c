/* Dead-reckoning transform-history initialization
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct DrVec4 {
    float x;
    float y;
    float z;
    float w;
} DrVec4;

/* drInitVars_Metropolis  36 instructions
 * contract : seed both initial samples and three later position snapshots,
 *            clear correction/blend vectors, and initialize the transform
 *            history's timing and state controls
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : large gaps in the 0x160-byte record are deliberately untouched;
 *            timestamp-derived fields use -32, -31, and -30 independently
 *
 * ## INITIALIZES A DEAD-RECKONING TRANSFORM HISTORY
 */
void drInitVars_Metropolis(
    void *historyMemory,
    const DrVec4 *position,
    int timestamp)
{
    unsigned char *history = (unsigned char *)historyMemory;
    DrVec4 zero = {0.0f, 0.0f, 0.0f, 0.0f};
    int baseTick = timestamp - 30;

    *(int *)(history + 0x138) = 0;
    *(int *)(history + 0x144) = 30;
    *(int *)(history + 0x130) = 0;
    *(int *)(history + 0x134) = 0;

    *(DrVec4 *)(history + 0x00) = *position;
    *(DrVec4 *)(history + 0x10) = *position;
    *(int *)(history + 0x20) = timestamp - 32;
    *(DrVec4 *)(history + 0x30) = zero;
    *(DrVec4 *)(history + 0x40) = zero;
    *(int *)(history + 0x24) = timestamp - 31;
    *(DrVec4 *)(history + 0x50) = zero;
    *(int *)(history + 0x28) = 0;
    *(DrVec4 *)(history + 0x60) = zero;
    *(DrVec4 *)(history + 0xa0) = zero;
    *(DrVec4 *)(history + 0xb0) = zero;

    *(DrVec4 *)(history + 0x70) = *position;
    *(DrVec4 *)(history + 0x80) = *position;
    *(DrVec4 *)(history + 0x90) = *position;
    *(int *)(history + 0x148) = 1;
    *(int *)(history + 0xfc) = baseTick;
    *(int *)(history + 0x158) = -1;
    *(int *)(history + 0xf4) = baseTick;
    *(int *)(history + 0xf8) = baseTick;
    *(int *)(history + 0x15c) = -1;
}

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
    float advance = tickSpan;
    float ratio;
    float inverseRatio;

    (void)unusedScale;
    if (advance < minimumSegmentTicks)
        advance = minimumSegmentTicks;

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
