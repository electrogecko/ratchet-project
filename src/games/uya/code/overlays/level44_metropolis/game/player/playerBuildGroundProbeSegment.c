// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecClipSegmentEndpointToPositiveAxes_Metropolis(const float *origin, float *end);

void playerBuildGroundProbeSegment_Metropolis(const unsigned char *player, float *start, float *end,
    int aligned, float startOffset, float endOffset)
{
    float v[2][4] __attribute__((aligned(16)));
    const float *position = (const float *)(player + 160);

    if (aligned) {
        vecNormalizeToLength_Metropolis(v[0],
            (const float *)(*(unsigned char *const *)(player + 9508) + 224), endOffset);
        storeLoadedSumXYZ(end, position, v[0]);
        vecNormalizeToLength_Metropolis(v[0],
            (const float *)(*(unsigned char *const *)(player + 9508) + 224), startOffset);
        storeLoadedSumXYZ(start, position, v[0]);
        *(UyaQuadword *)v[1] = *(UyaQuadword *)start;
        vecClipSegmentEndpointToPositiveAxes_Metropolis(v[1], end);
    } else {
        *(UyaQuadword *)v[0] = *(const UyaQuadword *)position;
        *(UyaQuadword *)end = *(UyaQuadword *)v[0];
        end[2] += endOffset;
        if (end[2] < 0.0f)
            end[2] = 0.0f;
        *(UyaQuadword *)start = *(UyaQuadword *)v[0];
        start[2] += startOffset;
    }
}
