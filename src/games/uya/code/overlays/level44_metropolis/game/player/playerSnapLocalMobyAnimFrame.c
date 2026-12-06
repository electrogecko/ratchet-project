/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern void mobyAnimRefreshFramePointers_Metropolis(void *);

void playerSnapLocalMobyAnimFrame_Metropolis(u8 *player, s32 animIdx, s32 frame) {
    u8 *moby = *(u8 **)(player + 0x2524);
    s32 maxF;
    *(u8 *)(moby + 0x41) = frame + 1;
    *(u8 *)(moby + 0x40) = frame;
    maxF = *(u8 *)(*(u8 **)(*(u8 **)(moby + 0x24) + (animIdx << 2) + 0x48) + 0x10) - 1;
    if (maxF < *(u8 *)(moby + 0x41)) {
        *(u8 *)(moby + 0x41) = maxF;
    }
    *(u8 *)(moby + 0x42) = animIdx;
    *(u8 *)(moby + 0x43) = animIdx;
    *(s32 *)(moby + 0x44) = 0;
    mobyAnimRefreshFramePointers_Metropolis(moby);
}
