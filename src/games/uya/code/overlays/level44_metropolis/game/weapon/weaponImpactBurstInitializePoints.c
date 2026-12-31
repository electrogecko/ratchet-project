// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
extern float D_00242AB0[], D_0025BA40[];
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, int, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern float randomAngleRadians_Metropolis(void);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern float vecDot3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);

void weaponImpactBurstInitializePoints_Metropolis(u8 *obj)
{
    float *p = *(float **)(obj + 104);
    float half = p[40] * .5f;
    float offset[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));

    float radius;
    register int i __asm__("$18");

    /* Three points use the inner radius and five use the outer band. */
    if (!((u8 *)p)[190]) {
        float height = collSampleRaisedPointLineHit_Metropolis((float *)(obj + 16), 0, 0, 3.0f);
        float *point;

        i = 0;
        point = p + 8;
        vecNormalizeToLength_Metropolis(p, D_0025BA40, 1.0f);
        p[3] = height;

        for (; i < 8; i++, point += 4) {
            float angle;
            radius = i < 3 ? randomFloatRange_Metropolis(0, half)
                           : randomFloatRange_Metropolis(half, p[40]);
            angle = randomAngleRadians_Metropolis();
            clearQuadword(offset);
            offset[0] = vaFastCosf_Metropolis(angle) * radius;
            offset[1] = vaFastSinf_Metropolis(angle) * radius;
            storeLoadedSumXYZ(point, offset, (float *)(obj + 16));
            point[2] = p[3];
            point[3] = radius;
        }
    } else {
        register int i __asm__("$19");
        float *point;

        i = 0;
        point = p + 8;
        /* Project the reference direction onto the plane normal to p. */
        *(UyaQuadword *)origin = *(UyaQuadword *)(obj + 16);
        {
            UyaQuadword delta;
            __asm__ ("lqc2 %0,%1" : "=j"(delta) : "i"(D_00242AB0));
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(loadVector(origin)));
            storeVector(axis, delta);
        }
        vecScale_Metropolis(axis, p, vecDot3_Metropolis(p, axis));
        storeLoadedSumXYZ(axis, origin, axis);
        {
            UyaQuadword delta;
            __asm__ ("lqc2 %0,%1" : "=j"(delta) : "i"(D_00242AB0));
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(loadVector(axis)));
            storeVector(axis, delta);
        }
        vecNormalizeToLength_Metropolis(axis, axis, 1.0f);
        *(UyaQuadword *)(p + 4) = *(UyaQuadword *)axis;

        for (; i < 8; i++, point += 4) {
            clearQuadword(offset);
            vecRotateAroundAxis_Metropolis(offset, axis, p, randomAngleRadians_Metropolis());
            radius = i < 3 ? randomFloatRange_Metropolis(0, half)
                           : randomFloatRange_Metropolis(half, p[40]);
            vecScale_Metropolis(offset, offset, radius);
            storeLoadedSumXYZ(point, offset, (float *)(obj + 16));
            point[3] = radius;
        }
    }
}
