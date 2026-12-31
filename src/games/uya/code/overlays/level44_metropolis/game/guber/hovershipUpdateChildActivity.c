// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[728];
    void *driver, *passenger;
    char gap[32];
    unsigned char active;
} Vehicle;

typedef struct {
    char pad[656];
    float x, y, z;
    char gap[232];
    Vehicle *vehicle;
} State;

typedef struct {
    char pad[104];
    State *state;
} Moby;


extern int hovershipUpdateChildCollisionAndEffects_Metropolis(Moby *);

static inline void decay(float *p)
{
    *p -= *p * 0.0500000045f;
    if (__builtin_fabsf(*p) < 0.001f)
        *p = 0.0f;
}

int hovershipUpdateChildActivity_Metropolis(Moby *moby)
{
    State *state = moby->state;
    int result;

    decay(&state->x);
    decay(&state->y);
    if (state->vehicle && state->vehicle->passenger) {
        decay(&state->z);
    } else {
        state->z -= 0.00272222236f;
        if (state->vehicle && !state->vehicle->passenger && !state->vehicle->driver)
            state->z -= 0.00272222236f;
    }

    result = hovershipUpdateChildCollisionAndEffects_Metropolis(moby);
    if (result && state->z == 0.0f)
        state->vehicle->active = 0;
    else
        state->vehicle->active = 1;
    return result;
}
