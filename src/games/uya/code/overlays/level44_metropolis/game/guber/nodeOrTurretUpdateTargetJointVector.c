// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas
// shelf-hoist-only: D_001DBF64 D_001DBF84 D_001DBF80

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[3];
    unsigned char type;
    char gap[316];
    Vector velocity;
} Player;

typedef struct {
    char pad[528];
    float yaw, pitch, boost;
    int unused;
    float *target;
    char gap[8];
    int team, clamp;
} Node;

extern struct {
    char pad[504];
    float lead[4];
} D_0034F2E0;
extern float D_001DBF64, D_001DBF84, D_001DBF80;
extern void mobyGetJointWorldPosition_Metropolis(void *, int, float *);
extern Player *vaGuberGetObjectByMoby_Metropolis(void *);
extern float vecDistanceSquared_Metropolis(const float *, const float *);
extern float vecDistance_Metropolis(const float *, const float *);
extern void vecScale_Metropolis(float *, const float *, float);
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vecLength3_Metropolis(const float *);

void nodeOrTurretUpdateTargetJointVector_Metropolis(void *moby, Node *node)
{
    Vector joint, point, delta, target;
    Player *player = 0;
    Player *object;

    target[0] = node->target[0] * (1.0f / 1024);
    target[1] = node->target[1] * (1.0f / 1024);
    target[2] = node->target[2] * (1.0f / 1024);
    target[3] = 0;
    mobyGetJointWorldPosition_Metropolis(moby, 2, joint);
    *(UyaQuadword *)point = *(UyaQuadword *)target;

    object = vaGuberGetObjectByMoby_Metropolis(node->target);
    if (object && !(object->type & 15))
        player = object;

    if (player) {
        float speed = 23.0f;
        float lead;

        if (vecDistanceSquared_Metropolis(target, joint) < 4.0f)
            speed = 15.0f;
        speed += speed * node->boost;
        lead = node->team >= 0 ? D_0034F2E0.lead[node->team] : 0.0f;
        {
            float distance = vecDistance_Metropolis(target, joint);
            vecScale_Metropolis(delta, player->velocity, distance / (speed * (1.0f / 60)));
        }
        vecScale_Metropolis(delta, delta, lead);
        storeLoadedSumXYZ(point, point, delta);
    }

    storeLoadedDifferenceXYZ(delta, point, joint);
    node->yaw = angleAddWrapPi_Metropolis(vaFastArcTan_Metropolis(delta[0], delta[1]), D_001DBF64 * 0.017453292f);
    node->pitch = -vaFastArcTan_Metropolis(vecLength3_Metropolis(delta), delta[2]);
    if (node->clamp) {
        if (node->pitch > D_001DBF84)
            node->pitch = D_001DBF84;
        if (node->pitch < D_001DBF80)
            node->pitch = D_001DBF80;
    }
}
