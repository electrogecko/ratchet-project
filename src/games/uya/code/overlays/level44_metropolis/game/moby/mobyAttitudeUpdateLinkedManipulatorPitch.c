// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

extern float angleSubWrapPi_Metropolis(float target, float current);
extern float angleAddWrapPi_Metropolis(float delta, float current);

#define FIRST (*(unsigned char **)(state + 72))
#define SECOND (*(unsigned char **)(state + 76))
#define PITCH(link) (*(float *)((link) + 104))

void mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(unsigned char *moby, unsigned char *state, float target)
{
    float first, second, scale, delta;
    float limit;

    if (!FIRST && !SECOND)
        return;
    if (*(int *)(state + 56) & 16)
        return;

    first = FIRST ? 1.0f : 0.0f;
    second = SECOND ? 1.0f : 0.0f;
    /* Keep a single half-pi limit live across all three wrapped angle calls. */
    limit = 1.57079637f;
    __asm__ ("" : "+f"(limit));
    scale = 1.0f / (first + second);
    first *= scale;
    second *= scale;

    delta = angleSubWrapPi_Metropolis(target, *(float *)(moby + 248));
    if (delta > limit)
        delta = limit;
    else if (delta < -limit)
        delta = -limit;
    if (*(unsigned short *)(moby + 52) & 0x8000)
        delta = -delta;

    if (FIRST) {
        PITCH(FIRST) = angleAddWrapPi_Metropolis(delta * first, PITCH(FIRST));
        if (PITCH(FIRST) > limit)
            PITCH(FIRST) = limit;
        else if (PITCH(FIRST) < -limit)
            PITCH(FIRST) = -limit;
    }

    if (SECOND) {
        PITCH(SECOND) = angleAddWrapPi_Metropolis(delta * second, PITCH(SECOND));
        if (PITCH(SECOND) > limit)
            PITCH(SECOND) = limit;
        else if (PITCH(SECOND) < -limit)
            PITCH(SECOND) = -limit;
    }
}
