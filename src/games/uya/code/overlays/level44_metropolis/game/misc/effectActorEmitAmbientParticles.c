// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB698 D_001DB6A0
typedef int qword __attribute__((mode(TI)));
extern int D_001DB698;
extern int D_001DB6A0;
extern float randomFloatRange_Metropolis(float, float);
extern void mobyGetJointWorldPosition_Metropolis(char *, int, float *);
extern int randomIntMod_Metropolis(int);
extern void vaPartType4aSpawnScaleFromSource_Metropolis(char *, float *, float *, char *, int);

void effectActorEmitAmbientParticles_Metropolis(char *moby)
{
    float pos[4];
    union { qword q; float f[4]; } vel;
    union { qword q; float f[4]; } tmp;
    if (*(unsigned char *)(moby + 0x31) == 0)
    {
        return;
    }
    tmp.q = 0;
    tmp.f[2] = -(randomFloatRange_Metropolis(1.0f, 2.0f) * (1.0f / 60.0f));
    vel.q = tmp.q;
    mobyGetJointWorldPosition_Metropolis(moby, D_001DB698, pos);
    vaPartType4aSpawnScaleFromSource_Metropolis(moby, pos, vel.f, (char *)&D_001DB6A0 + randomIntMod_Metropolis(3) * 16, 1);
}
