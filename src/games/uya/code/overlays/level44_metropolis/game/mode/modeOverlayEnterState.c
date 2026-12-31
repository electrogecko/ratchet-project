// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D718C

typedef struct {
    int pad[16], state, spare[4], param, timer, values[4], flags[4];
    short age, special;
    int saved, reserved, active;
} Mode;

extern Mode D_0025B700;
extern int D_001D718C, D_001A46DC[], D_002412A8;
extern int vaModePeekStackedMode_Metropolis(void);
extern void func_193F10(int);
extern int modeOverlayIsState7_Metropolis(void);
extern void trackResetFadeScalars_Metropolis(int);
extern void soundPlayGlobalDefinition_Metropolis(int, int, int);

void modeOverlayEnterState_Metropolis(int state, int param)
{
    int i;
    Mode *mode;
    register int active __asm__("$4");

    D_001D718C = state;
    if (state == 5)
        D_0025B700.saved = D_001A46DC[0];
    else
        D_0025B700.saved = 0;

    mode = &D_0025B700;
    mode->param = param;
    mode->special = state == 12;
    mode->state = state;
    mode->age = 0;
    mode->timer = 0;

    if (vaModePeekStackedMode_Metropolis() == 3 || vaModePeekStackedMode_Metropolis() == 18)
        active = 0;
    else
        active = 1;
    mode->active = active;

    if (D_002412A8 != 3) {
        func_193F10(77);
        if (!modeOverlayIsState7_Metropolis() && state != 12)
            trackResetFadeScalars_Metropolis(0);
    }

    for (i = 0; i < 4; i++) {
        D_0025B700.values[i] = 0;
        D_0025B700.flags[i] = 0;
    }

    if (state == 10)
        soundPlayGlobalDefinition_Metropolis(18, 0, 0);
}
