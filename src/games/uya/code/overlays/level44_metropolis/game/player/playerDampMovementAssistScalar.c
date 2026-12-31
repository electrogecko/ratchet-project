// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void dampFloatTowardTarget_Metropolis(float *, float, float);

void playerDampMovementAssistScalar_Metropolis(char *player, float rise, float fall)
{
    float *v = (float *)(player + 0xfb0);
    if (v[1] < v[0]) dampFloatTowardTarget_Metropolis(v+1, v[0], rise);
    else dampFloatTowardTarget_Metropolis(v+1, v[0], fall);
}
