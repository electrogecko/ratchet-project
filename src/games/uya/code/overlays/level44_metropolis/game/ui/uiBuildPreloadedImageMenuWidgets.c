// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_image_menu.h"

extern int uiDestroyPreloadedImageMenuWidgets_Metropolis(void *menu);
extern void vaCreateWidgetFrameContainer_Metropolis(void *id);
extern int vaWidgetSetScale_Metropolis(int id, float x, float y);
extern void vaFrameContainerSetPrimaryLocalFlag_Metropolis(void *id, int value);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int mask, int value);
extern int vaAddFrameToContainer_Metropolis(int frame, int child);
extern int uiPreloadedImageMenuRowContainerId_Metropolis(int unused, int column);
extern int uiPreloadedImageMenuTextWidgetId_Metropolis(void *source, int column, int row);
extern int uiGetPreloadedImageMenuCellString_Metropolis(void *menu, int column, int row);
extern int vaCreateWidgetText_Metropolis(int id, const char *text, int color, float x, float y, float w, float h);
extern int vaWidgetSetLocalFlag40_Metropolis(int id, int value);
extern int vaCreateWidgetRectangle_Metropolis(int id, int color, int image, float x, float y, float w, float h);
extern int vaSetLayerInActiveGroup_Metropolis(int layer, int frame);

void uiBuildPreloadedImageMenuWidgets_Metropolis(PreloadedImageMenu *menu)
{
    int col, row;

    uiDestroyPreloadedImageMenuWidgets_Metropolis(menu);
    vaCreateWidgetFrameContainer_Metropolis((void *)0x4F00A8);
    vaWidgetSetScale_Metropolis(0x4F00A8, 0.5f, 0.5f);
    vaFrameContainerSetPrimaryLocalFlag_Metropolis((void *)0x4F00A8, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x4F00A8, 0x2000, 1);
    vaCreateWidgetFrameContainer_Metropolis((void *)0x4F00AE);
    vaAddFrameToContainer_Metropolis(0x4F00A8, 0x4F00AE);
    vaWidgetSetFrameContainerFlags_Metropolis(0x4F00AE, 0x2000, 1);

    for (col = 0; col < menu->columns; col++) {
        vaCreateWidgetFrameContainer_Metropolis((void *)uiPreloadedImageMenuRowContainerId_Metropolis((int)menu, col));
        vaAddFrameToContainer_Metropolis(0x4F00A8, uiPreloadedImageMenuRowContainerId_Metropolis((int)menu, col));
        for (row = 0; row < menu->visible + 2; row++) {
            vaCreateWidgetText_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, row),
                (char *)uiGetPreloadedImageMenuCellString_Metropolis(menu, col, row),
                0x8066CCFF, menu->x[col], menu->y + row * menu->step, menu->field172, menu->field172);
            vaWidgetSetFrameContainerFlags_Metropolis(
                uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, row), 0x2000, 1);
            vaWidgetSetLocalFlag40_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, row), 1);
            vaAddFrameToContainer_Metropolis(uiPreloadedImageMenuRowContainerId_Metropolis((int)menu, col),
                uiPreloadedImageMenuTextWidgetId_Metropolis(menu, col, row));
        }
    }

    menu->tickCount = 0;
    vaCreateWidgetRectangle_Metropolis(0x4F00AF, 0x706EC8FF, 0, 0.5f, 0.5f, 1.0f, 0.1f);
    vaAddFrameToContainer_Metropolis(0x4F00AE, 0x4F00AF);
    vaWidgetSetFrameContainerFlags_Metropolis(0x4F00AF, 0x2000, 1);
    vaSetLayerInActiveGroup_Metropolis(menu->flags, 0x4F00A8);
}
