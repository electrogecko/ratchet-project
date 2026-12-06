/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef float f32;

extern void memCopy_Metropolis(void *dst, void *src, s32 len);
extern void mobyStartColorPulse_Metropolis(void *moby, void *cfg);

void playerApplyFeedbackPacket_Metropolis(u8 *player, u8 *pkt) {
    if (*(u8 *)(player + 0x1A14) != 0) {
        return;
    }
    if (*(u8 *)(player + 0x24FC) == 0) {
        *(u8 *)(player + 0x24FC) = 1;
        memCopy_Metropolis(player + 0x24EC, pkt, 0x10);
    } else {
        *(u8 *)(player + 0x24FA) |= *(u8 *)(pkt + 0xE);
        *(f32 *)(player + 0x24EC) += *(f32 *)(pkt + 0);
        *(f32 *)(player + 0x24F0) += *(f32 *)(pkt + 4);
        *(f32 *)(player + 0x24F4) += *(f32 *)(pkt + 8);
    }
    if ((*(s8 *)(player + 0x24F9) & 0xF0) == 0) {
        mobyStartColorPulse_Metropolis(*(u8 **)(player + 0x2524), player + 0x2504);
    }
}
