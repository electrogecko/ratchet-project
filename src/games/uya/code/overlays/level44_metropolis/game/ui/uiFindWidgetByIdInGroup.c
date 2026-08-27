extern void uiFindWidgetIdMapEntry_Metropolis(void *a0);

void uiFindWidgetByIdInGroup_Metropolis(void *a0, int widgetId) {
    void *p = *(void**)a0;
    uiFindWidgetIdMapEntry_Metropolis((char*)p + 452);
}
