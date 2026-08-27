typedef void (*fn1_t)(void*);
int uiFrameWidgetInvokeCallback_Metropolis(void *a0, void *a1) {
    fn1_t f = *(fn1_t*)((char*)a0 + 44);
    if (f) f(a1);
    return 0;
}
