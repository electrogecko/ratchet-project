/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
// shelf-hoist-only: D_001D7E84
extern float D_001D7E84;
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaDeletePart_Metropolis(char *);
extern int vaColorLerpFunc_Metropolis(int, int, float);

void vaPartType7dUpdateColorScaleFloorCull_Metropolis(char *part)
{
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)) != 0 || *(float *)(part + 0xC) < D_001D7E84 * 210000.0f)
    {
        vaDeletePart_Metropolis(part);
    }
    else
    {
        char *sub = part + 0x20;
        float t = (float)(*(short *)(part + 0xA)) * (*(float *)(sub + 0xC));
        *(int *)(part + 4) = vaColorLerpFunc_Metropolis(*(int *)(sub + 8), *(int *)(sub + 4), t);
        *(float *)(part + 0xC) += *(float *)(part + 0x20);
    }
}
