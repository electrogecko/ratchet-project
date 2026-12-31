// shelf-compile-profile: g8_opt_stack_vu0_eeas_loop6_mips4_g1
// shelf-hoist-only: D_001DBD40 D_001DBD38 D_001DBD30

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { Vector points[3]; } Triangle;

extern Triangle D_002475E0;
extern float D_00242AB0;
extern float D_001DBD40, D_002475D4;
extern int D_001DBD38, D_002475CC, D_001DBD30, D_002475C4;
extern float randomFloatRange_Metropolis(float, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecTransformByMatrix3_Metropolis(float *, float *, float *);
extern int *vaPartType5aSpawnRandomTickLifetime_Metropolis(float *, float *, int, float);

void jumpPadSpawnLaunchEffect_Metropolis(u8 *obj)
{
    float weights[3];
    Vector pos, offset;
    Triangle triangle;
    float inv;
    int i, j;
    int *part;
    float gravity = -(randomFloatRange_Metropolis(D_001DBD40, D_002475D4) * 0.000277777785f);
    int ticks = randomIntRangeInclusive_Metropolis(D_001DBD38, D_002475CC);

    /* Normalize three random weights for a point on the pad triangle. */
    for (i = 0; i < 3; ++i)
        weights[i] = randomFloatRange_Metropolis(0.0f, 1.0f);
    inv = 1.0f / (weights[0] + weights[1] + weights[2]);
    for (j = 0; j < 3; ++j)
        weights[j] *= inv;

    triangle = D_002475E0;
    vecScale_Metropolis(pos, triangle.points[0], weights[0]);
    vecScale_Metropolis(offset, triangle.points[1], weights[1]);
    {
        register UyaQuadword other __asm__("vf2") = *(UyaQuadword *)offset;
        UyaQuadword sum = loadVector(pos);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(sum) : "j"(other));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)pos) : "j"(sum) : "memory");
    }
    vecScale_Metropolis(offset, triangle.points[2], weights[2]);
    {
        register UyaQuadword other __asm__("vf2") = *(UyaQuadword *)offset;
        UyaQuadword sum = loadVector(pos);
        float *dst = pos;
        float *src = pos;
        register float *matrix __asm__("$6") = (float *)(obj + 192);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(sum) : "j"(other));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)pos) : "j"(sum), "r"(matrix));
        vecTransformByMatrix3_Metropolis(dst, src, matrix);
    }
    {
        register UyaQuadword other __asm__("vf2") = *(UyaQuadword *)(obj + 16);
        UyaQuadword sum = loadVector(pos);
        float *where = pos;
        /* Address of the first component of the shared direction. */
        register float *axis __asm__("$5") = &D_00242AB0;
        int duration = ticks;
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(sum) : "j"(other));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)pos) : "j"(sum), "r"(where));
        part = vaPartType5aSpawnRandomTickLifetime_Metropolis(where, axis, duration, gravity);
    }

    if (part) {
        part[1] = D_001DBD30;
        part[3] = D_002475C4;
    }
}
