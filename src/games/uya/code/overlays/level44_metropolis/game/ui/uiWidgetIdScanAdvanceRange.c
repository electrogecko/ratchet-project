/* shelf-compile-profile: opt_stack */

/* UI Subsystem: Widget ID Scanner Range Advancement
 *
 * Iterates across widget ID ranges invoking the visitor callback.
 */

typedef int (*UiWidgetScanCallback)(int context, unsigned int widgetId);

int uiWidgetIdScanAdvanceRange_Metropolis(void *iterator)
{
    unsigned char *it = (unsigned char *)iterator;
    unsigned int widgetId = *(unsigned int *)(it + 0x08);
    int any = 0;

    while (widgetId <= *(unsigned int *)(it + 0x04)) {
        UiWidgetScanCallback callback = *(UiWidgetScanCallback *)(it + 0x10);
        any |= callback(*(int *)(it + 0x0c), widgetId) != 0;
        widgetId++;
    }
    return any;
}
