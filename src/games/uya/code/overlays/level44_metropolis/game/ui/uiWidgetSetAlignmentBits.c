/* shelf-compile-profile: shared */

void uiWidgetSetAlignmentBits_Metropolis(void *widget, unsigned int horizontal, unsigned int vertical) {
    unsigned int flags = *(unsigned int *)((char *)widget + 0xC);
    flags &= 0xFFFFF9FF;
    flags |= horizontal << 9;
    flags &= 0xFFFFE7FF;
    flags |= vertical << 11;
    *(unsigned int *)((char *)widget + 0xC) = flags;
}
