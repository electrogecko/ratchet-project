/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u128 __attribute__((mode(TI)));

extern u8 D_24A040[];
extern void memCopy_Metropolis(void *, void *, s32);

void cameraCopyStoredCinematicFrame_Metropolis(u8 *cam) {
    u8 *slot = *(s32 *)(cam + 0x94) * 0x460 + D_24A040;
    *(u128 *)(cam + 0x30) = *(u128 *)(slot + 0x230);
    memCopy_Metropolis(cam, slot + 0x200, 0x30);
}
