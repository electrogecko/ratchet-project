#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector center;
    Vector *points;
    int count;
} Polygon;

extern Polygon D_00290F60[];
extern int D_002487A0;
extern float D_001D7C84;
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecClosestPointOnSegmentToPoint_Metropolis(float *, float *, float *, float *);
extern float vecDistance_Metropolis(float *, float *);
extern void vecTransformByMatrix3_Metropolis(float *, float *, float *);
extern void vecLerp3_Metropolis(float *, float *, float *, float);

int collisionClipSegmentAgainstStaticPolygonList_Metropolis(float *start, float *end, float *out)
{
    Vector axes[3], near, a, b;
    float low, high;
    float limit, tolerance, inverse;
    register float epsilon __asm__("$f1");
    int clear;
    int i;

    storeLoadedDifferenceXYZ(axes[0], end, start);
    axes[0][2] = 0.0f;
    /* Use the returned length immediately. The slope division follows a subtraction. */
    inverse = 1.0f / vecLength_Metropolis(axes[0]);
    vecNormalizeToLength_Metropolis(axes[0], axes[0], inverse);
    epsilon = D_001D7C84;
    axes[1][0] = axes[0][1];
    axes[1][1] = -axes[0][0];
    axes[1][2] = 0.0f;
    {
        UyaQuadword up;
        __asm__ ("vmr32.xyzw %0,vf0" : "=j"(up));
        __asm__ ("sqc2 %1,%0" : "=m"(axes[2]) : "j"(up));
    }
    tolerance = epsilon * inverse;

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

    for (i = 0; i < D_002487A0; i++) {
        Polygon *poly = &D_00290F60[i];
        int j;
        float *previous;

        vecClosestPointOnSegmentToPoint_Metropolis(near, start, end, poly->center);
        if (vecDistance_Metropolis(near, poly->center) > poly->center[3])
            continue;
        {
            UyaQuadword x = loadVector(poly->points[0]);
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(x) : "j"(loadVector(start)));
            previous = a;
            __asm__ ("sqc2 %1,%0" : "=m"(a) : "j"(x));
        }
        vecTransformByMatrix3_Metropolis(previous, previous, axes[0]);

        for (j = 1; j < poly->count; j++) {
            int close, accept;
            register float gap __asm__("$f0");

            storeLoadedDifferenceXYZ(b, poly->points[j], start);
            vecTransformByMatrix3_Metropolis(b, b, axes[0]);

            close = 0;
            accept = 0;
            if (__builtin_fabsf(b[1]) < tolerance || (gap = __builtin_fabsf(a[1])) < tolerance)
    
            close = 1;
            if (b[1] * a[1] <= 0.0f || close) {
                register float by __asm__("$f1") = b[1];
                register float ay __asm__("$f3") = a[1];
                register float ax __asm__("$f0") = a[0];
                register float bx __asm__("$f2") = b[0];
                register float hit __asm__("$f3");

                ay -= by;
                by = -by;
                ax -= bx;
                hit = ax / ay;
                hit *= by;
                hit += bx;

                /* Allow small excursions beyond the start and the original endpoint. */
                if (__builtin_fabsf(hit) < tolerance)
                    accept = 1;
                if (limit == 1.0f && hit > 0.0f && hit < tolerance + 1.0f)
                    accept = 1;
                if ((hit > 0.0f && hit <= limit) || accept) {
                    float *p = (float *)(j * 16 + (unsigned)poly->points);
                    float *prev = (float *)((unsigned)p - sizeof(Vector));
                    float bottom = prev[2] - prev[3];
                    float top = bottom + prev[3];

                    if (p[2] < bottom)
                        bottom = p[2];
                    if (p[2] + p[3] > top)
                        top = p[2] + p[3];
                    bottom -= 0.5f;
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
            *(UyaQuadword *)a = *(UyaQuadword *)b;
        }
    }

    if (out && !clear) {
        vecLerp3_Metropolis(out, start, end, limit);
        return 0;
    }
    return 1;
}
