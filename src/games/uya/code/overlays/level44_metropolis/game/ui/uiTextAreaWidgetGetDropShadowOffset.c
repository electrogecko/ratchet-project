int uiTextAreaWidgetGetDropShadowOffset_Metropolis(char *p, float *out) {
    char *sub = *(char**)(p + 44);
    *out = *(float*)(sub + 68);
    return 1;
}
