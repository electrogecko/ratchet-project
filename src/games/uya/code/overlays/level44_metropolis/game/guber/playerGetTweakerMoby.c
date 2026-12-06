/* shelf-compile-profile: shared */

void *playerGetTweakerMoby_Metropolis(void *player, int index) {
    if (index == 0) {
        return *(void **)((char *)player + 0x2524);
    }
    if (index == 1) {
        return *(void **)((char *)player + 0x544);
    }
    if (index == 2) {
        return *(void **)((char *)player + 0x450);
    }
    return 0;
}
