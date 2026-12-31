// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern float vecDot3_Metropolis(const float *a, const float *b);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern void vecNormalize3ToLength_Metropolis(float *out, const float *src, float size);

float vecProjectPointOntoSegment2DAndMeasureDistance_Metropolis(
    float *out, const float *point, const float *start, const float *end)
{
    float direction[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    float flat[4] __attribute__((aligned(16)));
    float offset;
    int i;

    storeLoadedDifferenceXYZ(direction, start, end);
    *(UyaQuadword *)flat = *(const UyaQuadword *)start;
    normal[0] = -direction[1];
    normal[1] = direction[0];
    normal[2] = 0.0f;
    flat[2] = 0.0f;
    vecNormalize3ToLength_Metropolis(normal, normal, 1.0f);

    offset = -vecDot3_Metropolis(normal, flat);
    offset += normal[0] * point[0] + normal[1] * point[1];
    out[0] = point[0] - offset * normal[0];
    out[1] = point[1] - offset * normal[1];
    out[2] = 0.0f;

    /* Check the projected point against both axes, allowing 0.001 per side. */
    i = 0;
    do {
        if (out[i] > start[i] + 0.001f && out[i] > end[i] + 0.001f)
            break;
        if (out[i] < start[i] - 0.001f && out[i] < end[i] - 0.001f)
            break;
        i++;
    } while (i < 2);

    /* A clamped result copies W from the endpoint. Otherwise W is untouched. */
    if (i < 2) {
        float first = vecDistance3_Metropolis(out, start);
        float second = vecDistance3_Metropolis(out, end);

        if (first < second)
            *(UyaQuadword *)out = *(const UyaQuadword *)start;
        else
            *(UyaQuadword *)out = *(const UyaQuadword *)end;
        out[2] = 0.0f;
    }

    return vecDistance3_Metropolis(point, out);
}
