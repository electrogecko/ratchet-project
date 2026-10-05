/* shelf-compile-profile: shared */

int uiPreloadedImageMenuTextWidgetId_Metropolis(void *source, int column, int visibleRow) {
    int stride = *(int *)((char *)source + 0x14) * *(int *)((char *)source + 0x10);
    int id = 0x004F0000 + visibleRow;
    return (column * stride) + id;
}
