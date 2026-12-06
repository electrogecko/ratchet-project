/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern u8 D_26E850[];
extern u32 D_26DE00[];

void weaponPickupSetOClassAndClass_Metropolis(u8 *moby, s32 oclass) {
    *(s16 *)(moby + 0xAA) = (s16)oclass;
    *(u8 *)(moby + 0x22) = D_26E850[(s16)oclass];
    *(u32 *)(moby + 0x24) = D_26DE00[*(u8 *)(moby + 0x22)];
}
