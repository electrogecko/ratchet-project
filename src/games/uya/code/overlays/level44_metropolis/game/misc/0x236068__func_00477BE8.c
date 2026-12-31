// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef struct
{
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern float lerpFloat_Metropolis(float, float, float);

void func_00477BE8(Vec4 *out, Vec4 a, Vec4 b, float t)
{
    out->x = lerpFloat_Metropolis(a.x, b.x, t);
    out->y = lerpFloat_Metropolis(a.y, b.y, t);
    out->z = lerpFloat_Metropolis(a.z, b.z, t);
    out->w = lerpFloat_Metropolis(a.w, b.w, t);
}
