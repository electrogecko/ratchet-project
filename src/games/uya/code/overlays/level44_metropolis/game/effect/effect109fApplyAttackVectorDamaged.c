// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[112];
    struct {
        char reserved[20];
        float a, b, c;
    } spring;
    char gap[20];
    float range;
    int flags;
    char pad2[120];
    float velocity;
    char pad3[304];
    float angle;
    char skip[28];
    float heading;
    char extra[16];
    int count;
    char pad4[228];
    int timer;
} State;

typedef struct {
    char pad[16];
    Vector pos;
    char pad2[72];
    State *state;
    char pad3[140];
    float yaw;
} Moby;


extern float angleAbsDelta_Metropolis(float, float);
extern void effect109fRefreshAttitudeControllerState_Metropolis(Moby *, const float *, float);
extern float vecDistance3_Metropolis(const float *, const float *);
extern void springAngleToTargetWithClamp_Metropolis(float *, float *, float, float, float, float, int);

void effect109fApplyAttackVectorDamaged_Metropolis(Moby *moby, const float *target, float angle)
{
    Vector position;
    State *state = moby->state;
    typeof(state->spring) *spring = &state->spring;
    int flags;
    float *pos = moby->pos;

    /* Retail snapshots the position before evaluating the heading. */
    *(UyaQuadword *)position = *(UyaQuadword *)pos;
    if (angleAbsDelta_Metropolis(state->heading, angle) > 0.08726646f) {
        state->angle = angle;
        ++state->count;
    }

    flags = state->flags;
    state->flags |= 16;
    effect109fRefreshAttitudeControllerState_Metropolis(moby, target, angle);
    state->timer = 0;
    if (vecDistance3_Metropolis(pos, target) > state->range * 2.0f)
        springAngleToTargetWithClamp_Metropolis(&moby->yaw, &state->velocity, angle, spring->a, spring->b, spring->c, 0);
    state->flags = flags;
}
