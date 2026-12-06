/* shelf-compile-profile: opt_stack */
void mobyLoadSequenceDamagePulseConfig_Metropolis(void *m, int seqIndex,
                                                  float *out0, float *out1,
                                                  float *out2, float *out3,
                                                  float *out5, float *out6,
                                                  float *out4,
                                                  unsigned char *outFlag)
{
    unsigned char *entry = *(unsigned char **)((unsigned char *)m + 0x24) + (unsigned int)seqIndex * 4;
    unsigned char *cfg = *(unsigned char **)(*(unsigned char **)(entry + 0x48) + 0x14);

    if (cfg == 0) {
        return;
    }

    *out0 = *(float *)(cfg + 0x08) * (1.0f / 60.0f);
    *out1 = *(float *)(cfg + 0x0C) * (1.0f / 60.0f);
    *out2 = *(float *)(cfg + 0x10) * (1.0f / 3600.0f);
    *out3 = *(float *)(cfg + 0x14) * (1.0f / 3600.0f);
    *out4 = *(float *)(cfg + 0x04) * (1.0f / 3600.0f);
    *out5 = *(float *)(cfg + 0x18);
    *out6 = *(float *)(cfg + 0x1C);

    if (cfg[1] != 0) {
        *outFlag = cfg[1];
    }
}
