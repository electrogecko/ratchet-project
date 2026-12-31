#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector a, b, center;
    int pad;
    float bottom, height;
} Edge;

extern Edge D_00291760[];
extern int D_002487A4;
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecClosestPointOnSegmentToPoint_Metropolis(float *, float *, float *, float *);
extern float vecDistance_Metropolis(float *, float *);
extern void vecTransformByMatrix3_Metropolis(float *, float *, float *);
extern void vecLerp3_Metropolis(float *, float *, float *, float);

int collisionClipSegmentAgainstStaticEdgeList_Metropolis(float *start, float *end, float *out)
{
    Vector axes[3], near, a, b;
    float low, high;
    float limit;
    int clear;
    int i;

    storeLoadedDifferenceXYZ(axes[0], end, start);
    axes[0][2] = 0.0f;
    /* The first division needs two FPU idle slots. The edge slope uses one after sub.s. */
    vecNormalizeToLength_Metropolis(axes[0], axes[0], 1.0f / vecLength_Metropolis(axes[0]));
    axes[1][0] = axes[0][1];
    axes[1][1] = -axes[0][0];
    axes[1][2] = 0.0f;
    {
        UyaQuadword up;
        __asm__ ("vmr32.xyzw %0,vf0" : "=j"(up));
        __asm__ ("sqc2 %1,%0" : "=m"(axes[2]) : "j"(up));
    }

    if (out)
        *(UyaQuadword *)out = *(UyaQuadword *)end;
    limit = 1.0f;
    clear = 1;
    if (start[2] > end[2]) {
        high = start[2];
        low = end[2];
    } else {
        high = end[2];
        low = start[2];
    }

    for (i = 0; i < D_002487A4; i++) {
        Edge *edge = &D_00291760[i];
        vecClosestPointOnSegmentToPoint_Metropolis(near, start, end, edge->center);
        if (vecDistance_Metropolis(near, edge->center) > edge->center[3])
            continue;

        storeLoadedDifferenceXYZ(a, edge->a, start);
        vecTransformByMatrix3_Metropolis(a, a, axes[0]);
        storeLoadedDifferenceXYZ(b, edge->b, start);
        vecTransformByMatrix3_Metropolis(b, b, axes[0]);

        {
            register float by __asm__("$f1") = b[1];
            register float ay __asm__("$f2") = a[1];
            if (by * ay < 0.0f) {
                register float ax __asm__("$f0") = a[0];
                register float bx __asm__("$f3") = b[0];
                register float hit __asm__("$f2");
                ay -= by;
                by = -by;
                ax -= bx;
                hit = ax / ay;
                hit *= by;
                hit += bx;
                if (hit > 0.0f && hit < limit) {
                    float bottom = edge->bottom;
                    float top = bottom + edge->height;
                    if ((bottom < low && top > high) ||
                        (bottom > low && bottom < high) ||
                        (top > low && top < high)) {
                        limit = hit;
                        if (!out)
                            return 0;
                        clear = 0;
                    }
                }
            }
        }
    }

    if (out && !clear) {
        vecLerp3_Metropolis(out, start, end, limit);
        return 0;
    }
    return 1;
}
