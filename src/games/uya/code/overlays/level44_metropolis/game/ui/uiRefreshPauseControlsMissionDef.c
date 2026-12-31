// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001D856C

typedef struct {
    unsigned char bytes[1472];
} Input;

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

extern Input D_225900[];
extern int D_001D856C;
extern int D_248F10[4];
extern Controls D_1A5990;
extern Setting D_3B7C98[][4];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *vaGetMissionDef_Metropolis(int group);

void uiRefreshPauseControlsMissionDef_Metropolis(void)
{
    int group, sensitivity;
    unsigned char *player;

    D_001D856C = 0;
    group = uiGetActiveGroupIndex_Metropolis();
    player = vaGetMissionDef_Metropolis(group);

    D_001D856C = *(Input **)(player + 0x2534) - D_225900;
    D_3B7C98[1][group].value = D_1A5990.first[D_248F10[group]][group];
    D_3B7C98[2][group].value = D_1A5990.second[D_248F10[group]][group];
    sensitivity = D_1A5990.sensitivity[D_248F10[group]][group];
    if (sensitivity < 50)
        D_3B7C98[3][group].value = 0;
    else if (sensitivity < 88)
        D_3B7C98[3][group].value = 1;
    else
        D_3B7C98[3][group].value = 2;
    D_3B7C98[4][group].value = D_1A5990.option[D_001D856C];
    D_3B7C98[5][group].value = D_1A5990.last;
}
