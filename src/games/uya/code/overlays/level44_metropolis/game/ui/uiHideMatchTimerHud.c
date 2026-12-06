/* shelf-compile-profile: opt_stack_nosplit */
extern int* D_002412A0;
void uiSelectActiveGroup_Metropolis(int);
int uiGetMatchTimerHudHandle_Metropolis(int);
int uiGetMenuHandleState_Metropolis(int);
void vaWidgetSetFrameContainerFlags_Metropolis(int, int, int);
void uiPauseMenuHandle_Metropolis(int);
void uiHideMatchTimerHud_Metropolis(void) {
    uiSelectActiveGroup_Metropolis((*D_002412A0 < 2) ? 0 : 4);
    if (uiGetMenuHandleState_Metropolis(uiGetMatchTimerHudHandle_Metropolis(0)) == 1) {
        vaWidgetSetFrameContainerFlags_Metropolis(0x40000, 1, 0);
        uiPauseMenuHandle_Metropolis(uiGetMatchTimerHudHandle_Metropolis(0));
    }
}
