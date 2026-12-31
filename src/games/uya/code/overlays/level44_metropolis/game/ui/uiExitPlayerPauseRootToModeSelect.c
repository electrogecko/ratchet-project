// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D7204

extern int *D_002412A0;
extern int D_1A5E50[];
extern int D_002415C0;
extern int D_001D7204;
extern unsigned char *vaGetMissionDef_Metropolis(int group);
extern void playerSoundSilencePatternGroup_Metropolis(int mode, void *pad);
extern void padPollControllerAndUpdate_Metropolis(void *pad);
extern void playerSoundClearQueuedPatternGroup_Metropolis(void *pad);
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void uiSetPlayerGroupRecordState5_Metropolis(int group, int value);
extern void uiSetPlayerActiveFlag_Metropolis(int group, int active);
extern void *uiGetPlayerPauseRootMenuHandle_Metropolis(int group);
extern void uiResetMenuHandleState_Metropolis(void *menu);
extern void levelRequestBlockingReload_Metropolis(int level, int mode);

void uiExitPlayerPauseRootToModeSelect_Metropolis(void)
{
    int i;

    for (i = 0; i < *D_002412A0; i++) {
        unsigned char *player = vaGetMissionDef_Metropolis(i);
        unsigned char **pad = (unsigned char **)(player + 0x2534);

        playerSoundSilencePatternGroup_Metropolis(0, *pad);
        (*pad)[0x188] = 0;
        (*pad)[0x189] = 0;
        padPollControllerAndUpdate_Metropolis(*pad);
        playerSoundClearQueuedPatternGroup_Metropolis(*pad);
    }

    uiSetPlayerGroupRecordState5_Metropolis(uiGetActiveGroupIndex_Metropolis(), 10);
    uiSetPlayerActiveFlag_Metropolis(uiGetActiveGroupIndex_Metropolis(), 0);
    uiResetMenuHandleState_Metropolis(
        uiGetPlayerPauseRootMenuHandle_Metropolis(uiGetActiveGroupIndex_Metropolis()));

    if (D_1A5E50[0x174 / 4])
        D_002415C0 = 5;
    else if (D_1A5E50[0x78 / 4] == -1)
        D_002415C0 = 9;
    else
        D_002415C0 = 6;
    D_001D7204 = 0;
    levelRequestBlockingReload_Metropolis(39, 1);
}
