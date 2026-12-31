// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

extern float dampFloatTowardTarget_Metropolis(float *, float, float);

void dampSignedFloatTowardTarget_Metropolis(float *velocity, float delta, float rate, float accel, float limit)
{
    register float gain __asm__("$f4") = rate;
    register float v __asm__("$f13");
    register float magnitude __asm__("$f1");
    float braking, distance, desired;

    if (delta == 0 && *velocity == 0)
        return;
    {
        register float current __asm__("$f0") = *velocity;
        __asm__("mov.s %0,%1" : "=f"(v) : "f"(current));
        if (current * delta >= 0 && delta != 0) {
            /* Compare the remaining distance with the stopping distance. */
            braking = (v * v / accel) * 0.5f;
            magnitude = __builtin_fabsf(delta);
            if (magnitude < braking) {
                register float raw __asm__("$f0") = __builtin_fabsf(v);
                distance = magnitude;
                if (braking < distance + raw)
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
            if (!(__builtin_fabsf(*velocity) < distance))
                *velocity = delta;
        } else {
            if (v < 0)
                v += accel;
            else
                v -= accel;
            *velocity = v;
            if (delta < 0 && *velocity < delta)
                *velocity = delta;
            else if (delta > 0 && *velocity > delta)
                *velocity = delta;
        }
    }
}
