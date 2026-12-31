// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

void clampValueFloat_Metropolis(float *v, float low, float high)
{
    *v = *v < low ? low : *v;
    *v = *v > high ? high : *v;
}
