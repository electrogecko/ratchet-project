// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));
static inline float fabsf_inline(float x)
{
    float r;
    __asm__ ("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
extern void vecScale_Metropolis(float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);
extern void vecCross_Metropolis(float *, float *, float *);

void weaponRewardBuildFacingVector_Metropolis(float *outMtx, float *dir)
{
    union { qword q; float f[4]; } v0;
    union { qword q; float f[4]; } v1;
    union { qword q; float f[4]; } v2;
    v0.q = 0;
    v1.q = 0;
    v0.f[0] = 1.0f;
    v1.f[1] = 1.0f;
    vecScale_Metropolis(v2.f, dir, -1.0f);
    if (fabsf_inline(vecDot3_Metropolis(v0.f, v2.f)) > 0.98f)
    {
        vecCross_Metropolis(outMtx, v2.f, v1.f);
    }
    else
    {
        vecCross_Metropolis(outMtx, v2.f, v0.f);
    }
    vecCross_Metropolis(outMtx + 4, outMtx, v2.f);
    *(qword *)(outMtx + 8) = v2.q;
}
