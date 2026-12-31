// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int D_00242AB0;
extern void vaSoundPlayByOClassFunc_Metropolis(int, int, void *, int);
extern void effectEmitImpactBurst_Metropolis(void *, int, void *, float, float, float, float, int, float, float, int, int, int, int, int, float, float, int);

void effect109aPlayReleaseBurst_Metropolis(void *moby)
{
    vaSoundPlayByOClassFunc_Metropolis(4, 0, moby, 0x109A);
    effectEmitImpactBurst_Metropolis(moby, 0x3F, &D_00242AB0, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 0, 1.0f, 1.0f, 3);
}
