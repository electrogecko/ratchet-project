// shelf-compile-profile: g16_opt_stack_eeas_loop6_g16
// shelf-hoist-only: D_1DD518 D_001DD528 D_001D841C D_001D8418 D_001D8358 D_1D8420

typedef struct { int timer[4]; } Timers;

extern Timers D_1DD518;
extern int D_001DD528;
extern int D_001D841C;
extern int D_001D8418;
extern unsigned D_001D8358;
extern unsigned D_1D8420[4];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern unsigned char *vaGetMissionDef_Metropolis(int group);

unsigned uiUpdatePlayerPauseVisualMenu_Metropolis(void)
{
    int group;
    unsigned char *player;
    unsigned held;
    unsigned pressed;
    unsigned char *input;

    if (!D_001DD528) {
        D_1DD518 = (Timers){{D_001D841C, D_001D841C, D_001D841C, D_001D841C}};
        D_001DD528 = 1;
    }

    group = uiGetActiveGroupIndex_Metropolis();
    player = vaGetMissionDef_Metropolis(group);
    input = *(unsigned char **)(player + 0x2534);
    held = *(unsigned *)(input + 0x1C0);
    pressed = *(unsigned *)(input + 0x1C4);

    /* Repeat held input when the decremented group timer is 0 or 255. */
    if (held && held == D_1D8420[group]) {
        if (--D_1DD518.timer[group] == 0 || D_1DD518.timer[group] == 255) {
            D_1DD518.timer[group] = D_001D8418;
            pressed = *(unsigned *)(*(unsigned char **)(player + 0x2534) + 0x1C0) & D_001D8358;
        }
    } else {
        D_1DD518.timer[group] = D_001D841C;
    }
    D_1D8420[group] = *(unsigned *)(*(unsigned char **)(player + 0x2534) + 0x1C0);
    return pressed;
}
