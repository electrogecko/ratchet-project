// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern void levelLoadSceneCore_Metropolis(int scene, int mode);
extern void renderStepBlackFadeFrames_Metropolis(int frames);
extern int D_002492F0;

int func_004D08A0(void)
{
    levelLoadSceneCore_Metropolis(0, 0);
    renderStepBlackFadeFrames_Metropolis(6);
    D_002492F0 = 300;
    return 1;
}
