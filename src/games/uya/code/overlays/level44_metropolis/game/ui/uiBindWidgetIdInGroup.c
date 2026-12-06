extern void *uiInsertWidgetIdMapEntry_Metropolis(void *a0, int a1, int a2);

void *uiBindWidgetIdInGroup_Metropolis(void *a0, int a1, int a2) {
    void *p = *(void**)a0;
    return uiInsertWidgetIdMapEntry_Metropolis((char*)p + 452, a2, a1);
}
