// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern unsigned char *uiGetPreloadedImageMenuCellString_Metropolis(void *menu, int row, int column);
extern int uiPreloadedImageMenuTextWidgetId_Metropolis(void *menu, int row, int index);
extern void vaWidgetSetColor_Metropolis(int widget, unsigned color);

void uiColorPreloadedImageMenuCell_Metropolis(unsigned char *menu, int row, int index, int column)
{
    unsigned char *cell = uiGetPreloadedImageMenuCellString_Metropolis(menu, row, column);

    switch (*(int *)(cell + 0x20)) {
    case 0:
        vaWidgetSetColor_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, row, index),
                                    *(unsigned *)(menu + 0x8C));
        break;
    case 1:
        vaWidgetSetColor_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, row, index),
                                    *(unsigned *)(menu + 0x90));
        break;
    case 2:
        vaWidgetSetColor_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, row, index),
                                    *(unsigned *)(menu + 0x94));
        break;
    case 3:
        vaWidgetSetColor_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, row, index),
                                    *(unsigned *)(menu + 0x98));
        break;
    case 4:
        vaWidgetSetColor_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(menu, row, index),
                                    *(unsigned *)(menu + 0x90));
        break;
    }
}
