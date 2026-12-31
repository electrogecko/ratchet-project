extern int vaGetTextWidthFunc_Metropolis(float scale, const void *text, int maxLength);

int fontGetTextWidthScaled_Metropolis(float scale, const void *text, int maxLength)
{
    return vaGetTextWidthFunc_Metropolis(scale, text, maxLength);
}
