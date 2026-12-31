// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct CamEntry { char pad[0x1C]; char *state; };
extern struct CamEntry *g_cameraTargetModeTable;
extern int g_gfxFrameConfiguration_Metropolis;
extern int D_002412A8;
extern int modeIsCurrentOrPendingLevelStreamFade_Metropolis(void);
extern int cameraTargetModeHasAdvanceTrigger_Metropolis(char *);
extern void cameraAdvanceTargetModeState_Metropolis(char *);

int cameraUpdateTargetModeAdvanceGate_Metropolis(char *cam)
{
    char *st = g_cameraTargetModeTable[*(short *)(cam + 0x84)].state;
    if (*(short *)(st + 0x26) != 0)
    {
        if (g_gfxFrameConfiguration_Metropolis == 0x1C && modeIsCurrentOrPendingLevelStreamFade_Metropolis() != 0)
        {
            *(short *)(st + 0x26) = 0;
        }
        return 0;
    }
    if (D_002412A8 != 0)
    {
        if (cameraTargetModeHasAdvanceTrigger_Metropolis(cam) != 0)
        {
            *(short *)(st + 0x26) = 0;
            *(int *)(st + 0x20) = 0;
            return 0;
        }
    }
    if (g_gfxFrameConfiguration_Metropolis == 0x1C && modeIsCurrentOrPendingLevelStreamFade_Metropolis() != 0)
    {
        return 0;
    }
    cameraAdvanceTargetModeState_Metropolis(cam);
    return 0;
}
