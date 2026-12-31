// shelf-compile-profile: g16_opt_stack_nofollow_ps2eeas_g0

typedef struct {
    unsigned char reserved[0x74];
    int sensitivity[3][4];
} Controls;

extern Controls D_1A5990;
extern int D_248F10[4];
extern int D_1A5B10[][8];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *vaGetMissionDef_Metropolis(int group);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int index);
extern int uiGetPreloadedImageMenuSelection_Metropolis(int *image);
extern int soundPlayGlobalDefinition_Metropolis(int id, int a, int b);

void uiAdjustPauseControlsSensitivity_Metropolis(unsigned pressed)
{
    int index = 0;
    int group;
    unsigned char *player;
    int slot;

    switch (uiGetActiveGroupIndex_Metropolis()) {
    case 0: index = 0; break;
    case 1: index = 1; break;
    case 2: index = 2; break;
    case 3: index = 3; break;
    }

    /* The group is queried again for the control settings. */
    group = uiGetActiveGroupIndex_Metropolis();
    if (uiGetPreloadedImageMenuSelection_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(index)) != 3)
        return;

    if (pressed & 0x8000) {
        int next = D_1A5990.sensitivity[D_248F10[group]][group] - 2;
        D_1A5990.sensitivity[D_248F10[group]][group] = next < 0 ? 0 : next;
        soundPlayGlobalDefinition_Metropolis(3, 0, 0);
    } else if (pressed & 0x2000) {
        int next = D_1A5990.sensitivity[D_248F10[group]][group] + 2;
        D_1A5990.sensitivity[D_248F10[group]][group] = next > 100 ? 100 : next;
        soundPlayGlobalDefinition_Metropolis(3, 0, 0);
    }

    /* Refresh the player slot even when no adjustment was requested. */
    player = vaGetMissionDef_Metropolis(group);
    slot = *(int *)(player + 0x2544);
    D_1A5B10[D_248F10[group]][slot] = D_1A5990.sensitivity[D_248F10[group]][group];
}
