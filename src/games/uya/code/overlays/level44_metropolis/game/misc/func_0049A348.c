// shelf-compile-profile: g8_ps2eeas

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern float vecDistance3_Metropolis(Vec4 *, Vec4 *);
extern float vecDistance_Metropolis(Vec4 *, Vec4 *);

float func_0049A348(Vec4 *a, Vec4 *b, float t)
{
    Vec4 x = *a, y = *b;
    Vec4 *px = &x, *py = &y;
    if (t > 0 && __builtin_fabsf(x.z - py->z) < t)
        return vecDistance3_Metropolis(px, py);
    return vecDistance_Metropolis(px, py);
}
