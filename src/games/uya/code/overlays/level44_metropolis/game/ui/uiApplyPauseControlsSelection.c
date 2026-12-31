// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001D856C

typedef struct {
    unsigned char pad[20];
    int first[3][4];
    int second[3][4];
    int sensitivity[3][4];
    unsigned char rest[10];
    unsigned char option[8];
    unsigned char last;
} Controls;

typedef struct {
    int value;
    int min, max;
} Setting;

extern int D_001D856C;
extern int D_248F10[4];
extern Controls D_1A5990;
extern Setting D_3B7C98[][4];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *vaGetMissionDef_Metropolis(int group);

extern int D_1A5A50[][8], D_1A5AB0[][8], D_1A5B10[][8];
extern void uiRefreshPauseControlsMissionDef_Metropolis(void);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int index);
extern int uiGetPreloadedImageMenuSelection_Metropolis(int *image);
extern int soundPlayGlobalDefinition_Metropolis(int id, int a, int b);

void uiApplyPauseControlsSelection_Metropolis(void)
{
    int index = 0;
    int group, selection, slot;
    unsigned char *player;

    int active = uiGetActiveGroupIndex_Metropolis();

    /* Preserve the explicit zero case independently of the default index. */
    __asm__ ("" : "+r"(index) : "r"(active));
    switch (active) {
    case 0: index = 0; break;
    case 1: index = 1; break;
    case 2: index = 2; break;
    case 3: index = 3; break;
    }
    group = uiGetActiveGroupIndex_Metropolis();
    selection = uiGetPreloadedImageMenuSelection_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(index));
    soundPlayGlobalDefinition_Metropolis(3, 0, 0);
    if (selection != 3) {
        D_3B7C98[selection][group].value++;
        if (D_3B7C98[selection][group].value > D_3B7C98[selection][group].max)
            D_3B7C98[selection][group].value = D_3B7C98[selection][group].min;
    }

    /* Display order differs from the stored profile order. */
    switch (D_3B7C98[0][group].value) {
    case 0: D_248F10[group] = 0; break;
    case 1: D_248F10[group] = 2; break;
    case 2: D_248F10[group] = 1; break;
    }

    if (!selection)
        uiRefreshPauseControlsMissionDef_Metropolis();
    D_1A5990.first[D_248F10[group]][group] = D_3B7C98[1][group].value;
    D_1A5990.second[D_248F10[group]][group] = D_3B7C98[2][group].value;
    D_1A5990.option[D_001D856C] = D_3B7C98[4][group].value;
    D_1A5990.last = D_3B7C98[5][group].value;
    player = vaGetMissionDef_Metropolis(group);
    slot = *(int *)(player + 0x2544);
    D_1A5A50[D_248F10[group]][slot] = D_1A5990.first[D_248F10[group]][group];
    D_1A5AB0[D_248F10[group]][slot] = D_1A5990.second[D_248F10[group]][group];
    D_1A5B10[D_248F10[group]][slot] = D_1A5990.sensitivity[D_248F10[group]][group];
}
