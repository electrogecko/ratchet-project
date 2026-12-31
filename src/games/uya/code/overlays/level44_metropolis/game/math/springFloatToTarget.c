// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

extern float dampFloatTowardTarget_Metropolis(float *, float, float);

float springFloatToTarget_Metropolis(float *value, float *velocity, float target, float rate, float accel, float limit)
{
    register float gain __asm__("$f4") = rate;
    register float v __asm__("$f13");
    register float magnitude __asm__("$f1");
    float delta, distance, desired;
    float braking;

    delta = target - *value;
    if (*velocity == 0 && delta == 0)
        return 0;
    v = *velocity;
    if (v * delta >= 0) {
        /* Compare the remaining distance with the stopping distance. */
        braking = (*velocity * *velocity / accel) * 0.5f;
        magnitude = __builtin_fabsf(delta);
        if (magnitude < braking) {
            distance = magnitude;
            if (braking < distance + __builtin_fabsf(*velocity))
                dampFloatTowardTarget_Metropolis(velocity, 0, accel);
            else
                dampFloatTowardTarget_Metropolis(velocity, 0, accel * 1.1f);
        } else {
            distance = magnitude;
            /* The EE square root takes the magnitude of its operand. */
            __asm__("sqrt.s %0,%1" : "=f"(desired) : "f"((accel + accel) * delta));
            if (desired > limit)
                desired = limit;
            if (delta < 0)
                dampFloatTowardTarget_Metropolis(velocity, -desired, gain);
            else
                dampFloatTowardTarget_Metropolis(velocity, desired, gain);
        }
        if (__builtin_fabsf(*velocity) < distance) {
            *value += *velocity;
        } else {
            *value = target;
            return delta;
        }
    } else {
        if (v < 0)
            v += accel;
        else
            v -= accel;
        *velocity = v;
        *value += v;
    }
    return *velocity;
}
