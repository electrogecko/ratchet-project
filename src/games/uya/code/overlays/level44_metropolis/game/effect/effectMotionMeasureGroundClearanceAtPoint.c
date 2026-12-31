// shelf-compile-profile: g16_opt_stack_ps2eeas_g16

#include "metropolis_quadword.h"

typedef float Vec[4] __attribute__((aligned(16)));
extern int D_00242B3C, D_00242B40;
extern Vec D_002482D0;
extern float D_0025BA20[], D_0025BA28[];
extern int vaCollLineFix_Metropolis(float *, float *, int, int, int);
extern void effectMotionOffsetAlongAxis_Metropolis(void *, float *, const float *, float);
extern float vecDistance_Metropolis(const float *, const float *);

float effectMotionMeasureGroundClearanceAtPoint_Metropolis(float *pos, int ignore, float *out)
{
    Vec end, start;
    float length, distance;

    if (!D_00242B3C) {
        *(UyaQuadword *)start = *(UyaQuadword *)pos;
        *(UyaQuadword *)end = *(UyaQuadword *)pos;
        start[2] += 0.5f;
        end[2] = 0.01f;
        if (vaCollLineFix_Metropolis(start, end, 2, ignore, 0)) {
            if (out)
                *(UyaQuadword *)out = *(UyaQuadword *)D_0025BA20;
            return pos[2] - *D_0025BA28;
        }
        if (out)
            *(UyaQuadword *)out = *(UyaQuadword *)pos;
        return pos[2];
    }

    /* Axis mode measures distance to the endpoint before resolving the hit. */
    *(UyaQuadword *)end = *(UyaQuadword *)&D_002482D0;
    if (D_00242B40) {
        *(UyaQuadword *)end = *(UyaQuadword *)pos;
        effectMotionOffsetAlongAxis_Metropolis(end, end, end, -10.0f);
    }
    effectMotionOffsetAlongAxis_Metropolis(pos, start, pos, -0.5f);
    length = vecDistance_Metropolis(pos, end);
    if (vaCollLineFix_Metropolis(start, end, 2, ignore, 0)) {
        if (out)
            *(UyaQuadword *)out = *(UyaQuadword *)D_0025BA20;
        distance = vecDistance_Metropolis(pos, D_0025BA20);
        if (vecDistance_Metropolis(D_0025BA20, end) > length)
            distance = -distance;
        return distance;
    }
    if (out)
        *(UyaQuadword *)out = *(UyaQuadword *)pos;
    return length;
}
