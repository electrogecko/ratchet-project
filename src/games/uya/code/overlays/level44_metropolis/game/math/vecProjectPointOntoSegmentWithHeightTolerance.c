// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float vecDot3_Metropolis(const float *a, const float *b);

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern float vecProjectPointOntoSegment2DAndMeasureDistance_Metropolis(float *out, const float *point,
                                                                      const float *start, const float *end);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern void func_00477BE8(Vec4 *out, Vec4 a, Vec4 b, float t);
extern float func_0049A348(Vec4 *a, Vec4 *b, float t);

float func_0049A588(float *out, const float *point, const float *start, const float *end, float tolerance)
{
    float direction[4] __attribute__((aligned(16)));
    Vec4 origin;

    /* Near both endpoint heights, recover the full point from XY distances. */
    if (tolerance > 0.0f && __builtin_fabsf(point[2] - start[2]) < tolerance &&
        __builtin_fabsf(point[2] - end[2]) < tolerance) {
        float distance = vecProjectPointOntoSegment2DAndMeasureDistance_Metropolis(out, point, start, end);
        float t = vecDistance3_Metropolis(start, out) / vecDistance3_Metropolis(start, end);

        *(Vec4 *)direction = *(const Vec4 *)start;
        origin = *(const Vec4 *)end;

        func_00477BE8((Vec4 *)out, *(Vec4 *)direction, origin, t);
        return distance;
    } else {
        Vec4 axis, a, b;
        float offset, numerator, denominator;
        int i;

        {
            UyaQuadword base, delta;
            UyaQuadword first;

            __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvsub.xyz %1,%1,%0"
                     : "=j"(base), "=j"(delta)
                     : "m"(*(const UyaQuadword *)start), "m"(*(const UyaQuadword *)end));
            first = *(const UyaQuadword *)start;
            /* Keep the output pointer live through the direction store. */
            __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)direction) : "j"(delta), "r"(out) : "memory");
            *(UyaQuadword *)&origin = first;
        }
        vecNormalizeToLength_Metropolis(direction, direction, 1.0f);
        axis = *(Vec4 *)direction;
        offset = -vecDot3_Metropolis(point, direction);
        numerator = vecDot3_Metropolis((float *)&origin, (float *)&axis);
        denominator = vecDot3_Metropolis(direction, (float *)&axis);
        vecScale_Metropolis(out, direction, -(offset + numerator) / denominator);
        storeLoadedSumXYZ(out, out, (float *)&origin);

        /* The full 3D path has no tolerance at the segment ends. */
        i = 0;
        do {
            if (out[i] > start[i] && out[i] > end[i])
                break;
            if (out[i] < start[i] && out[i] < end[i])
                break;
            i++;
        } while (i < 3);
        if (i < 3) {
            float first = vecDistance_Metropolis(out, start);
            float second = vecDistance_Metropolis(out, end);

            if (first < second)
                *(Vec4 *)out = *(const Vec4 *)start;
            else
                *(Vec4 *)out = *(const Vec4 *)end;
        }

        a = *(const Vec4 *)point;
        b = *(Vec4 *)out;
        return func_0049A348(&a, &b, 0.0f);
    }
}
