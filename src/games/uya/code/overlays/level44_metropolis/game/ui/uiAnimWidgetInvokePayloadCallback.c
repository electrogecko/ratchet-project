typedef void (*fn1_t)(void*);
int uiAnimWidgetInvokePayloadCallback_Metropolis(void *a0, void *a1) {
    void *p = *(void**)((char*)a0 + 44);
    fn1_t f = *(fn1_t*)((char*)p + 8);
    if (f) f(a1);
    return 0;
}
