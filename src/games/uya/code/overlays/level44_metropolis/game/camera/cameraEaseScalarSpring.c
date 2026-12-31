// shelf-compile-profile: g8_opt_stack_fpu2_divmul_ps2eeas_g8

extern int *D_002412A0;
extern int D_0024129C;

float cameraEaseScalarSpring_Metropolis(float current, float target, float k,
    float damping, float limit, float *velocity)
{
    float delta = target - current;

    if (*D_002412A0 >= 2 && D_0024129C == 1) {
        k = k * 60.0f / 30.0f;
        if (limit != 0.0f)
            limit = limit * 60.0f / 30.0f;
    }
    *velocity += k * delta - damping * *velocity;
    if (limit != 0.0f) {
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
    }
    __asm__ ("abs.s %0,%0" : "+f"(delta));
    if (*velocity > delta)
        *velocity = delta;
    else if (*velocity < -delta)
        *velocity = -delta;
    return current + *velocity;
}
