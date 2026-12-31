// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DBE10


typedef struct {
    char pad[12];
    float radius;
    float pos[4];
    unsigned char state, pad1[137];
    short type;
} Moby;

typedef struct {
    int count;
    char pad[12];
    Moby *objects[8];
} Group;

typedef struct {
    char pad[9508];
    Moby *obj;
} Player;

extern float D_001DBE10;
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAbsDelta_Metropolis(float, float);
extern float vecDistance_Metropolis(float *, float *);
extern float angleAddWrapPi_Metropolis(float, float);
extern float angleSubWrapPi_Metropolis(float, float);
/* The call supplies a2 and f13 in addition to the arguments used by gate A. */
extern float gateWithHeading(const float *, const float *, int, float, float)
    __asm__("effect109dGroupVectorGateA_Metropolis");
extern float effect109dGroupGetVehicleChildVectorLength_Metropolis(Moby *, Moby *, float);
extern int effect109dGroupVectorGateB_Metropolis(float *, float *, float, float);

float effect109dGroupChooseAvoidanceYaw_Metropolis(Moby *obj, Group *group, Player *player, float heading)
{
    int i;

    if (player) {
        float angle = vaFastArcTan_Metropolis(player->obj->pos[0] - obj->pos[0],
                                                player->obj->pos[1] - obj->pos[1]);
        float gap = angleAbsDelta_Metropolis(angle, heading);
        if (vecDistance_Metropolis(obj->pos, player->obj->pos) < D_001DBE10 && gap < 1.57079637f) {
            float left = angleAddWrapPi_Metropolis(angle, 1.57079637f);
            float right = angleSubWrapPi_Metropolis(angle, 1.57079637f);
            float dl = angleAbsDelta_Metropolis(heading, left);
            float dr = angleAbsDelta_Metropolis(heading, right);
            angle = right;
            if (dl < dr)
                angle = left;
            return angleSubWrapPi_Metropolis(angle, heading);
        }
    }

    for (i = 0; i < group->count; ++i) {
        if (!group->objects[i])
            continue;
        if (group->objects[i]->state >= 254) {
            group->objects[i] = 0;
            continue;
        }

        vaFastArcTan_Metropolis(group->objects[i]->pos[0] - obj->pos[0],
                                 group->objects[i]->pos[1] - obj->pos[1]);
        if (group->objects[i]->type == 4220) {
            float yaw = effect109dGroupGetVehicleChildVectorLength_Metropolis(obj, group->objects[i], heading);
            if (yaw != 0.0f)
                return yaw;
        }
        if (effect109dGroupVectorGateB_Metropolis(obj->pos, group->objects[i]->pos,
                group->objects[i]->radius * 0.0009765625f, heading))
            return gateWithHeading(obj->pos, group->objects[i]->pos, 0,
                                   group->objects[i]->radius * 0.0009765625f, heading);
    }

    return 0.0f;
}
