// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));
static inline float sqrtf_inline(float x)
{
    float r;
    __asm__ ("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
extern void matrixFromEuler4x4_Metropolis(float *, char *);
extern void matrixTranspose3x3To4x4_Metropolis(float *, float *);
extern void vecTransformByMatrix4_Metropolis(float *, float *, float *);
extern float vaFastArcTan_Metropolis(float, float);

void playerMeasureMovementSpacePitchYaw_Metropolis(char *player, qword *inVec, float *out)
{
    float m0[16];
    float m1[16];
    union { qword q; float f[4]; } v;
    v.q = *inVec;
    matrixFromEuler4x4_Metropolis(m0, *(char **)(player + 0x2524) + 0xF0);
    matrixTranspose3x3To4x4_Metropolis(m1, m0);
    vecTransformByMatrix4_Metropolis(v.f, v.f, m1);
    out[0] = vaFastArcTan_Metropolis(sqrtf_inline(v.f[0] * v.f[0] + v.f[2] * v.f[2]), v.f[1]);
    out[1] = -vaFastArcTan_Metropolis(v.f[2], v.f[0]);
}
