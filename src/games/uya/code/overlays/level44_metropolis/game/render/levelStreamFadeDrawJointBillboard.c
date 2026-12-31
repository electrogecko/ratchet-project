// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void mobyBuildJointWorldMatrix_Metropolis(unsigned char *, int, float *);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void vaDrawBillboardQuad_Metropolis(float *, int, unsigned, int, float, float, float);

void func_0045ED10(unsigned char *obj)
{
    float v[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));

    mobyBuildJointWorldMatrix_Metropolis(obj, 2, matrix);
    vecNormalizeToLength_Metropolis(v, matrix, .01f);
    {
        register UyaQuadword value __asm__("vf2") = loadVector(v);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(loadVector(matrix + 12)));
        storeVector(v, value);
    }

    vaDrawBillboardQuad_Metropolis(v, 11, 0x15103080, 1, .1f, .08f, 0.f);
}
