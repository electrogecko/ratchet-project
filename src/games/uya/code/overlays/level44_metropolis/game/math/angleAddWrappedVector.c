// shelf-compile-profile: g8_opt_stack_ps2eeas

extern float angleAddWrapPi_Metropolis(float angle, float delta);

void func_0047BB78(float *angles, const float *delta)
{
    angles[2] = angleAddWrapPi_Metropolis(angles[2], delta[2]);
    angles[1] = angleAddWrapPi_Metropolis(angles[1], delta[1]);
    angles[0] = angleAddWrapPi_Metropolis(angles[0], delta[0]);
}
