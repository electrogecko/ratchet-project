// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DBE70

typedef struct Moby Moby;

typedef struct {
    int count;
    char pad[12];
    Moby *members[0];
} Group;

typedef struct {
    char pad[740];
    float yaw;
} Actor;
struct Moby {
    char pad[16];
    float pos[4];
    char gap[72];
    void *data;
    char gap2[62];
    short type;
};

extern float D_001DBE70;
extern float vecDistance_Metropolis(float *, float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAbsDelta_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);

static inline void face(Group *group, int i, int j, float distance)
{
    Actor *actor;
    float left, right, dl, dr;
    float angle = vaFastArcTan_Metropolis(group->members[j]->pos[0] - group->members[i]->pos[0],
                     group->members[j]->pos[1] - group->members[i]->pos[1]);

    actor = group->members[i]->data;
    if (angleAbsDelta_Metropolis(angle, actor->yaw) < 1.57079637f) {
        if (distance > D_001DBE70 / 1.5f) {
            left = angleAddWrapPi_Metropolis(angle, 1.57079637f);
            right = angleAddWrapPi_Metropolis(angle, -1.57079637f);
            dl = angleAbsDelta_Metropolis(left, actor->yaw);
            dr = angleAbsDelta_Metropolis(right, actor->yaw);
            if (dr < dl)
                actor->yaw = right;
            else
                actor->yaw = left;
        } else {
            left = angleAddWrapPi_Metropolis(angle, 2.09439516f);
            right = angleAddWrapPi_Metropolis(angle, -2.09439516f);
            dl = angleAbsDelta_Metropolis(left, actor->yaw);
            dr = angleAbsDelta_Metropolis(right, actor->yaw);
            if (dr < dl)
                actor->yaw = right;
            else
                actor->yaw = left;
        }
    }
}

void effect109dGroupUpdate109fPairFacing_Metropolis(Moby *obj)
{
    Group *group = obj->data;
    int i;
    float distance;

    if (group->count < 2)
        return;
    for (i = 0; i < group->count; i++) {
        if (group->members[i]->type != 0x109f)
            return;
    }

    distance = vecDistance_Metropolis(group->members[0]->pos, group->members[1]->pos);
    if (distance < D_001DBE70) {
        face(group, 0, 1, distance);
        face(group, 1, 0, distance);
    }
}
