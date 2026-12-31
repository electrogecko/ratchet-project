// shelf-compile-profile: g8_opt_stack_fpu2_eeas_loop6_g0

extern float D_00259A30[];
extern float D_0024902C;
extern float D_249030[];
extern void gfxRebuildTerrainLodCurve_Metropolis(void);

void gfxUpdateTerrainLodDistances_Metropolis(int reset)
{
    float factor = 0.62f / D_00259A30[0];
    float distance;

    if (factor < 1.0f)
        factor = 1.0f;
    if (factor > 4.0f)
        factor = 4.0f;
    if (reset)
        factor = 1.0f;
    distance = D_0024902C;
    D_249030[0] = distance * 6.0f * factor;
    D_249030[1] = distance * 4.0f * factor;
    D_249030[2] = distance * 2.0f * factor;
    gfxRebuildTerrainLodCurve_Metropolis();
}
