#ifndef UYA_METROPOLIS_ANGLE_SPRING_H
#define UYA_METROPOLIS_ANGLE_SPRING_H

static inline float fabsf_inline(float x)
{
    float r;
    __asm__ ("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

extern float angleSubWrapPi_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);

static inline void updateSpringVelocity(float diff, float *vel, float k, float damp, float maxVel)
{
    /* The spring reaches full drive at nine degrees. */
    float drive = diff / 0.15707963705062866f;

    if (drive > 1.0f)
        drive = 1.0f;
    else if (drive < -1.0f)
        drive = -1.0f;

    *vel += k * drive - damp * *vel;
    if (maxVel != 0.0f) {
        if (*vel > maxVel)
            *vel = maxVel;
        else if (*vel < -maxVel)
            *vel = -maxVel;
    }

    /* Cap the final step at the remaining angular distance. */
    if (*vel > fabsf_inline(diff))
        *vel = fabsf_inline(diff);
    else if (*vel < -fabsf_inline(diff))
        *vel = -fabsf_inline(diff);
}

#endif
