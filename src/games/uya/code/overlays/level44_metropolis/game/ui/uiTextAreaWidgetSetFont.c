void uiTextAreaWidgetSetFont_Metropolis(char *p, char font) {
    char *sub = *(char**)(p + 44);
    sub[88] = font;
    *(volatile int*)(p + 52) = 0;
    *(volatile char*)(p + 48) = 0;
}
