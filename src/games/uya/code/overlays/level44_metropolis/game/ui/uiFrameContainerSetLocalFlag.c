/* shelf-compile-profile: opt_stack */
void uiFrameContainerSetLocalFlag_Metropolis(void *w, int mask, int enabled)
{
    if (enabled) {
        *(*(unsigned char **)((unsigned char *)w + 0x2C) + 0x4C) |= mask;
    } else {
        *(*(unsigned char **)((unsigned char *)w + 0x2C) + 0x4C) &= ~mask;
    }
}
