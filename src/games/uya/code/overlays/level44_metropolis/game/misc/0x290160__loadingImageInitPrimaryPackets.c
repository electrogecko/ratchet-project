// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5D80, D_001D5D8C, D_001D5D94, D_001D5D88
extern int D_0024162C;
extern int D_00241614;
extern int D_00241628;
extern int D_002415F4;
extern int D_001FC5D4[4];
extern int D_001D5D80;
extern int D_001D5D8C;
extern int D_001D5D94;
extern int D_001D5D88;
extern int loadingImageAllocAlignedChunk_Metropolis(int *, int);
extern void loadingImageBuildPrimaryMainPacket_Metropolis(void);
extern void loadingImageBuildPrimaryOverlayPacket_Metropolis(void);

void loadingImageInitPrimaryPackets_Metropolis(void)
{
    int cursor;
    D_001D5D80 = 0x3FA000;
    D_00241614 = 0x3FE000;
    D_0024162C = 0x400000;
    cursor = 0x379000;
    D_001D5D8C = loadingImageAllocAlignedChunk_Metropolis(&cursor, 0x40000);
    cursor = 0x379000;
    D_001D5D94 = loadingImageAllocAlignedChunk_Metropolis(&cursor, 0x40000);
    D_00241628 = loadingImageAllocAlignedChunk_Metropolis(&cursor, 0x40000);
    D_001D5D88 = D_001FC5D4[0];
    loadingImageBuildPrimaryMainPacket_Metropolis();
    loadingImageBuildPrimaryOverlayPacket_Metropolis();
    D_002415F4 |= 1;
}
