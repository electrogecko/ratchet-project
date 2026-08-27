void uiFrameWidgetSetCornerColors_Metropolis(char *p, int c0, int c1, int c2, int c3) {
    *(volatile int*)(p + 68) = c3;
    *(volatile int*)(p + 56) = c0;
    *(volatile int*)(p + 60) = c1;
    *(volatile int*)(p + 64) = c2;
}
