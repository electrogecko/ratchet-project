/* shelf-compile-profile: opt_stack */
float *mobyAttitudeGetController_Metropolis(int a0);

void mobyAttitudeSetControllerTuning_Metropolis(int a0, float f12, float f13, float f14, float f15)
{
    float *p = mobyAttitudeGetController_Metropolis(a0);

    if (p != 0) {
        p[8] = f12;
        p[5] = f14;
        p[9] = f12;
        p[10] = f13;
        p[6] = f14;
        p[7] = f15;
    }
}
