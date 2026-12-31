// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_image_menu.h"

typedef struct {
    int capacity;
    char *cells;
    int flags, rows, visible, columns;
    float field24, y, step;
    float x[4], field52[4], field68[4];
} MenuConfig;

extern void uiBuildPreloadedImageMenuWidgets_Metropolis(PreloadedImageMenu *menu);
extern void memFill32_Metropolis(unsigned int *out, unsigned int value, int bytes);
extern int uiGetPreloadedImageMenuCellString_Metropolis(void *menu, int column, int row);
extern void func_004AC9F8(PreloadedImageMenu *menu, unsigned int normal, unsigned int disabled, unsigned int focus, unsigned int selected);

int uiConfigurePreloadedImageMenuSource_Metropolis(PreloadedImageMenu *menu, MenuConfig *config)
{
    int success = 1;
    int size, i, col, row;

    menu->field168 = 0;
    menu->field169 = 0;
    size = config->columns * 36 * config->rows;
    if (size >= config->capacity) {
        success = 0;
    } else {
        menu->firstRow = 0;
        menu->selectedRow = 0;
        menu->rows = config->rows;
        menu->visible = config->visible;
        menu->columns = config->columns;
        menu->flags = config->flags;
        menu->scrollDirection = 0;
        for (i = 0; i < 4; i++) {
            menu->x[i] = config->x[i];
            menu->field48[i] = config->field68[i];
            menu->field64[i] = config->field52[i];
        }
        menu->y = config->y;
        menu->step = config->step;
        menu->field172 = config->field24;
        menu->cells = config->cells;
        uiBuildPreloadedImageMenuWidgets_Metropolis(menu);
        menu->active = 1;
    }

    /* Failure still clears the old buffer using the requested byte count. */
    memFill32_Metropolis((unsigned int *)menu->cells, 0, size);
    for (col = 0; col < menu->columns; col++) {
        for (row = 0; row < menu->rows; row++) {
            char *cell = (char *)uiGetPreloadedImageMenuCellString_Metropolis(menu, col, row);

            *(int *)(cell + 32) = 0;
        }
    }

    func_004AC9F8(menu, 0x8066CCFF, 0x80808080, 0x666690CC, 0x80FFFFFF);
    menu->offset = 0.0f;
    return success;
}
