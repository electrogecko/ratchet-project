// shelf-compile-profile: g8_ps2eeas

void func_004C5298(int a0, float *out, float *a, float *b, float t)
{
    float s = 1.0f - t;
    out[0] = s * a[0] + t * b[0];
    out[1] = s * a[1] + t * b[1];
    out[2] = s * a[2] + t * b[2];
    out[3] = s * a[3] + t * b[3];
}
