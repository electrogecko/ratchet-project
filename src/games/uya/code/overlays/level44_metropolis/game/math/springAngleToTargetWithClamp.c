// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

extern float normalizeAngleSigned_Metropolis(float, float, int);
extern float dampFloatTowardTarget_Metropolis(float *, float, float);
extern void normalizeAngleToTarget_Metropolis(float, float, float *, int);
extern float angleAddWrapPi_Metropolis(float, float);

float springAngleToTargetWithClamp_Metropolis(float *angle, float *velocity, float target, float rate, float accel, float limit, int mode)
{
    float v;
    register float magnitude __asm__("$f1");
    register float goal __asm__("$f22") = target;
    float delta, distance, braking, desired;
    int dir = mode;

    if (dir == 2) {
        if ((goal > 0 && *angle < 0) || (goal < 0 && *angle > 0))
            dir = goal < 0 ? -1 : 1;
        else
            dir = 0;
    }
    delta = normalizeAngleSigned_Metropolis(goal, *angle, dir);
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
                normalizeAngleToTarget_Metropolis(-desired, rate, velocity, 0);
            else
                normalizeAngleToTarget_Metropolis(desired, rate, velocity, 0);
        }
        v = *velocity;
        if (!(__builtin_fabsf(v) < distance)) {
            *angle = goal;
            return delta;
        }
    } else {
        if (v < 0)
            v += accel;
        else
            v -= accel;
        *velocity = v;
    }
    *angle = angleAddWrapPi_Metropolis(v, *angle);
    return *velocity;
}
