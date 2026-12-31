// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecLength_Metropolis(const float *vector);
extern float vecDot3_Metropolis(const float *a, const float *b);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);

typedef struct {
    int count;
    float points[0][4] __attribute__((aligned(16)));
} Path;

extern Path *D_28FE00[];

int pathProjectPointToIndexedPolyline_Metropolis(int path, const float *point, float *position, float distance)
{
    float delta[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float result[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float unit[4] __attribute__((aligned(16)));
    float cross[4] __attribute__((aligned(16)));
    float along[4] __attribute__((aligned(16)));
    int changed = 0;
    int i;

    *(UyaQuadword *)result = *(const UyaQuadword *)point;
    for (i = 0; i < D_28FE00[path]->count - 1; i++) {
        float len, t;
        Path *node = (Path *)((unsigned char *)D_28FE00[path] + i * 16);

        /* Advancing the header view by one quadword selects the next segment. */
        if (node->points[0][3] == 0.0f)
            continue;
        {
            UyaQuadword v, w;

            __asm__ ("lqc2 %1,%2\n\tlqc2 %0,%3\n\tvsub.xyz %0,%0,%1"
                     : "=j"(w), "=j"(v)
                     : "m"(*(UyaQuadword *)(node->points[0])), "m"(*(UyaQuadword *)(result)));
            storeVector(delta, w);
        }
        delta[2] = 0.0f;
        {
            UyaQuadword v, w;

            __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvsub.xyz %1,%1,%0"
                     : "=j"(v), "=j"(w)
                     : "m"(*(UyaQuadword *)(node->points[0])), "m"(*(UyaQuadword *)(node->points[1])));
            storeVector(direction, w);
        }
        direction[2] = 0.0f;
        vecNormalizeToLength_Metropolis(unit, direction, 1.0f);
        vecCross_Metropolis(cross, delta, unit);
        if (__builtin_fabsf(cross[2]) > distance)
            continue;

        len = vecLength_Metropolis(direction);
        t = vecDot3_Metropolis(delta, unit);
        if (t > len || t < 0.0f) {
            /* Outside the segment, only its starting point is tested. */
            if (vecLength_Metropolis(delta) < distance) {
                vecNormalizeToLength_Metropolis(offset, delta, distance);
                storeLoadedSumXYZ(result, offset, D_28FE00[path]->points[i]);
                result[2] = point[2];
                changed = 1;
            }
        } else {
            vecNormalizeToLength_Metropolis(along, unit, t);
            {
                UyaQuadword v, w;

                __asm__ ("lqc2 %1,%2\n\tlqc2 %0,%3\n\tvsub.xyz %0,%0,%1"
                         : "=j"(w), "=j"(v)
                         : "m"(*(UyaQuadword *)(along)), "m"(*(UyaQuadword *)(delta)));
                storeParticleVector(offset, w);
            }
            vecNormalizeToLength_Metropolis(offset, offset, distance);
            {
                UyaQuadword base = loadParticleVector(along);
                UyaQuadword step = loadVector(offset);

                /* Preserve the input height before updating the result. */
                __asm__ ("vadd.xyz %0,%0,%1" : "+j"(step) : "j"(base), "f"(point[2]));
                storeVector(offset, step);
            }
            storeLoadedSumXYZ(result, offset, D_28FE00[path]->points[i]);
            result[2] = point[2];
            changed = 1;
        }
    }

    if (changed)
        *(UyaQuadword *)position = *(UyaQuadword *)result;
    return changed;
}
