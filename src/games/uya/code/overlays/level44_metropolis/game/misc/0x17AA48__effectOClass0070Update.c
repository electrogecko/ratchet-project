// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
extern float angleAddWrapPi_Metropolis(float, float);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaMobyDeleteFunc_Metropolis(char *);

void effectOClass0070Update_Metropolis(char *moby)
{
    char *pvar = *(char **)(moby + 0x68);
    int total = *(int *)(pvar + 0x14);
    *(float *)(moby + 0x2C) = ((float)(total - *(short *)(pvar + 0x1C)) * *(float *)(pvar + 0x18)) / (float)total;
    *(float *)(moby + 0xF0) = angleAddWrapPi_Metropolis(*(float *)(moby + 0xF0), 0.052359883f);
    *(float *)(moby + 0xF4) = angleAddWrapPi_Metropolis(*(float *)(moby + 0xF4), 0.052359883f);
    *(float *)(moby + 0xF8) = angleAddWrapPi_Metropolis(*(float *)(moby + 0xF8), 0.052359883f);
    if (vaFastDecTimeShort_Metropolis((short *)(pvar + 0x1C)) != 0)
    {
        vaMobyDeleteFunc_Metropolis(moby);
    }
    else
    {
        int half = *(int *)(pvar + 0x14) / 2;
        if (*(short *)(pvar + 0x1C) < half)
        {
            *(unsigned char *)(moby + 0x23) = (*(short *)(pvar + 0x1C) * *(short *)(pvar + 0x1E)) / half;
        }
    }
}
