// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern int collisionSegmentIsClear_Metropolis(float *, float *, int);

/* Keep both VU reads after the scalar stores that form the horizontal offset. */
static inline void addProbeOrigin(float *end, const float *start)
{
    UyaQuadword v = loadVector(end);
    UyaQuadword src;
    __asm__ ("lqc2 %0,%1" : "=j"(src) : "m"(*(const UyaQuadword *)start), "m"(*(UyaQuadword *)end));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(src));
    storeVector(end, v);
}

int effect109dGroupSelectPrimaryChild_Metropolis(u8 *obj)
{
    Vector start, end;
    u8 *p = *(u8 **)(obj + 104);
    int i;
    float angle;

    *(UyaQuadword *)start = *(UyaQuadword *)(p + 128);
    angle = *(float *)(*(u8 **)(*(u8 **)(p + 8) + 9508) + 248);
    for (i = 0; i < 4; ++i) {
        angle = angleAddWrapPi_Metropolis(angle, 1.57079637f);
        end[0] = vaFastCosf_Metropolis(angle) * 2.0f;
        end[1] = vaFastSinf_Metropolis(angle) * 2.0f;
        end[2] = 0.0f;
        addProbeOrigin(end, start);
        if (!collisionSegmentIsClear_Metropolis(start, end, 0))
            goto blocked;
    }

    if (*(int *)(p + 320) != 1 || !*(int *)p) {
        *(int *)(p + 320) = 0;
        return 0;
    }
    goto checkChild;

blocked:
    *(int *)(p + 320) = 1;
    return 1;

checkChild:
    {
        int index = *(int *)p - 1;
        u8 *child = *(u8 **)((unsigned int)p + (index << 2) + 16);
        *(UyaQuadword *)start = *(UyaQuadword *)(child + 16);
        angle = *(float *)(*(u8 **)(*(u8 **)(p + 8) + 9508) + 248);
        for (i = 0; i < 4; ++i) {
            angle = angleAddWrapPi_Metropolis(angle, 1.57079637f);
            end[0] = vaFastCosf_Metropolis(angle) * 2.0f;
            end[1] = vaFastSinf_Metropolis(angle) * 2.0f;
            end[2] = 0.0f;
            addProbeOrigin(end, start);
            if (!collisionSegmentIsClear_Metropolis(start, end, 0))
                goto blocked;
        }
    }
    *(int *)(p + 320) = 0;
    return 0;
}
