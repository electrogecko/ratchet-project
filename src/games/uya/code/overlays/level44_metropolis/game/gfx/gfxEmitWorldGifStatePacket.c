extern unsigned *D_00249150;
extern char D_00244730[];
void gfxEmitWorldGifStatePacket_Metropolis(void)
{
    D_00249150[0] = 0x30000000u + 3;
    D_00249150[1] = (unsigned)D_00244730;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000000u + 3;
    D_00249150 += 4;
}
