/* shelf-compile-profile: shared */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *moby);

void mobySpawnInitFromSource_Metropolis(u8 *moby, u8 *src) {
    *(u8 *)(moby + 0x30) = 0xFF;
    *(u16 *)(moby + 0x32) = 0xFF;
    *(u8 *)(moby + 0x31) = 1;
    if (src != 0) {
        *(u8 **)(moby + 0xB8) = src;
        *(u128 *)(moby + 0x10) = *(u128 *)(src + 0x10);
        *(u128 *)(moby + 0xF0) = *(u128 *)(src + 0xF0);
        *(u64 *)(moby + 0x38) = *(u64 *)(src + 0x38);
        mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    }
}
