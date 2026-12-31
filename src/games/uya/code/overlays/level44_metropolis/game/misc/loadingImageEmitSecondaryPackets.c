extern unsigned int *D_00249150;
extern int D_00241600, D_00241604;
extern char D_0022C190[], D_0022CA30[];

void loadingImageEmitSecondaryPackets_Metropolis(void)
{
    D_00249150[0] = (D_00241600 >> 4) | 0x30000000U;
    D_00249150[1] = (unsigned int)D_0022C190;
    D_00249150[2] = 0;
    D_00249150[3] = (D_00241600 >> 4) | 0x50000000U;
    D_00249150 += 4;
    D_00249150[0] = (D_00241604 >> 4) | 0x30000000U;
    D_00249150[1] = (unsigned int)D_0022CA30;
    D_00249150[2] = 0;
    D_00249150[3] = (D_00241604 >> 4) | 0x50000000U;
    D_00249150 += 4;
}
