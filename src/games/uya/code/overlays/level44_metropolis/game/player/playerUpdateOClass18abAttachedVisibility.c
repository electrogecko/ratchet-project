/* shelf-compile-profile: shared */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

void playerUpdateOClass18abAttachedVisibility_Metropolis(u8 *player, u8 *moby) {
    u8 a = *(u8 *)(moby + 0x42);
    if (a == *(u8 *)(moby + 0x43) && a >= 3 && *(s32 *)(player + 0x251C) == 0) {
        *(u8 *)(moby + 0x31) = 1;
        *(u16 *)(moby + 0x34) &= ~1;
    } else {
        *(u8 *)(moby + 0x31) = 0;
        *(u16 *)(moby + 0x34) |= 1;
    }
}
