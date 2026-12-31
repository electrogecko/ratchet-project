// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

/* Keep the right-hand VU0 load ahead of the left-hand load. */
static inline void followAdd(float *dest, const float *lhs, const float *rhs)
{
    UyaQuadword b, a;
    __asm__ volatile ("lqc2 %0,%1" : "=j"(b) : "m"(*(const UyaQuadword *)rhs));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(const UyaQuadword *)lhs));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(a) : "j"(b));
    storeVector(dest, a);
}

static inline void followSub(float *dest, const float *lhs, const float *rhs)
{
    UyaQuadword b, a;
    __asm__ volatile ("lqc2 %0,%1" : "=j"(b) : "m"(*(const UyaQuadword *)rhs));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(const UyaQuadword *)lhs));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(a) : "j"(b));
    storeVector(dest, a);
}

typedef unsigned char u8;
typedef struct { u8 bytes[1120]; } PlayerView;
extern PlayerView D_0024A190[];
extern void vecScale_Metropolis(float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);

void cameraResetFollowTimerIfInactive_Metropolis(u8 *camera)
{
    if (!*(short *)(camera + 134)) {
        u8 *view = D_0024A190[*(int *)(camera + 148)].bytes;
        u8 *p = *(u8 **)(camera + 112);
        u8 *follow = p + 96;
        u8 *spring = p + 384;
        float dir[4] __attribute__((aligned(16)));
        float offset[4] __attribute__((aligned(16)));

        vecScale_Metropolis(dir, (float *)(view + 128), -1.f);
        *(UyaQuadword *)(p + 192) = *(UyaQuadword *)follow = *(UyaQuadword *)(view + 64);
        {
            float dot = vecDot3_Metropolis((float *)follow, dir);
            vecScale_Metropolis((float *)(p + 112), dir, dot);
        }

        clearQuadword(p + 240);
        clearQuadword(p + 256);
        clearQuadword(p + 288);
        {
            register float *src __asm__("$5") = dir;
            vecScale_Metropolis(offset, src, *(float *)(spring + 48));
        }
        followAdd((float *)(p + 176), offset, (float *)follow);
        vecScale_Metropolis(offset, dir, *(float *)(follow + 208));
        followAdd((float *)(p + 272), offset, (float *)follow);
        *(UyaQuadword *)(p + 160) = *(UyaQuadword *)(p + 272);

        followSub((float *)spring, (float *)(camera + 48), (float *)(p + 176));
        *(UyaQuadword *)(p + 400) = *(UyaQuadword *)spring;
        *(UyaQuadword *)p = *(UyaQuadword *)(camera + 48);

        __asm__ volatile("" : : : "memory");
        storeLoadedSumXYZ((float *)(p + 560), (float *)(p + 176), (float *)spring);
        __asm__ volatile("" : : : "memory");
        *(int *)(p + 608) = 0;
    }
}
