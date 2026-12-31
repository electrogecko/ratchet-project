// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D71A4

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
/* A scalar symbol anchors the aligned origin vector for the absolute load. */
extern float D_002482D0;
extern Vector D_00249FC0;
extern int D_001D71A4;
extern void vecNormalizeToLength_Metropolis(float *, float *, float);

static inline UyaQuadword readOrigin(void)
{
    UyaQuadword value;
    __asm__ ("lqc2 %0,%1" : "=j"(value) : "m"(D_002482D0));
    return value;
}

static inline UyaQuadword readView(void)
{
    UyaQuadword value;
    __asm__ ("lqc2 %0,%1" : "=j"(value) : "m"(D_00249FC0[0]));
    return value;
}

static inline void writeView(UyaQuadword value)
{
    __asm__ ("sqc2 %1,%0" : "=m"(D_00249FC0[0]) : "j"(value));
}

void modeOverlayRotateViewTowardVector_Metropolis(const float *delta)
{
    UyaQuadword view, offset;
    float length = D_001D71A4;

    offset = readOrigin();
    view = readView();
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(view) : "j"(offset));
    writeView(view);

    offset = loadVector(delta);
    view = readView();
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(view) : "j"(offset));
    writeView(view);

    vecNormalizeToLength_Metropolis(D_00249FC0, D_00249FC0, length);

    view = readView();
    offset = readOrigin();
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(view) : "j"(offset));
    writeView(view);
}
