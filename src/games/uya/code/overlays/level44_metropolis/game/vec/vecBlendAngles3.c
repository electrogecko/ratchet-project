/* shelf-compile-profile: opt_stack */
float vaFastCosf_Metropolis(float);
float angleSubWrapPi_Metropolis(float, float);
float angleAddWrapPi_Metropolis(float, float);

void vecBlendAngles3_Metropolis(float *out, float *a, float *b, float t) {
    float w = (1.0f - vaFastCosf_Metropolis(t * 3.1415927f)) * 0.5f;
    out[0] = angleAddWrapPi_Metropolis(a[0], angleSubWrapPi_Metropolis(b[0], a[0]) * w);
    out[1] = angleAddWrapPi_Metropolis(a[1], angleSubWrapPi_Metropolis(b[1], a[1]) * w);
    out[2] = angleAddWrapPi_Metropolis(a[2], angleSubWrapPi_Metropolis(b[2], a[2]) * w);
}
