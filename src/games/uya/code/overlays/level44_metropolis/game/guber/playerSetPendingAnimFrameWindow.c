/* shelf-compile-profile: shared */

void playerSetPendingAnimFrameWindow_Metropolis(void *player, int animId, int maxFrame) {
    if (animId >= 0) {
        char *p = (char *)player;
        char *moby = *(char **)(p + 0x2524);
        int idx = *(unsigned char *)(moby + 0x43);
        char *t = *(char **)(moby + 0x24) + idx * 4;
        char *animHeader = *(char **)(t + 0x48);
        if (maxFrame < *(unsigned char *)(animHeader + 0x10)) {
            *(volatile int *)(p + 0x634) = maxFrame;
            *(volatile int *)(p + 0x630) = animId;
        }
    }
}
