extern unsigned int *D_00249150;
extern char D_001DA150[8];
extern char D_00228E10[];
extern char D_00244200[];

void levelEmitLoadingClearGifState_Metropolis(void)
{
    D_00249150[0] = 0x30000002U;
    D_00249150[1] = (unsigned int)D_001DA150;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000002U;
    D_00249150 += 4;
    D_00249150[0] = 0x30000029U;
    D_00249150[1] = (unsigned int)D_00228E10;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000029U;
    D_00249150 += 4;
    D_00249150[0] = 0x30000003U;
    D_00249150[1] = (unsigned int)D_00244200;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000003U;
    D_00249150 += 4;
}
