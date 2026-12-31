extern unsigned *D_00249150;
extern char D_00228BB0[];
void renderQueueLoadingFadeStatePacket_Metropolis(void)
{
    D_00249150[0] = 0x30000000u + 38;
    D_00249150[1] = (unsigned)D_00228BB0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000000u + 38;
    D_00249150 += 4;
}
