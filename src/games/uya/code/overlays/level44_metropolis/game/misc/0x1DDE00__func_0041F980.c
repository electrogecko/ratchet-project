// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC150
extern float D_002481CC;
extern int D_001DC150;
extern int randomIntMod_Metropolis(int);
extern void shieldEffectEmitPreSpawnSparkles_Metropolis(char *);
extern void shieldEffectEmitPreSpawnQuads_Metropolis(char *);
extern void shieldEffectEmitPreSpawnParticles_Metropolis(char *);

void func_0041F980(char *moby)
{
    int count = D_001DC150;
    char *pvar = *(char **)(moby + 0x68);
    int i;
    if (D_002481CC > 0.7f && D_002481CC < 0.85f)
    {
        count -= 1;
    }
    else if (D_002481CC > 0.85f)
    {
        count -= 2;
    }
    for (i = 0; i < count; i++)
    {
        if (randomIntMod_Metropolis(4) != 0)
        {
            shieldEffectEmitPreSpawnSparkles_Metropolis(pvar + 0x10);
        }
        else
        {
            shieldEffectEmitPreSpawnQuads_Metropolis(moby);
        }
    }
    shieldEffectEmitPreSpawnParticles_Metropolis(pvar + 0x10);
}
