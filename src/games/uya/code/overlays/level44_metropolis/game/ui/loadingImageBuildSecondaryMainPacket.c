// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5DAC

typedef unsigned long u64;

extern u64 D_0022C190[];
extern int D_00241638, D_00241608, D_0024160C, D_00241630, D_00241600;
extern int D_001D5DAC;
extern void loadingGifEmitScaledSprite_Metropolis(u64 **, int, int, int, int, int, int);
extern void loadingGifEmitTilePair256_Metropolis(u64 **, int, int);

void loadingImageBuildSecondaryMainPacket_Metropolis(void)
{
    u64 *packet = D_0022C190;

    /* Six quadwords precede the scaled sprite and two tile pairs. */
    packet[0] = 0x5000000000000001ULL;
    packet[1] = 0xeeeeeeeeeeeeeeeeULL;
    packet[2] = 0;
    packet[3] = 63;
    packet[4] = 0xa0000000a0ULL;
    packet[5] = 25;
    packet[6] = 0x100000000ULL;
    packet[7] = 79;
    packet[8] = 96;
    packet[9] = 21;
    packet[10] = 5;
    packet[11] = 9;
    packet += 12;

    loadingGifEmitScaledSprite_Metropolis(&packet,
        D_00241638, D_00241608, D_0024160C, D_00241630, 256, 256);
    loadingGifEmitTilePair256_Metropolis(&packet, D_00241630, D_001D5DAC);
    loadingGifEmitTilePair256_Metropolis(&packet, D_00241630, D_001D5DAC);
    D_00241600 = (char *)packet - (char *)D_0022C190;
}
