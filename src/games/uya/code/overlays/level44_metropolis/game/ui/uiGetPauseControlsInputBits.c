// shelf-compile-profile: g16_opt_stack_eeas_loop6_g16
// shelf-hoist-only: D_1DD658 D_001DD668 D_001D8644 D_001D8640 D_001D8568 D_1D8648

typedef struct { int timer[4]; } Timers;

extern Timers D_1DD658;
extern int D_001DD668;
extern int D_001D8644;
extern int D_001D8640;
extern unsigned D_001D8568;
extern unsigned D_1D8648[4];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern unsigned char *vaGetMissionDef_Metropolis(int group);

unsigned uiGetPauseControlsInputBits_Metropolis(void)
{
    int group;
    unsigned char *player;
    unsigned held;
    unsigned pressed;
    unsigned char *input;

    if (!D_001DD668) {
        D_1DD658 = (Timers){{D_001D8644, D_001D8644, D_001D8644, D_001D8644}};
        D_001DD668 = 1;
    }

    group = uiGetActiveGroupIndex_Metropolis();
    player = vaGetMissionDef_Metropolis(group);
    input = *(unsigned char **)(player + 0x2534);
    held = *(unsigned *)(input + 0x1C0);
    pressed = *(unsigned *)(input + 0x1C4);

    /* Repeat held input when the decremented group timer is 0 or 255. */
    if (held && held == D_1D8648[group]) {
        if (--D_1DD658.timer[group] == 0 || D_1DD658.timer[group] == 255) {
            D_1DD658.timer[group] = D_001D8640;
            pressed = *(unsigned *)(*(unsigned char **)(player + 0x2534) + 0x1C0) & D_001D8568;
        }
    } else {
        D_1DD658.timer[group] = D_001D8644;
    }
    D_1D8648[group] = *(unsigned *)(*(unsigned char **)(player + 0x2534) + 0x1C0);
    return pressed;
}
