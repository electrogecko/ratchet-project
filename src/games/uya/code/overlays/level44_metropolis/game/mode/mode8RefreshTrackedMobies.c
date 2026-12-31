extern unsigned char *D_002485DC;
extern unsigned char *D_002485E4;
extern unsigned char *D_00249208[16];

void mode8RefreshTrackedMobies_Metropolis(void)
{
    unsigned char *moby = D_002485DC;
    int count = 0;

    while (moby <= D_002485E4) {
        if (*(short *)(moby + 0xAA) == 0x135F) {
            D_00249208[count++] = moby;
            if (count >= 16)
                break;
        }
        moby += 0x100;
    }
    while (count < 16)
        D_00249208[count++] = 0;
}
