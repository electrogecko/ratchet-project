/* shelf-compile-profile: g8_opt_stack_ps2eeas */

extern float vecDistanceSquared_Metropolis(const float *a, const float *b);

int vaFlagIsAtBase_Metropolis(char *flag)
{
    char *state = *(char **)(flag + 0x68);
    int result = 0;
    if (*(int *)(state + 0x10) == -1 && vecDistanceSquared_Metropolis((const float *)(flag + 0x10), (const float *)state) < 4.0f)
        result = 1;
    return result;
}
