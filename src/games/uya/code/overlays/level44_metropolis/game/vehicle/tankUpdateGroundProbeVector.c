// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g64
// shelf-hoist-only: D_001DB550 D_001DB520

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
extern Vector D_001DB550[4];
extern float D_001DB520;
extern Vector D_0025BA40[];
extern const Vector D_002440A0;
extern void vecTransformByMatrix3_Metropolis(float *, float *, u8 *);
extern void vecScale_Metropolis(float *, u8 *, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, u8 *, int);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);

void tankUpdateGroundProbeVector_Metropolis(u8 *obj)
{
    u8 *data = *(u8 **)(obj + 104);
    u8 *driver = *(u8 **)(data + 352);
    Vector start, end, sum, normal;
    int i;

    clearQuadword(sum);
    for (i = 0; i < 4; i++) {
        UyaQuadword result, up;

        vecTransformByMatrix3_Metropolis(start, D_001DB550[i], (*(u8 **)(driver + 720)) + 192);
        storeLoadedSumXYZ(start, start, (float *)((*(u8 **)(driver + 720)) + 16));
        vecScale_Metropolis(end, (*(u8 **)(driver + 720)) + 224, -D_001DB520);
        storeLoadedSumXYZ(end, end, start);

        if (vaCollLineFix_Metropolis(start, end, 4, (*(u8 **)(driver + 720)), 0)) {
            *(UyaQuadword *)normal = *(UyaQuadword *)D_0025BA40;
            vecNormalizeToLength_Metropolis(normal, normal, 1.0f);
            result = loadVector(sum);
            up = loadVector(normal);
        } else {
            result = loadVector(sum);
            __asm__ volatile ("lqc2 %0,%1" : "=j"(up) : "i"(D_002440A0));
        }

        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(up));
        __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)sum) : "j"(result));
    }
    vecNormalizeToLength_Metropolis((float *)(data + 256), sum, 1.0f);
}
