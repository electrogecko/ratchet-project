// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned long u64;

extern u64 D_00264D00[], D_00248470[], D_00248488[];

void levelLoadBuildIndexedSpriteGsPacket_Metropolis(u64 *packet, int alpha, int mode,
    int blend, int flags, int index)
{
    /* Retail fetches all three words before testing the index. Negative
     * preset indices read the preceding overlay storage and discard it. */
    u64 first = D_00264D00[3 * index];
    u64 second = D_00264D00[3 * index + 1];
    u64 third = D_00264D00[3 * index + 2];

    if (index >= 0) {
        *packet = (second & 28) | 32 | ((u64)mode << 6) | ((u64)alpha << 32);
        packet += 2;
        *packet = blend | ((u64)flags << 2) | ((u64)index << 24);
        packet += 2;
        packet[0] = first;
        packet[2] = third;
    } else if (index < -1) {
        u64 *preset = D_00248470;

        if (index == -3)
            preset = D_00248488;
        *packet = 32 | ((u64)mode << 6) | ((u64)alpha << 32);
        packet += 2;
        *packet = 5;
        packet += 2;
        packet[0] = preset[0];
        packet[2] = preset[2];
    } else {
        *packet = 32 | ((u64)mode << 6) | ((u64)alpha << 32);
        packet += 2;
        *packet = 5;
        packet += 2;
        packet[0] = 0x80000004cc007ffbUL;
        packet[2] = 0;
    }
}
