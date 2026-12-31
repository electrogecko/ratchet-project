// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern float vecLength3_Metropolis(const float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);

void matrixExtractEulerLikeRotation_Metropolis(const float *m, float *rotation)
{
    float x, y, z, c, sn, length;

    rotation[1] = vaFastArcTan_Metropolis(vecLength3_Metropolis(m), -m[2]);
    rotation[2] = vaFastArcTan_Metropolis(m[0], m[1]);
    if (__builtin_fabsf(rotation[2]) > 0.00001f) {
        c = vaFastCosf_Metropolis(-rotation[2]);
        sn = vaFastSinf_Metropolis(-rotation[2]);
        x = c * m[4] - sn * m[5];
        y = sn * m[4] + c * m[5];
    } else {
        x = m[4];
        y = m[5];
    }
    if (__builtin_fabsf(rotation[1]) > 0.00001f) {
        c = vaFastCosf_Metropolis(-rotation[1]);
        sn = vaFastSinf_Metropolis(-rotation[1]);
        z = -sn * x + c * m[6];
        x = c * x + sn * m[6];
    } else {
        z = m[6];
    }
    __asm__("sqrt.s %0,%1" : "=f"(length) : "f"(x * x + y * y));
    rotation[0] = vaFastArcTan_Metropolis(length, z);
    /* Recover the quadrant lost when taking the horizontal length. */
    if (y < 0)
        rotation[0] = (rotation[0] < 0 ? -3.1415927f : 3.1415927f) - rotation[0];
}
