/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef unsigned char u8;
typedef int u128 __attribute__((mode(TI)));

extern u128 D_002487D0[];

void mobyAttitudeCacheMobyPosition_Metropolis(u8 *moby) {
    D_002487D0[0] = *(u128 *)(moby + 0x10);
}

void mobyAttitudeLoadCachedMobyPosition_Metropolis(u8 *moby) {
    *(u128 *)(moby + 0x10) = D_002487D0[0];
}
