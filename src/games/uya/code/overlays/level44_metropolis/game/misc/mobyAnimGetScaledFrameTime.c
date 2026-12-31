// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
float mobyAnimGetScaledFrameTime_Metropolis(unsigned char *moby)
{
    char *seq = (moby[0x42] != 0xFF) ? *(char **)(moby + 0x58) : *(char **)(moby + 0x5C);
    float blend = *(float *)(moby + 0x44);
    if (blend == 0.0f)
    {
        return (float)(*(short *)(seq + 4)) * 0.0625f;
    }
    if (moby[0x42] != moby[0x43] || moby[0x40] > moby[0x41])
    {
        return (float)(*(short *)(seq + 4)) * 0.0625f + blend;
    }
    {
        char *seq2 = *(char **)(moby + 0x5C);
        return ((float)(*(short *)(seq + 4)) * (1.0f - blend) + (float)(*(short *)(seq2 + 4)) * blend) * 0.0625f;
    }
}
