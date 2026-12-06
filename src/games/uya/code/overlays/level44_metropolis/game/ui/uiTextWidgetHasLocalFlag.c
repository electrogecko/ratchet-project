int uiTextWidgetHasLocalFlag_Metropolis(unsigned char *p, unsigned char flag) {
    unsigned v = p[68];
    return (v & flag) != 0;
}
