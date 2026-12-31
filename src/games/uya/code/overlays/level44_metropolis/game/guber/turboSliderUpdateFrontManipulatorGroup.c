// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    float position[4], quat[4], scale[4];
    char gap[16];
} Joint;

typedef struct {
    char pad[480];
    Joint joints[19];
    char gap[16];
    float target[4], last[4], other[4];
    float follow[4];
} State;


extern void quatFromAxisAngle_Metropolis(float *, int, float);
extern void springAngleToTarget_Metropolis(float *, float *, float, float, float, float, int);

void turboSliderUpdateFrontManipulatorGroup_Metropolis(State *state, int side)
{
    float value = state->target[side];
    float sign, angle;
    float *pos, *speed;
    int first;

    if (__builtin_fabsf(value - state->last[side]) < 0.001f)
        return;

    sign = 1.0f;
    first = 0;
    pos = 0;
    speed = 0;

    if (side == 2) {
        pos = &state->follow[0];
        speed = &state->follow[1];
    } else if (side == 3) {
        sign = -1.0f;
        first = 4;
        pos = &state->follow[2];
        speed = &state->follow[3];
    }

    angle = value * sign;
    state->last[side] = state->target[side];
    quatFromAxisAngle_Metropolis(state->joints[first].quat, 0, angle);
    springAngleToTarget_Metropolis(pos, speed, angle * sign, 0.035f, 0.05f, 0.0f, 0);
    quatFromAxisAngle_Metropolis(state->joints[first + 1].quat, 2, *pos);
    quatFromAxisAngle_Metropolis(state->joints[first + 2].quat, 1, value * 0.32f);

    {
        /* Scale starts 16 bytes beyond the third joint quaternion. */
        float *part = (float *)((char *)state + (first + 2) * sizeof(Joint));
        (part + 512 / sizeof(float))[0] = 1.0f;
        (part + 512 / sizeof(float))[1] = 1.0f;
        (part + 512 / sizeof(float))[2] = 1.0f - value * 1.15f;
    }
}
