// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int loadingImageAllocAlignedChunk_Metropolis(int *, int);
extern void loadingImageBuildSecondaryMainPacket_Metropolis(void);
extern void loadingImageBuildSecondaryOverlayPacket_Metropolis(void);
extern int D_001D5DAC, D_00241630, D_001D5DA8, D_001FC5D4[], D_002415F4;

void loadingImageInitSecondaryPackets_Metropolis(void)
{
    int cursor = 0x37c000;
    D_001D5DAC = loadingImageAllocAlignedChunk_Metropolis(&cursor, 0x40000);
    D_00241630 = loadingImageAllocAlignedChunk_Metropolis(&cursor, 0x40000);
    D_001D5DA8 = D_001FC5D4[0];
    loadingImageBuildSecondaryMainPacket_Metropolis();
    loadingImageBuildSecondaryOverlayPacket_Metropolis();
    D_002415F4 |= 2;
}
