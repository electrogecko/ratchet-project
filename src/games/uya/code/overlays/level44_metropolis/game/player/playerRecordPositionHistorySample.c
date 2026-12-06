/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u128 __attribute__((mode(TI)));

void playerRecordPositionHistorySample_Metropolis(u8 *p) {
    ((u128 *)(p + 0x1DC0))[*(s32 *)(p + 0x2348)] = *(u128 *)(p + 0xA0);
    *(s32 *)(p + 0x2348) = (*(s32 *)(p + 0x2348) + 1) % 0x20;
    *(s32 *)(p + 0x234C) += 1;
    if (*(s32 *)(p + 0x234C) > 0x20) {
        *(s32 *)(p + 0x234C) = 0x20;
    }
}
