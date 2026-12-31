/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaDeletePart_Metropolis(char *);
extern int vaColorLerpFunc_Metropolis(int, int, float);

void vaPartType34UpdateColorScaleLifetime_Metropolis(char *part)
{
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)) != 0)
    {
        vaDeletePart_Metropolis(part);
    }
    else
    {
        char *sub = part + 0x20;
        float t = (float)(*(short *)(part + 0xA)) * (*(float *)(sub + 0x10));
        *(int *)(part + 4) = vaColorLerpFunc_Metropolis(*(int *)(sub + 0xC), *(int *)(sub + 8), t);
        *(float *)(part + 0xC) = ((*(float *)(part + 0x20) - *(float *)(sub + 4)) * t + *(float *)(sub + 4)) * 210000.0f;
    }
}
