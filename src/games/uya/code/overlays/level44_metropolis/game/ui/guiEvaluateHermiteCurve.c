// shelf-compile-profile: g8_opt_stack_ps2eeas

extern float guiHermiteInterpolate_Metropolis(float t, float start, float tangent0,
                                             float tangent1, float end);

void func_004C53A8(const float *curve, float *out, float t)
{
    *out = guiHermiteInterpolate_Metropolis(t, 0.0f, curve[2], curve[3], 1.0f);
}
