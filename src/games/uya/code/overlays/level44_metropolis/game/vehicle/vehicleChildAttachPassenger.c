/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern s32 vaGetLocalPlayerIndexForPlayer_Metropolis(u8 *player);
extern void playerSoundSilencePatternGroup_Metropolis(s32 a, s32 b);

void vehicleChildAttachPassenger_Metropolis(u8 *child, u8 *player) {
    s32 idx = vaGetLocalPlayerIndexForPlayer_Metropolis(player);
    s32 team;

    if (idx >= 0) {
        playerSoundSilencePatternGroup_Metropolis(0, *(s32 *)(player + 0x2534));
    }
    *(u8 **)(child + 0x2DC) = player;
    *(s32 *)(player + 0x254C) = 6;
    *(u8 **)(player + 0x2528) = child;
    *(s32 *)(player + 0x252C) = 0;
    (*(void (**)(u8 *, s32, s32, s32, s32))(*(u8 **)(player + 0x14) + 0x34))(player, 0x31, 1, 0, 1);
    *(s32 *)(*(u8 **)(child + 0x2D0) + 0xB8) = *(s32 *)(player + 0x2524);
    *(u32 *)(child + 0x2F8) &= ~0x400;
    team = *(s32 *)(player + 0x2548);
    if (team == 0) {
        *(u8 *)(*(u8 **)(child + 0x2D0) + 0xBE) |= 0x10;
        *(u8 *)(*(u8 **)(child + 0x2D0) + 0xBE) &= ~0x8;
    } else if (team == 1) {
        *(u8 *)(*(u8 **)(child + 0x2D0) + 0xBE) |= 0x8;
        *(u8 *)(*(u8 **)(child + 0x2D0) + 0xBE) &= ~0x10;
    }
    *(s32 *)(*(u8 **)(player + 0x2524) + 0x98) = 0;
    if (idx < 0 && (*(u32 *)(child + 0x2F8) & 0x4000000) != 0) {
        return;
    }
    *(u8 *)(player + 0x1A0A) = 1;
}
