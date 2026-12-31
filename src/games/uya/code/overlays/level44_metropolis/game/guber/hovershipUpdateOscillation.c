// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[728];
    void *driver;
} Vehicle;

typedef struct {
    char pad[856];
    float phase, shift, pitch, roll, height;
    char gap[24];
    Vehicle *vehicle;
    char skip[52];
    int mode;
    Vector axis;
    char rest[80];
    Vector origin;
} State;

typedef struct {
    char pad[16];
    Vector position;
    char gap[72];
    State *state;
    char rest[132];
    Vector rotation;
} Moby;


extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastSinf_Metropolis(float);
extern void playerUpdateSineMotionVector2_Metropolis(Moby *, float *, float *, float, float, float);
extern void vecScale_Metropolis(float *, const float *, float);
extern void playerUpdateSineMotionBasis3_Metropolis(Moby *, float *, float *, float, float, float);

void hovershipUpdateOscillation_Metropolis(Moby *moby)
{
    Vector temp;
    State *state = moby->state;

    state->phase = angleAddWrapPi_Metropolis(state->phase, 0.020362176f);
    state->shift = vaFastSinf_Metropolis(state->phase) * 0.02f;

    if (state->mode) {
        moby->position[2] = state->height + state->shift;
        *(UyaQuadword *)temp = *(UyaQuadword *)moby->rotation;
        playerUpdateSineMotionVector2_Metropolis(moby, &state->pitch, &state->roll, 0.0261799395f, 0.0081448704f, 0.0372336917f);
        if (state->vehicle->driver) {
            moby->rotation[0] = angleAddWrapPi_Metropolis(moby->rotation[0], temp[0]);
            moby->rotation[1] = angleAddWrapPi_Metropolis(moby->rotation[1], temp[1]);
        }
    } else {
        vecScale_Metropolis(temp, state->axis, state->shift);
        storeLoadedSumXYZ(moby->position, state->origin, temp);
        playerUpdateSineMotionBasis3_Metropolis(moby, &state->pitch, &state->roll, 0.0261799395f, 0.0081448704f, 0.0372336917f);
    }
}
