// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));

struct Pvar109a
{
    char pad0[0x78];
    float heightOff;
    char pad7c[0x1B4];
    void *targetMoby;
    char pad234[0x2C];
    qword pos260;
    qword pos270;
    qword pos280;
};

extern void *g_globalStateMoby_Metropolis[];
extern float vecDistance_Metropolis(float *, float *);
extern int vaCollLineFix_Metropolis(float *, float *, int, char *, int);

void effect109aRefreshDirectMovementTarget_Metropolis(char *moby)
{
    union { qword q; float f[4]; } p0;
    union { qword q; float f[4]; } p1;
    struct Pvar109a *pvar = *(struct Pvar109a **)(moby + 0x68);
    p0.q = *(qword *)(moby + 0x10);
    p1.q = pvar->pos270;
    p0.f[2] += pvar->heightOff;
    p1.f[2] += pvar->heightOff;
    if (vecDistance_Metropolis(p0.f, p1.f) < 30.0f)
    {
        if (vaCollLineFix_Metropolis(p0.f, p1.f, 0x10, moby, 0) == 0)
        {
            pvar->pos260 = pvar->pos270;
            pvar->pos280 = pvar->pos270;
            return;
        }
    }
    if (g_globalStateMoby_Metropolis[0] != 0 && g_globalStateMoby_Metropolis[0] == pvar->targetMoby)
    {
        pvar->pos260 = pvar->pos270;
        pvar->pos280 = pvar->pos270;
    }
}
