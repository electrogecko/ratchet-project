// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern unsigned vaColorLerpFunc_Metropolis(unsigned a, unsigned b, float t);

void vaPartType50UpdateBoundsDampedColor_Metropolis(unsigned char *part)
{
    if (*(float *)(part + 16) < 2.0f || *(float *)(part + 16) > 1021.0f ||
        *(float *)(part + 20) < 2.0f || *(float *)(part + 20) > 1021.0f ||
        *(float *)(part + 24) < 2.0f || *(float *)(part + 24) > 1021.0f ||
        vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    if (*(int *)(part + 32)) {
        *(float *)(part + 12) *= 0.99f;
        *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
            0x30FFFFFF, *(unsigned *)(part + 4),
            (float)(*(short *)(part + 10) - 1) / *(short *)(part + 10));
    } else {
        *(float *)(part + 12) *= 0.95f;
        *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
            0x603F1008, *(unsigned *)(part + 4),
            (float)(*(short *)(part + 10) - 1) / *(short *)(part + 10));
    }
}
