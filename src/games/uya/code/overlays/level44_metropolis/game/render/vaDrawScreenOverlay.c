extern unsigned *D_00249150;
extern int D_001FC5D0[];
extern char D_001A3980[];
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);

void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int alpha)
{
    vaVU0_addGSRegister_Metropolis(78, (0x31000000 | (D_001FC5D0[2] >> 13)) | 0x100000000UL);
    vaVU0_addGSRegister_Metropolis(1, r | ((unsigned long)g << 8) | ((unsigned long)b << 16) | ((unsigned long)alpha << 24));

    D_00249150[0] = 0x30000014;
    D_00249150[1] = (unsigned)D_001A3980;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000014;
    D_00249150 += 4;
    vaVU0_addGSRegister_Metropolis(78, 0x31000000 | (D_001FC5D0[2] >> 13));
}
