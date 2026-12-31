// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_image_menu.h"

extern int uiGetPreloadedImageMenuCellString_Metropolis(void *menu, int column, int row);
extern int soundPlayGlobalDefinition_Metropolis(int id, int arg, int owner);
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);
extern void uiApplyPausePulseColor_Metropolis(int widget);

void uiHandlePreloadedImageMenuNavigation_Metropolis(PreloadedImageMenu *menu, unsigned int pressed)
{
    float y = menu->y;
    float step = menu->step;

    /* The cell status at byte 32 is 4 for a row to skip. */
    if (pressed & 0x1000) {
        int next;
        int row = menu->firstRow + menu->selectedRow;

        if (row > 0) {
            next = row - 1;
            while (next > 0 &&
                   *(int *)(uiGetPreloadedImageMenuCellString_Metropolis(menu, 0, next) + 32) == 4)
                next--;
            if (*(int *)(uiGetPreloadedImageMenuCellString_Metropolis(menu, 0, next) + 32) != 4) {
                int distance = row - next;

                if (distance <= menu->selectedRow + 1) {
                    menu->selectedRow = next - menu->firstRow;
                } else {
                    int extra = distance - menu->selectedRow;
                    int start = menu->firstRow + 1;

                    menu->selectedRow = -1;
                    menu->firstRow = start - extra;
                }
            }
        }
        soundPlayGlobalDefinition_Metropolis(3, 0, 0);
        if (menu->selectedRow < 0) {
            menu->selectedRow = 0;
            if (menu->firstRow - 1 >= 0)
                menu->scrollDirection = 2;
        }
    } else if (pressed & 0x4000) {
        int next;
        int row = menu->firstRow + menu->selectedRow;

        if (row < menu->rows - 1) {
            next = row + 1;
            while (next < menu->rows - 1 &&
                   *(int *)(uiGetPreloadedImageMenuCellString_Metropolis(menu, 0, next) + 32) == 4)
                next++;
            if (*(int *)(uiGetPreloadedImageMenuCellString_Metropolis(menu, 0, next) + 32) != 4) {
                int distance = next - row;

                if (distance <= menu->visible - menu->selectedRow) {
                    menu->selectedRow = next - menu->firstRow;
                } else {
                    menu->selectedRow = menu->visible;
                    menu->firstRow = next - menu->visible;
                }
            }
        }
        soundPlayGlobalDefinition_Metropolis(3, 0, 0);
        if (menu->selectedRow > menu->visible - 1) {
            menu->selectedRow = menu->visible - 1;
            if (menu->firstRow + 1 <= menu->rows - menu->visible)
                menu->scrollDirection = 1;
        }
    }
    vaWidgetSetPosition_Metropolis(0x4F00AF, menu->tickX, y + menu->selectedRow * step - menu->scroll);
    uiApplyPausePulseColor_Metropolis(0x4F00AF);
}
