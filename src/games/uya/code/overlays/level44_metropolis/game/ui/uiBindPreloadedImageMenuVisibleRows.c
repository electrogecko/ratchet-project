// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_image_menu.h"

extern void uiClampPreloadedImageMenuBaseRow_Metropolis(void *menu);
extern int uiPreloadedImageMenuTextWidgetId_Metropolis(void *source, int column, int row);
extern int uiGetPreloadedImageMenuCellString_Metropolis(void *menu, int column, int row);
extern int vaWidgetSetText_Metropolis(int id, const char *text);
extern void uiColorPreloadedImageMenuCell_Metropolis(unsigned char *menu, int column, int slot, int row);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int mask, int value);

void uiBindPreloadedImageMenuVisibleRows_Metropolis(PreloadedImageMenu *menu)
{
    int col;

    uiClampPreloadedImageMenuBaseRow_Metropolis(menu);
    for (col = 0; col < menu->columns; col++) {
        int row = menu->firstRow;
        int count = menu->visible;
        int prev = row - 1;
        int slot;

        /* Slots above and below the visible range support scrolling. */
        if (prev < 0)
            prev = 0;
        vaWidgetSetText_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, 0),
            (char *)uiGetPreloadedImageMenuCellString_Metropolis(menu, col, prev));
        uiColorPreloadedImageMenuCell_Metropolis((unsigned char *)menu, col, 0, prev);
        if (row != 0)
            vaWidgetSetFrameContainerFlags_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, 0), 1, 1);
        else
            vaWidgetSetFrameContainerFlags_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, 0), 1, 0);

        slot = 1;
        while (count > 0) {
            if (row >= 0 && row < menu->rows) {
                vaWidgetSetFrameContainerFlags_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, slot), 1, 1);
                vaWidgetSetText_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, slot),
                    (char *)uiGetPreloadedImageMenuCellString_Metropolis(menu, col, row));
                uiColorPreloadedImageMenuCell_Metropolis((unsigned char *)menu, col, slot, row);
            } else {
                vaWidgetSetFrameContainerFlags_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, slot), 1, 0);
            }
            slot++;
            row++;
            count--;
        }

        if (row != menu->rows) {
            vaWidgetSetFrameContainerFlags_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, slot), 1, 1);
            /* Retail backs up just one row even for a larger overshoot. */
            if (row >= menu->rows)
                row--;
            vaWidgetSetText_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, slot),
                (char *)uiGetPreloadedImageMenuCellString_Metropolis(menu, col, row));
            uiColorPreloadedImageMenuCell_Metropolis((unsigned char *)menu, col, slot, row);
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, slot), 1, 0);
        }
    }
}
