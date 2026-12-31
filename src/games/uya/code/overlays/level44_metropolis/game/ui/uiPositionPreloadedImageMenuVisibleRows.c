// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_image_menu.h"

extern int uiPreloadedImageMenuTextWidgetId_Metropolis(void *menu, int column, int row);
extern int uiPreloadedImageMenuScrollTickWidgetId_Metropolis(int unused, int tick);
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);

void uiPositionPreloadedImageMenuVisibleRows_Metropolis(PreloadedImageMenu *menu)
{
    int col, row;
    unsigned int tick;

    for (col = 0; col < menu->columns; col++) {
        float y = menu->y + menu->offset - menu->step;

        for (row = 0; row < menu->visible + 2; row++) {
            int id = uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, row);

            vaWidgetSetPosition_Metropolis(id, menu->x[col], y + menu->step * row - menu->scroll);
        }

        /* Tick indices are unsigned. The first subtraction wraps in retail. */
        if (col == 0) {
            for (tick = 0; tick < menu->tickCount; tick++) {
                int id = uiPreloadedImageMenuScrollTickWidgetId_Metropolis((int)menu, tick);

                vaWidgetSetPosition_Metropolis(id, menu->tickX, y + (tick - 1) * menu->step + menu->tickOffset);
            }
        }
    }
}
