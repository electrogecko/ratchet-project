// shelf-compile-profile: g8_opt_stack_ps2eeas

extern int D_1A5990[];
extern unsigned int D_00248048;
extern signed char D_002591E1[];
extern void padUpdateAllControllers_Metropolis(void);
extern void modeUpdateLevelStreamFade_Metropolis(void);
extern void playerSoundUpdateAllPatternOutputs_Metropolis(void);
extern void func_139E08(int);

void frameStepRenderAltMode2_Metropolis(void)
{
    register volatile int *timer __asm__("$3") = (volatile int *)0x10000800;
    register int mode __asm__("$5") = D_1A5990[0];
    register int ticks __asm__("$4") = *timer;
    register int limit __asm__("$2") = !mode ? 9600 : 11520;

    /* Keep the sampled timer value live through threshold selection. */
    __asm__ ("" : "+r"(ticks));
    if (ticks > limit && !D_002591E1[0]) {
        padUpdateAllControllers_Metropolis();
        modeUpdateLevelStreamFade_Metropolis();
    }

    playerSoundUpdateAllPatternOutputs_Metropolis();
    func_139E08(0);

    {
        register unsigned frame __asm__("$3") = D_00248048;
        D_00248048 = frame + 1;
    }
}
