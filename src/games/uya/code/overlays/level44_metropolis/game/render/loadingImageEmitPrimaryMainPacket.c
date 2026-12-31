extern int D_002415F8;
extern unsigned char D_229590[];
extern int D_001DA4A4;  /* GP-relative alias for 0x245D34. */
extern int *D_00249150;

void loadingImageEmitPrimaryMainPacket_Metropolis(void)
{
    D_001DA4A4 = 0x6000;
    D_00249150[0] = (D_002415F8 >> 4) | 0x30000000;
    D_00249150[1] = (unsigned int)D_229590;
    D_00249150[2] = 0;
    D_00249150[3] = (D_002415F8 >> 4) | 0x50000000;
    D_00249150 += 4;
}
