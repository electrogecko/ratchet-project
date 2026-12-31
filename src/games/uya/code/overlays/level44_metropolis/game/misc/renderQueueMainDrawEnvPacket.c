extern unsigned int *D_00249150;
extern unsigned int D_240588;
extern void D_00139D20(unsigned int);

void renderQueueMainDrawEnvPacket_Metropolis(void)
{
    if (D_00249150 != 0)
    {
        D_00249150[0] = 0x30000009U;
        D_00249150[1] = (D_240588 + 0x30) & 0x0FFFFFFFU;
        D_00249150[2] = 0;
        D_00249150[3] = 0x50000009U;
        D_00249150 += 4;
    }
    else
    {
        D_00139D20(D_240588 + 0x30);
    }
}
