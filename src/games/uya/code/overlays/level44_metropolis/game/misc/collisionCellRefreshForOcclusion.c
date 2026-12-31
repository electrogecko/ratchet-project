// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int D_00248214;
extern int D_0025B840[];
extern void memFill32_Metropolis(int *, int, int);
extern void collisionCellRefreshCurrent_Metropolis(void);

void collisionCellRefreshForOcclusion_Metropolis(void)
{
    if (!D_00248214) memFill32_Metropolis(D_0025B840, -1, 128);
    else if (D_00248214 == 2) collisionCellRefreshCurrent_Metropolis();
}
