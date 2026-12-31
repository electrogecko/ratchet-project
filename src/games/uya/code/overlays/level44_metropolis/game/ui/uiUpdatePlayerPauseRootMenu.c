// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_1D8300 D_1D82F0 D_1D8310

typedef struct {
    int widget;
    int message;
    unsigned char enabled, confirm;
    unsigned short pad;
    void (*activate)(void);
} PauseChoice;

typedef struct {
    unsigned char pad[452];
    int pressed;
    int unused;
    int mode;
} Input;

extern int uiGetActiveGroupIndex_Metropolis(void);
extern void uiSetPlayerGroupRecordState5_Metropolis(void *ignored, int payload);
extern void *vaGetMissionDef_Metropolis(int group);
extern void uiResetMenuHandleState_Metropolis(void *menu);
extern int soundPlayGlobalDefinition_Metropolis(int id, int arg, int owner);
extern void uiShowPlayerPauseConfirmChoices_Metropolis(void);
extern void uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(int group, int flag);
extern void uiSetPlayerActiveFlag_Metropolis(int group, int active);
extern void uiShowPlayerPauseMainChoices_Metropolis(void);
extern void uiExitPlayerPauseRootToModeSelect_Metropolis(void);
extern void uiApplyPlayerPauseHighlightLayout_Metropolis(void);
extern int vaWidgetSetColor_Metropolis(int id, int color);
extern int *D_002412A0;
extern int D_1D8300[4], D_1D82F0[4];
extern unsigned char D_1D8310[4];
extern PauseChoice D_3B78F8[];

void uiUpdatePlayerPauseRootMenu_Metropolis(void *menu)
{
    int group = uiGetActiveGroupIndex_Metropolis();
    unsigned char *player;
    int pressed, i;

    if (group >= *D_002412A0)
        return;
    uiSetPlayerGroupRecordState5_Metropolis((void *)group, 10);
    if (D_1D8300[group] > 0) {
        D_1D8300[group]--;
        return;
    }

    player = vaGetMissionDef_Metropolis(group);
    (*(Input **)(player + 9524))->mode = 2;
    pressed = (*(Input **)(player + 9524))->pressed;
    if (!D_1D8310[group]) {
        /* Both navigation loops assume at least one enabled row. */
        if (pressed & 0x4000) {
            int found = 0;

            do {
                if (++D_1D82F0[group] >= 6)
                    D_1D82F0[group] = 0;
                if (D_3B78F8[D_1D82F0[group]].enabled)
                    found = 1;
            } while (!found);
            soundPlayGlobalDefinition_Metropolis(3, 0, 0);
        } else if (pressed & 0x1000) {
            int found = 0;

            do {
                if (--D_1D82F0[group] < 0)
                    D_1D82F0[group] = 5;
                if (D_3B78F8[D_1D82F0[group]].enabled)
                    found = 1;
            } while (!found);
            soundPlayGlobalDefinition_Metropolis(3, 0, 0);
        } else if (pressed & 0x40) {
            if (D_3B78F8[D_1D82F0[group]].enabled && D_3B78F8[D_1D82F0[group]].activate) {
                D_3B78F8[D_1D82F0[group]].activate();
                uiResetMenuHandleState_Metropolis(menu);
                soundPlayGlobalDefinition_Metropolis(4, 0, 0);
            } else if (D_3B78F8[D_1D82F0[group]].confirm) {
                uiShowPlayerPauseConfirmChoices_Metropolis();
            }
        } else if (pressed & 0x910) {
            uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(group, 0);
            uiSetPlayerActiveFlag_Metropolis(group, 0);
            uiResetMenuHandleState_Metropolis(menu);
        }
    } else if (pressed & 0x10) {
        uiShowPlayerPauseMainChoices_Metropolis();
    } else if (pressed & 0x20) {
        uiExitPlayerPauseRootToModeSelect_Metropolis();
    }

    uiApplyPlayerPauseHighlightLayout_Metropolis();
    for (i = 0; i < 6; i++) {
        /* The confirmation widgets have their own color handling. */
        if ((unsigned)(D_3B78F8[i].widget - 0xD0013) < 3)
            continue;
        if (D_3B78F8[i].enabled) {
            vaWidgetSetColor_Metropolis(D_3B78F8[i].widget, 0x8066CCFF);
            if (i == D_1D82F0[group])
                vaWidgetSetColor_Metropolis(D_3B78F8[i].widget, 0x66D6EEFA);
        } else {
            vaWidgetSetColor_Metropolis(D_3B78F8[i].widget, 0x80808080);
        }
    }
}
