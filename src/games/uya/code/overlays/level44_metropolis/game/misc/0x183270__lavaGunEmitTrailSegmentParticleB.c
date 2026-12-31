// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB1AC
typedef int qword __attribute__((mode(TI)));

struct TwoInts
{
    int a[2];
};

extern struct TwoInts D_00246A30[];
extern int D_001DB1AC;
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern void *vaPartType6dSpawnDampedDrift_Metropolis(void *, float *, int, float);

void *lavaGunEmitTrailSegmentParticleB_Metropolis(char *moby, void *pos, qword *dir)
{
    union { qword q; float f[4]; } v;
    struct TwoInts arr;
    char *pv = *(char **)(moby + 0x68);
    float r;
    void *ret;
    v.q = *dir;
    vecNormalizeToLength_Metropolis(v.f, v.f, 0.05f);
    arr = D_00246A30[0];
    r = randomFloatRange_Metropolis(0.05f, 0.1f);
    ret = vaPartType6dSpawnDampedDrift_Metropolis(pos, v.f, arr.a[D_001DB1AC % 2], (r * *(float *)(pv + 0x40)) * 0.1f);
    D_001DB1AC++;
    return ret;
}
