// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

extern unsigned int vecToPackedBytes_Metropolis(const float *vector);

static inline float magnitude(float x)
{
    float result;
    __asm__ ("abs.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

void vecPackSignedUnitVector_Metropolis(const float *v, unsigned int *out)
{
    float packed[4] __attribute__((aligned(16)));
    float x = magnitude(v[0]);
    float y = magnitude(v[1]);
    float z = magnitude(v[2]);
    float largest = x > y ? x : y;
    float scale;
    int unit;

    largest = largest > z ? largest : z;
    unit = (int)(largest * 10000.0f / 63.0f);
    if (unit > 255)
        unit = 255;
    if (unit < 1)
        unit = 1;

    /* Store the scale in the fourth byte and bias the three components. */
    scale = 1.0f / (unit * 0.0001f);
    packed[0] = v[0] * scale + 127.0f;
    packed[1] = v[1] * scale + 127.0f;
    packed[2] = v[2] * scale + 127.0f;
    packed[3] = unit;
    *out = vecToPackedBytes_Metropolis(packed);
}
