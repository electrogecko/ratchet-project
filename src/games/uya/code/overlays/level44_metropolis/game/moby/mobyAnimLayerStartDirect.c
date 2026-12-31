// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

extern void mobyAnimLayerAdvanceAndBuildPose_Metropolis(unsigned char *moby, unsigned char *layer);

void mobyAnimLayerStartDirect_Metropolis(unsigned char *moby, unsigned char *layer,
    int sequence, int frame, int duration, int advance)
{
    if (advance)
        mobyAnimLayerAdvanceAndBuildPose_Metropolis(moby, layer);
    layer[0x23] = sequence;
    layer[0x21] = frame;
    layer[0x22] = 0xFF;
    layer[0x20] = 0xFF;
    *(int *)(layer + 0x24) = 0;
    *(float *)(layer + 0x28) = 1.0f;
    /* Retail assumes a nonzero duration. */
    *(float *)(layer + 0x2C) = 1.0f / duration;
}
