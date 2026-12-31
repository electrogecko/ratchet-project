// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D5A54 D_001D5C90 D_001D8360 D_001D8368 D_001D836C D_001D838C D_001D83CC D_001D83D0

extern int D_001D838C, D_001D836C, D_001D8368, D_001D83CC, D_001D83D0;
extern int D_001D5C90, D_001D8360;
extern int *D_001D5A54;
extern char D_003B7958[];
extern const char D_00243C68[];
extern volatile int D_00241520;
extern volatile unsigned char D_00242B2C;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern int **vaGetMissionDef_Metropolis(int group);
extern int uiPollPauseMenuReturnGate_Metropolis(void);
extern int uiGetPauseMenuReturnResult_Metropolis(void);
extern char *vaUiMsgStringFunc_Metropolis(int id);
extern int func_120048(char *dst, const char *format, ...);
extern int uiArmPauseMenuReturnGate_Metropolis(int mode, int a, int b, int text, int flags);
extern void uiSetPauseMenuReturnPadMasks_Metropolis(int yes, int no);
extern void uiRefreshPauseVisualPreview_Metropolis(void);
extern void uiResetPauseMenuReturnGate_Metropolis(void);
extern void renderAdjustGsDisplayOffset_Metropolis(int x, int y, int apply);
extern void uiSetPlayerGroupRecordState5_Metropolis(int group, int state);
extern int uiUpdatePlayerPauseVisualMenu_Metropolis(void);
extern int vaGetPreLoadedImageBufferSource_Metropolis(int index);
extern void uiUpdatePreloadedImageMenu_Metropolis(int source, int buttons);
extern int uiGetPreloadedImageMenuSelection_Metropolis(int source);
extern void uiHandlePlayerPauseVisualInput_Metropolis(int handle, int buttons);
extern void uiPatchPlayerPauseVisualOptionLabels_Metropolis(void);
extern void uiUpdatePauseVisualSliders_Metropolis(void);
extern int uiHasPendingPauseControlsReturn_Metropolis(void);
extern void uiClearPendingPauseControlsReturn_Metropolis(void);
extern void uiResetMenuHandleState_Metropolis(void *handle);
extern int uiGetPauseControlsReturnHandle_Metropolis(void);
extern void uiQueueHandleInActiveGroupSlot_Metropolis(int handle);

void uiUpdatePlayerPauseVisualMenuCore_Metropolis(int handle)
{
    int group = uiGetActiveGroupIndex_Metropolis();
    register int slot __asm__("$17") = 0;
    int input, x, y;
    register int bit __asm__("$2");
    register int buttons __asm__("$3");

    vaGetMissionDef_Metropolis(uiGetActiveGroupIndex_Metropolis())[2381][115] = 2;
    switch (group) {
    case 0: slot = 0; break;
    case 1: slot = 1; break;
    case 2: slot = 2; break;
    case 3: slot = 3; break;
    }
    switch (D_001D838C) {
    case 1:
        if (!uiPollPauseMenuReturnGate_Metropolis()) {
            switch (uiGetPauseMenuReturnResult_Metropolis()) {
            case 1:
                D_001D83D0 = D_001D8368;
                D_001D83CC = D_001D836C;
                func_120048(D_003B7958, D_00243C68, vaUiMsgStringFunc_Metropolis(1297), vaUiMsgStringFunc_Metropolis(1298), D_001D83D0, vaUiMsgStringFunc_Metropolis(1299));
                uiArmPauseMenuReturnGate_Metropolis(0, (int)vaUiMsgStringFunc_Metropolis(2275),
                    (int)vaUiMsgStringFunc_Metropolis(2271), (int)D_003B7958, 0);
                uiSetPauseMenuReturnPadMasks_Metropolis(32, 16);
                D_001D838C = 2;
                break;
            case 2:
                D_001D838C = 0;
                break;
            }
        }
        break;
    case 2:
        D_001D5C90 = !D_00241520;
        uiRefreshPauseVisualPreview_Metropolis();
        D_001D838C = 3;
        break;
    case 3:
        func_120048(D_003B7958, D_00243C68, vaUiMsgStringFunc_Metropolis(1297), vaUiMsgStringFunc_Metropolis(1298), D_001D83D0, vaUiMsgStringFunc_Metropolis(1299));
        if (!uiPollPauseMenuReturnGate_Metropolis()) {
            switch (uiGetPauseMenuReturnResult_Metropolis()) {
            case 1:
                D_001D838C = 0;
                break;
            case 2:
                D_001D838C = 4;
                break;
            }
        } else if (--D_001D83CC <= 0) {
            /* An expired preview follows the same rollback path as cancel. */
            if (--D_001D83D0 <= 0) {
                register int state __asm__("$3");
                uiResetPauseMenuReturnGate_Metropolis();
                state = 4;
                D_001D838C = state;
            }
            D_001D83CC = D_001D836C;
        }
        break;
    case 4:
        D_001D5C90 = !D_00241520;
        uiRefreshPauseVisualPreview_Metropolis();
        D_001D838C = 0;
        break;
    case 5:
        /* Retail samples the two axes separately. Left and up take priority. */
        if (!uiPollPauseMenuReturnGate_Metropolis()) {
            D_001D838C = 0;
        } else {
            register int *pad __asm__("$3") = D_001D5A54;
            register volatile int *second __asm__("$5") = pad;
            buttons = pad[113];
            x = -1;
            if (!(buttons & 0x8000)) {
                bit = buttons & 0x2000;
                x = bit != 0;
            }
            buttons = second[113];
            y = -1;
            if (!(buttons & 0x1000)) {
                bit = buttons & 0x4000;
                y = bit != 0;
            }
            renderAdjustGsDisplayOffset_Metropolis(x, y, 1);
        }
        break;
    case 0:
        uiSetPlayerGroupRecordState5_Metropolis(group, 10);
        input = uiUpdatePlayerPauseVisualMenu_Metropolis();
        uiUpdatePreloadedImageMenu_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(slot), input);
        D_001D8360 = uiGetPreloadedImageMenuSelection_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(slot));
        uiHandlePlayerPauseVisualInput_Metropolis(handle, input);
        uiPatchPlayerPauseVisualOptionLabels_Metropolis();
        uiUpdatePauseVisualSliders_Metropolis();
        break;
    }
    if (uiHasPendingPauseControlsReturn_Metropolis()) {
        uiClearPendingPauseControlsReturn_Metropolis();
        uiResetMenuHandleState_Metropolis((void *)handle);
        if (!D_00242B2C)
            uiQueueHandleInActiveGroupSlot_Metropolis(uiGetPauseControlsReturnHandle_Metropolis());
    }
}
