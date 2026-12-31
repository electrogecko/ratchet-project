extern int D_1A5990[];
extern int D_001D6330;
extern int D_001D6334;
extern unsigned int D_00248048;
extern int D_002412A8;
extern signed char D_002591E1[];
extern void padUpdateAllControllers_Metropolis(void);
extern void modeUpdateGameplay_Metropolis(void);
extern void modeUpdateLevelStreamFade_Metropolis(void);
extern void playerSoundUpdateAllPatternOutputs_Metropolis(void);
extern void func_139E08(int);

void frameStepRenderNormalMode_Metropolis(void)
{
    int timer = *(volatile int *)0x10000800;
    int limit = D_1A5990[0] ? 11520 : 9600;

    if (D_001D6330 == 0) {
        if (timer > limit) {
            D_001D6334 = 0;
            D_001D6330 = 1;
        }
    } else if (D_001D6330 == 1) {
        if (D_001D6334 >= 2) {
            D_001D6334 = 0;
            D_001D6330 = 2;
        }
    } else if (D_001D6330 == 2) {
        if (D_001D6334 >= 4 && timer <= limit) {
            D_001D6334 = 0;
            D_001D6330 = 3;
        }
    } else if (D_001D6330 == 3) {
        D_001D6330 = 0;
        D_001D6334 = 0;
    }

    /* Count the first tick of the new state immediately. */
    D_001D6334++;

    if (D_001D6330 == 0) {
        /* Fall through to the normal frame step below. */
    } else if (D_001D6330 == 1) {
        D_00248048++;
        return;
    } else if (D_001D6330 == 2) {
        if (timer > limit) D_001D6334 = 0;
        if (!D_002412A8) {
            padUpdateAllControllers_Metropolis();
            modeUpdateGameplay_Metropolis();
        } else if (D_002412A8 == 2 && !D_002591E1[0]) {
            padUpdateAllControllers_Metropolis();
            modeUpdateLevelStreamFade_Metropolis();
        }
        playerSoundUpdateAllPatternOutputs_Metropolis();
    } else if (D_001D6330 == 3) {
        func_139E08(0);
    } else {
        return;
    }

    func_139E08(0);
    {
        register unsigned int frame __asm__("$3") = D_00248048;
        frame++;
        D_00248048 = frame;
    }
}
