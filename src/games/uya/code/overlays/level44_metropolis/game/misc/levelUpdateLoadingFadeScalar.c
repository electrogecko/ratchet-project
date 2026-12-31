// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_levelLoadingFadeScalar_Metropolis
extern float g_levelLoadingFadeScalar_Metropolis;

void levelUpdateLoadingFadeScalar_Metropolis(int cur, int total, int fadeIn, int fadeOut)
{
    int last = total - 1;
    if (cur <= 0 || cur >= last)
    {
        g_levelLoadingFadeScalar_Metropolis = 0.0f;
    }
    else if (cur <= fadeIn)
    {
        g_levelLoadingFadeScalar_Metropolis = (float)cur / (float)fadeIn;
    }
    else if (cur > last - fadeOut)
    {
        g_levelLoadingFadeScalar_Metropolis = (float)(last - cur) / (float)fadeOut;
    }
    else
    {
        g_levelLoadingFadeScalar_Metropolis = 1.0f;
    }
    g_levelLoadingFadeScalar_Metropolis = 1.0f - g_levelLoadingFadeScalar_Metropolis;
}
