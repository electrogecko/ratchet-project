/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

void playerUpdateWeaponMobySlotRemote_Metropolis(u8 *player, s32 idx) {
    u8 *obj = *(u8 **)(player + 0x2534);
    u8 *slot = idx * 0x50 + player;
    if ((*(u32 *)(obj + 0x1A0) & *(u32 *)(slot + 0x460)) != 0) {
        *(u8 *)(slot + 0x458) = 1;
    } else {
        *(u8 *)(slot + 0x458) = 0;
    }
}
