extern int uiGetMatchTimerHudHandle_Metropolis(int a0);
extern void uiResumePausedMenuHandle_Metropolis(int a0);
void uiResumeMatchTimerHud_Metropolis(void) {
    int v = uiGetMatchTimerHudHandle_Metropolis(0);
    uiResumePausedMenuHandle_Metropolis(v);
}
