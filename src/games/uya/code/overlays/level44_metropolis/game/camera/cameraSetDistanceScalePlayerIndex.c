// shelf-compile-profile: g16_opt_stack_eeas_loop6_g16
// shelf-hoist-only: D_001D6C78

extern float D_001D6C78[4];

/* Retail leaves the address of the updated player's scale in v0. */
float *cameraSetDistanceScalePlayerIndex_Metropolis(int player, float scale)
{
    D_001D6C78[player] = scale;
    return &D_001D6C78[player];
}
