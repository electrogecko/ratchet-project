// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
int effect1a1bVectorWithinArenaBounds_Metropolis(float *v)
{
    if (v[0] < -10.0f)
    {
        return 0;
    }
    if (v[1] < -10.0f)
    {
        return 0;
    }
    if (v[2] < -10.0f)
    {
        return 0;
    }
    if (v[0] > 10.0f)
    {
        return 0;
    }
    if (v[1] > 10.0f)
    {
        return 0;
    }
    if (v[2] > 10.0f)
    {
        return 0;
    }
    return 1;
}
