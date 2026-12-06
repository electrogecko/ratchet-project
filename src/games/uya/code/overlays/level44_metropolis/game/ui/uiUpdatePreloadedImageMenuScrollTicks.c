/* shelf-compile-profile: opt_stack */

/* UI Subsystem: Preloaded Image Menu Scroll Ticks Update
 *
 * Calculates horizontal scroll scaling for menu ticks based on menu scroll deltas:
 *   scaleX = max(menu->+0x60 - menu->+0xA0, 0.0f)
 * Iterates through (menu->+0x10 + 2) visible tick widgets, applying scale (scaleX, menu->+0xA4)
 * and updating widget visibility from menu->+0x74.
 */

int uiPreloadedImageMenuScrollTickWidgetId_Metropolis(void *menu, int index);
void vaWidgetSetScale_Metropolis(int widgetId, float scaleX, float scaleY);
int vaWidgetSetVisible_Metropolis(int widgetId, int visible);

void uiUpdatePreloadedImageMenuScrollTicks_Metropolis(void *menu)
{
    float scaleX = *(float *)((char *)menu + 0x60) - *(float *)((char *)menu + 0xA0);
    int i;

    if (scaleX < 0.0f) {
        scaleX = 0.0f;
    }

    for (i = 0; i < *(int *)((char *)menu + 0x10) + 2; i++) {
        int id = uiPreloadedImageMenuScrollTickWidgetId_Metropolis(menu, i);
        vaWidgetSetScale_Metropolis(id, scaleX, *(float *)((char *)menu + 0xA4));
        id = uiPreloadedImageMenuScrollTickWidgetId_Metropolis(menu, i);
        vaWidgetSetVisible_Metropolis(id, *(unsigned char *)((char *)menu + 0x74));
    }
}
