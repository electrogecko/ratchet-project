// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    float quat[4], scale[4];
    char gap[32];
} Joint;

typedef struct {
    char pad[496];
    Joint joints[19];
    float target[4], last[4];
} State;


extern void quatFromAxisAngle_Metropolis(float *, int, float);

void turboSliderUpdateSideManipulatorGroup_Metropolis(State *state, int side)
{
    float value = state->target[side];
    float sign;
    float angle;
    int first, offset;

    if (__builtin_fabsf(value - state->last[side]) < 0.0005f)
        return;

    sign = 1.0f;
    first = 0;
    if (!side) {
        first = 8;
    } else if (side == 1) {
        sign = -1.0f;
        first = 11;
    }

    offset = sizeof(Joint) * first;
    angle = value * sign;
    state->last[side] = state->target[side];

    quatFromAxisAngle_Metropolis(((Joint *)(offset + (int)state + 496))[0].quat, 0, angle);
    __asm__ volatile ("" : "+r"(offset));
    quatFromAxisAngle_Metropolis(((Joint *)(offset + (int)state + 496))[1].quat, 0, -angle);
    __asm__ volatile ("" : "+r"(offset));
    quatFromAxisAngle_Metropolis(((Joint *)(offset + (int)state + 496))[2].quat, 0, value * 0.42f);

    {
        /* Scale starts 16 bytes beyond the third joint quaternion. */
        float *part = (float *)((char *)state + (first + 2) * sizeof(Joint));
        (part + 512 / sizeof(float))[0] = 1.0f;
        (part + 512 / sizeof(float))[1] = 1.0f;
        (part + 512 / sizeof(float))[2] = 1.0f - value * 1.15f;
    }
}
