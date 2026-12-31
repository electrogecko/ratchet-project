// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int D_002492F0;
extern short D_001FC4E2[];
extern int vaFastDecTimeInt_Metropolis(int *);
extern void levelUpdateLoadingFadeScalar_Metropolis(int, int, int, int);

int levelUpdateFixedLoadingFade_Metropolis(void)
{
    int active = vaFastDecTimeInt_Metropolis(&D_002492F0) != 0;
    levelUpdateLoadingFadeScalar_Metropolis(D_001FC4E2[0], 300, 15, 15);
    return active;
}
