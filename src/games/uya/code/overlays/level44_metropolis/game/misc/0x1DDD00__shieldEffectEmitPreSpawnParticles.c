// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC190 D_001DC198 D_001DC19C D_001DC1A0 D_001DC1A4 D_001DC18C D_001DC17C D_001DC178 D_001DC174 D_001DC170 D_001DC180 D_001DC184 D_001DC188 D_001DC194
typedef int qword __attribute__((mode(TI)));
extern int D_001DC190, D_001DC17C, D_001DC178, D_001DC174, D_001DC170;
extern int D_001DC180, D_001DC184, D_001DC188, D_001DC194;
extern float D_001DC198, D_001DC19C, D_001DC1A0, D_001DC1A4, D_001DC18C;
extern float randomFloatRange_Metropolis(float, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void *vaPartType04Spawn_Metropolis(void *, float *, int, int, int, int, int, int);

void shieldEffectEmitPreSpawnParticles_Metropolis(void *pos)
{
    int i;
    for (i = 0; i < D_001DC190; i++)
    {
        union { qword q; float f[4]; } dir;
        union { qword q; float f[4]; } tmp;
        tmp.q = 0;
        tmp.f[0] = randomFloatRange_Metropolis(D_001DC198, D_001DC19C);
        tmp.f[1] = randomFloatRange_Metropolis(D_001DC198, D_001DC19C);
        tmp.f[2] = randomFloatRange_Metropolis(D_001DC1A0, D_001DC1A4);
        dir.q = tmp.q;
        vecNormalizeToLength_Metropolis(dir.f, dir.f, D_001DC18C * (1.0f / 60.0f));
        vaPartType04Spawn_Metropolis(
            pos, dir.f,
            (D_001DC17C << 24) | (D_001DC178 << 16) | (D_001DC174 << 8) | D_001DC170,
            (D_001DC178 << 16) | (D_001DC174 << 8) | D_001DC170,
            D_001DC180, D_001DC184, D_001DC188, D_001DC194);
    }
}
