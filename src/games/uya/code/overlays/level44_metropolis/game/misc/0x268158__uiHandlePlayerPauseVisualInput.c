// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D8360 D_001D8390
struct PauseItemA { void (*fn)(int); int pad4; int pad8; };
struct PauseItemB { int pad0; void (*fn)(int); int pad8; };
extern int D_001D8360;
extern int D_00243C24;
extern int D_001D8390;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(int, int);
extern void uiSetPlayerActiveFlag_Metropolis(int, int);
extern void soundPlayGlobalDefinition_Metropolis(int, int, int);
extern void uiResetMenuHandleState_Metropolis(int);
extern int uiGetPlayerPauseOptionsMenuHandle_Metropolis(int);
extern void uiQueueHandleInActiveGroupSlot_Metropolis(int);

void uiHandlePlayerPauseVisualInput_Metropolis(int handle, int mask)
{
    if ((mask & 0xA040) != 0)
    {
        if (((struct PauseItemA *)&D_00243C24)[D_001D8360].fn != 0)
        {
            ((struct PauseItemB *)&D_001D8390)[D_001D8360].fn(mask);
        }
    }
    else if ((mask & 0x900) != 0)
    {
        uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(uiGetActiveGroupIndex_Metropolis(), 0);
        uiSetPlayerActiveFlag_Metropolis(uiGetActiveGroupIndex_Metropolis(), 0);
        soundPlayGlobalDefinition_Metropolis(4, 0, 0);
        uiResetMenuHandleState_Metropolis(handle);
    }
    else if ((mask & 0x10) != 0)
    {
        soundPlayGlobalDefinition_Metropolis(4, 0, 0);
        uiQueueHandleInActiveGroupSlot_Metropolis(uiGetPlayerPauseOptionsMenuHandle_Metropolis(uiGetActiveGroupIndex_Metropolis()));
        uiResetMenuHandleState_Metropolis(handle);
    }
}
