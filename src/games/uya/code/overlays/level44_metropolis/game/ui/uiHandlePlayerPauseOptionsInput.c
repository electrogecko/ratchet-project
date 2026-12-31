// shelf-compile-profile: g64_opt_stack_eeas_loop6_g64
// shelf-hoist-only: D_1D8430 D_1D8460

typedef struct {
    int label;
    unsigned char enabled;
    unsigned char reserved[3];
    void (*activate)(void);
    int unknown;
} Option;

extern int D_1D8430[4];
extern Option D_1D8460[3];
/* Retail checks the absolute table before calling through the GP-relative rows. */
typedef void (*Callback)(void);
extern Callback D_243CF8[][4];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void soundPlayGlobalDefinition_Metropolis(int id, int a, int b);
extern void uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(int group, int flag);
extern void uiSetPlayerActiveFlag_Metropolis(int group, int active);
extern void uiResetMenuHandleState_Metropolis(void *menu);
extern void *uiGetPlayerPauseRootMenuHandle_Metropolis(int group);
extern void uiQueueHandleInActiveGroupSlot_Metropolis(void *menu);
extern void *uiGetPlayerPauseOptionsMenuHandle_Metropolis(int group);

void uiHandlePlayerPauseOptionsInput_Metropolis(void *menu, unsigned pressed)
{
    if (pressed & 0x40) {
        int group = uiGetActiveGroupIndex_Metropolis();
        register int *selected __asm__("$17") = D_1D8430;
        register Option *rows __asm__("$18") = D_1D8460;

        __asm__ ("" : "+r"(rows));
        if (rows[selected[group]].enabled) {
            int second = uiGetActiveGroupIndex_Metropolis() * 4;
            Callback (*callbacks)[4];

            /* Scale the second group index before materializing the absolute table. */
            __asm__ ("" : "+r"(second));
            callbacks = D_243CF8;

            __asm__ ("" : "+r"(callbacks));
            if (callbacks[*(int *)((char *)selected + second)][0])
                rows[selected[uiGetActiveGroupIndex_Metropolis()]].activate();
            else
                goto disabled;
        } else {
disabled:
            soundPlayGlobalDefinition_Metropolis(5, 0, 0);
        }
    }

    if (pressed & 0x900) {
        uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(uiGetActiveGroupIndex_Metropolis(), 0);
        uiSetPlayerActiveFlag_Metropolis(uiGetActiveGroupIndex_Metropolis(), 0);
        uiResetMenuHandleState_Metropolis(menu);
    } else if (pressed & 0x10) {
        register int current __asm__("$2") = uiGetActiveGroupIndex_Metropolis();
        int group;
        register int first __asm__("$5") = 0;
        register int second __asm__("$6") = 0;
        register int sound __asm__("$4") = 4;

        /* Save the initial group in the sound call delay slot. */
        __asm__ ("" : "+r"(current), "+r"(first), "+r"(second), "+r"(sound));
        group = current;
        soundPlayGlobalDefinition_Metropolis(sound, first, second);
        uiQueueHandleInActiveGroupSlot_Metropolis(
            uiGetPlayerPauseRootMenuHandle_Metropolis(uiGetActiveGroupIndex_Metropolis()));
        uiResetMenuHandleState_Metropolis(uiGetPlayerPauseOptionsMenuHandle_Metropolis(group));
    }
}
