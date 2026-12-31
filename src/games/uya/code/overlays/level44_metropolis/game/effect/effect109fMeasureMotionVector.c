// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

extern float vecLength_Metropolis(const float *vector);
extern float dampFloatTowardTargetWithSnap_Metropolis(
    float target, float springGain, float damping, float maxVelocity, float *value, float *velocity);
extern float vecDistance3_Metropolis(const float *a, const float *b);

void effect109fMeasureMotionVector_Metropolis(unsigned char *moby)
{
    unsigned char *state = *(unsigned char **)(moby + 0x68);
    float scaled = vecLength_Metropolis((float *)(state + 0x110)) / 0.10000001f;

    if (scaled > 1.1f)
        scaled = 1.1f;
    else if (scaled < 0.0f)
        scaled = 0.0f;
    if (scaled < 0.7f)
        scaled = 0.7f;
    dampFloatTowardTargetWithSnap_Metropolis(
        scaled, 0.1f, 0.1f, 0.0f, (float *)(moby + 0x48), (float *)(state + 0x254));
    /* The distance result is discarded in the retail routine. */
    if (*(float *)(moby + 0x48) == 0.0f)
        vecDistance3_Metropolis((float *)(moby + 0x10), (float *)(state + 0x310));
}
