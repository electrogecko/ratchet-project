// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Mat[16] __attribute__((aligned(16)));
typedef float Vec[4] __attribute__((aligned(16)));
extern float *mobyGetLinkedTransformState_Metropolis(u8 *);
extern void matrixFromEuler4x4_Metropolis(float *, const float *);
extern void matrixTranspose3x3To4x4_Metropolis(float *, const float *);
extern void vecTransformByMatrix3_Metropolis(float *, const float *, const void *);

int mobyProjectLinkedTransformState_Metropolis(int unused, u8 *obj, float *pos, float *out)
{
    Mat change;
    Vec point;
    Mat work, original;
    Vec origin;
    float *state = mobyGetLinkedTransformState_Metropolis(obj);

    if (!state) {
        clearQuadword(out);
        return 0;
    }
    matrixFromEuler4x4_Metropolis(change, state);
    {
        register UyaQuadword sum __asm__("vf2") = loadVector(pos);
        __asm__("vadd.xyz %0,%0,%1" : "+j"(sum) : "j"(loadVector(state + 4)));
        __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)origin) : "j"(loadVector((float *)(obj + 16))));
        __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)point) : "j"(sum));
    }
    storeLoadedDifferenceXYZ(point, point, origin);
    /* Flag 2 maps the point from the saved basis to the current one. */
    if (*(int *)(state + 15) & 2) {
        matrixFromEuler4x4_Metropolis(original, state + 8);
        matrixTranspose3x3To4x4_Metropolis(work, original);
        vecTransformByMatrix3_Metropolis(point, point, work);
        vecTransformByMatrix3_Metropolis(point, point, obj + 192);
    } else {
        vecTransformByMatrix3_Metropolis(point, point, change);
    }
    storeLoadedSumXYZ(point, point, (float *)(obj + 16));
    /* Return displacement relative to the original input. */
    storeLoadedDifferenceXYZ(out, point, pos);
    return 1;
}
