// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int D_001F0B80[];
extern char D_01F37FF0[];
extern int *D_00240410;
extern void assetRunImmediateTransferPump_Metropolis(char *, int, int);
int levelLoadKickTransitionPackageTransfer_Metropolis(void)
{
    int size = ((D_001F0B80[0x674/4] << 11) + 0x1057) & 0xfffff000;
    D_00240410 = (int *)(((int)D_01F37FF0 - size) & -16);
    *D_00240410 = 96;
    { int offset = D_001F0B80[0x670/4] + D_001F0B80[0x64c/4];
      assetRunImmediateTransferPump_Metropolis((char *)D_00240410 + *D_00240410, offset, D_001F0B80[0x674/4]); }
    return 1;
}

