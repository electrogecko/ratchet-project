// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern float dampFloatTowardTarget_Metropolis(float *, float, float);

void playerGetPadFly_Metropolis(char *pad, float *out, float *state, float rate)
{
    float stick[2];
    stick[0] = -*(float *)(pad + 0x110);
    stick[1] = -*(float *)(pad + 0x114);
    dampFloatTowardTarget_Metropolis(&state[2], stick[0], rate);
    if (state[2] > 1.0f)
    {
        state[2] = 1.0f;
    }
    if (state[2] < -1.0f)
    {
        state[2] = -1.0f;
    }
    out[0] = state[2];
    dampFloatTowardTarget_Metropolis(&state[1], stick[1], rate);
    if (state[1] > 1.0f)
    {
        state[1] = 1.0f;
    }
    if (state[1] < -1.0f)
    {
        state[1] = -1.0f;
    }
    out[1] = state[1];
}
