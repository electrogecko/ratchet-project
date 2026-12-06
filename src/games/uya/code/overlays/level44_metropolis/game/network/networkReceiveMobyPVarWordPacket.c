/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef int s32;

extern u8 *D_001DCD4C;
extern void memCopy_Metropolis(void *, void *, s32);

s32 networkReceiveMobyPVarWordPacket_Metropolis(s32 a0, s32 a1, s32 a2, void *a3) {
    s32 buf[2];
    memCopy_Metropolis(buf, a3, 8);
    if (buf[0] >= 0) {
        u8 *moby = D_001DCD4C + (buf[0] << 8);
        if (moby != 0 && *(u8 *)(moby + 0x20) != 0xFE && *(u8 *)(moby + 0x20) != 0xFD) {
            s32 *pvar = *(s32 **)(moby + 0x68);
            if (pvar != 0 && *pvar == -1) {
                *pvar = buf[1];
            }
        }
    }
    return 8;
}
