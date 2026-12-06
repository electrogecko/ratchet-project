/* shelf-compile-profile: opt_stack */
extern int uiWidgetHasPackedFlag_Metropolis(void *widget, int flag);

int uiWidgetDispatchMeasure_Metropolis(void *arg0, int arg1) {
    if (uiWidgetHasPackedFlag_Metropolis(arg0, 1) != 0) {
        return (*(int (**)(void *, int))(*(unsigned char **)((unsigned char *)arg0 + 8) + 0x14))(arg0, arg1);
    }
    return 0;
}
