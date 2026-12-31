/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
// shelf-hoist-only: D_001DB828 D_001DB82C D_001DB830 D_001DB834
extern int D_001DB828, D_001DB82C, D_001DB830, D_001DB834;
extern int randomIntRangeInclusive_Metropolis(int, int);
extern float randomAngleRadians_Metropolis(void);
extern void oClass0cbeDrawVisualEffectTex_Metropolis(char *, int, float, int, int, float, float, int, char *);

void oClass0cbeVisualDrawCallback_Metropolis(char *moby)
{
    char *pos = moby + 0x10;
    int a = randomIntRangeInclusive_Metropolis(0x5F, 0x6F);
    float ang = randomAngleRadians_Metropolis();
    oClass0cbeDrawVisualEffectTex_Metropolis(pos, D_001DB830, *(float *)(moby + 0x2C), a, D_001DB828, ang, 1.0f, 2, moby);
    {
        float sz = *(float *)(moby + 0x2C) * 0.5f;
        int b = randomIntRangeInclusive_Metropolis(0x6F, 0x7F);
        float ang2 = randomAngleRadians_Metropolis();
        oClass0cbeDrawVisualEffectTex_Metropolis(pos, D_001DB834, sz, b, D_001DB82C, ang2, 1.0f, 2, moby);
    }
}
