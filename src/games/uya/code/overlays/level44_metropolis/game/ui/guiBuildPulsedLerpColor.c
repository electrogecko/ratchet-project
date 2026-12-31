// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

extern int D_00248690[2], D_00248688[2];
extern int D_002481C4;
extern float vaFastCosf_Metropolis(float);
extern int vaColorLerpFunc_Metropolis(int, int, float);

int guiBuildPulsedLerpColor_Metropolis(int to, int from, int period, int channel, int reset, int mode)
{
    int *time = D_00248688 + channel;
    int *stamp = D_00248690 + channel;
    int phase;
    float t;

    /* Calls in the same frame share a phase within each channel. */
    if (*stamp != D_002481C4) {
        (*time)++;
        *stamp = D_002481C4;
    }
    if (reset)
        *time = 0;

    switch (mode) {
    case 0:
        phase = *time % (period * 2);
        if (phase >= period)
            t = 1 - (float)(phase - period) / period;
        else
            t = (float)phase / period;
        break;
    case 1:
        t = vaFastCosf_Metropolis((float)(*time % period) / period * 3.1415925f);
        t *= t;
        t *= t;
        break;
    default:
        t = 0.5f;
        break;
    }
    return vaColorLerpFunc_Metropolis(from, to, t);
}
