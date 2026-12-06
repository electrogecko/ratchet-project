void *uiInitWidgetIdScanIterator_Metropolis(char *p, int a1, int a2, int a3, int a4) {
    *(int*)(p + 8) = a1;
    *(int*)(p + 4) = a2;
    *(int*)(p + 16) = a4;
    *(int*)(p + 12) = a3;
    *(int*)p = 0;
    return p;
}
