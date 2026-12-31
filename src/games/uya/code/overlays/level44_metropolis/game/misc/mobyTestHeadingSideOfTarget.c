// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern float vaFastArcTan_Metropolis(float, float);
extern float angleSubWrapPi_Metropolis(float, float);

int mobyTestHeadingSideOfTarget_Metropolis(char *obj, float side)
{
    float *target = *(float **)(obj + 140);
    if (target) {
        float heading = vaFastArcTan_Metropolis(target[4] - *(float *)(obj + 48), target[5] - *(float *)(obj + 52));
        return side * angleSubWrapPi_Metropolis(heading, *(float *)(obj + 64)) > 0.0f;
    }
    return 0;
}
