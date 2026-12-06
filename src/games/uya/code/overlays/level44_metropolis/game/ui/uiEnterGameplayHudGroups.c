/* shelf-compile-profile: opt_stack_nosplit */
typedef signed int s32;

s32 uiClearMenuHandleState_Metropolis(s32);
s32 uiGetMatchTimerHudHandle_Metropolis(s32);
s32 uiGetPlayerPercentHudHandle_Metropolis(s32);
s32 uiGetPlayerRosterHudHandle_Metropolis(s32);
s32 uiGetPlayerScoreStatusHudHandle_Metropolis(s32);
s32 uiGetPlayerStatusHudHandle_Metropolis(s32);
s32 uiGetRadarHudHandle_Metropolis(s32);
s32 uiGetRadarInsetHudHandle_Metropolis(s32);
s32 uiGetTeamStatusHudHandle_Metropolis(s32);
s32 uiQueueHandleInActiveGroup_Metropolis(s32);
s32 uiSelectActiveGroup_Metropolis(s32);
s32 uiSetPlayerActiveFlag_Metropolis(s32, s32);
extern s32 *D_002412A0;

void uiEnterGameplayHudGroups_Metropolis(void) {
    s32 grp = (*D_002412A0 < 2) ? 0 : 4;
    s32 i;
    uiClearMenuHandleState_Metropolis(uiGetTeamStatusHudHandle_Metropolis(0));
    uiClearMenuHandleState_Metropolis(uiGetMatchTimerHudHandle_Metropolis(0));
    uiSelectActiveGroup_Metropolis(grp);
    uiQueueHandleInActiveGroup_Metropolis(uiGetTeamStatusHudHandle_Metropolis(0));
    uiQueueHandleInActiveGroup_Metropolis(uiGetMatchTimerHudHandle_Metropolis(0));
    uiQueueHandleInActiveGroup_Metropolis(uiGetRadarInsetHudHandle_Metropolis(0));
    for (i = 0; i < *D_002412A0; i++) {
        uiClearMenuHandleState_Metropolis(uiGetPlayerPercentHudHandle_Metropolis(i));
        uiClearMenuHandleState_Metropolis(uiGetPlayerStatusHudHandle_Metropolis(i));
        uiClearMenuHandleState_Metropolis(uiGetPlayerScoreStatusHudHandle_Metropolis(i));
        uiClearMenuHandleState_Metropolis(uiGetRadarHudHandle_Metropolis(i));
        uiClearMenuHandleState_Metropolis(uiGetPlayerRosterHudHandle_Metropolis(i));
        uiSetPlayerActiveFlag_Metropolis(i, 0);
        uiSelectActiveGroup_Metropolis(i);
        uiQueueHandleInActiveGroup_Metropolis(uiGetPlayerPercentHudHandle_Metropolis(i));
        uiQueueHandleInActiveGroup_Metropolis(uiGetPlayerStatusHudHandle_Metropolis(i));
        uiQueueHandleInActiveGroup_Metropolis(uiGetPlayerScoreStatusHudHandle_Metropolis(i));
        uiQueueHandleInActiveGroup_Metropolis(uiGetRadarHudHandle_Metropolis(i));
        uiQueueHandleInActiveGroup_Metropolis(uiGetPlayerRosterHudHandle_Metropolis(i));
    }
    uiSelectActiveGroup_Metropolis(0);
}
