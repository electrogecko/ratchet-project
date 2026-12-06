/* shelf-compile-profile: shared */

extern int fontPrintUnitScale_Metropolis(int, int, int, float);

int guiHudTextBehaviorMeasureTextWidth_Metropolis(unsigned char *behavior)
{
    float *scale = *(float **)(behavior + 4);

    return fontPrintUnitScale_Metropolis(*(int *)(behavior + 56), -1, *(int *)(behavior + 40), *scale);
}
