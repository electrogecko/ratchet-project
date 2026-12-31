#ifndef UYA_METROPOLIS_CUBIC_XYZ_H
#define UYA_METROPOLIS_CUBIC_XYZ_H

#include "metropolis_quadword.h"

/* Endpoint copies keep W. The cubic path only interpolates XYZ and clears W. */
static inline void interpolateCubicXYZ(
    float *out, const float *start, const float *end,
    const float *prev, const float *next, float t)
{
    float t2, t3;
    float a, b, c;

    if (t == 0.0f) {
        *(UyaQuadword *)out = *(const UyaQuadword *)start;
        return;
    }
    if (t == 1.0f) {
        *(UyaQuadword *)out = *(const UyaQuadword *)end;
        return;
    }
    t2 = t * t;
    t3 = t2 * t;

    a = (next[0] - end[0]) - (prev[0] - start[0]);
    b = prev[0] - start[0] - a;
    c = end[0] - prev[0];
    out[0] = a * t3 + b * t2 + c * t + start[0];

    a = (next[1] - end[1]) - (prev[1] - start[1]);
    b = prev[1] - start[1] - a;
    c = end[1] - prev[1];
    out[1] = a * t3 + b * t2 + c * t + start[1];

    a = (next[2] - end[2]) - (prev[2] - start[2]);
    b = prev[2] - start[2] - a;
    c = end[2] - prev[2];
    out[2] = a * t3 + b * t2 + c * t + start[2];
    out[3] = 0.0f;
}

#endif
