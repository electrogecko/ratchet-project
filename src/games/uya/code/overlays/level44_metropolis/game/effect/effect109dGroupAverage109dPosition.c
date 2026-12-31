// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[612];
    int tag;
} Actor;

typedef struct {
    char pad[104];
    Actor *actor;
    char gap[62];
    short type;
} Moby;

typedef struct {
    int count;
    char pad[12];
    Moby *members[28];
    Vector points[28];
} Group;

extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void effect109dGroupSortCandidatesByDistance_Metropolis(const float *, const float *, Moby **, int);
extern void effect109dGroupCollectPathNodes_Metropolis(Moby *, int);

void effect109dGroupAverage109dPosition_Metropolis(Moby *moby)
{
    Vector axis, delta;
    Group *group = (Group *)moby->actor;
    int i;
    Actor *actor;

    for (i = 0; i < group->count; ++i)
        if (group->members[i]->type != 0x109d)
            return;

    storeLoadedDifferenceXYZ(delta, group->points[1], group->points[group->count]);
    *(UyaQuadword *)axis = *(UyaQuadword *)delta;
    vecNormalizeToLength_Metropolis(axis, axis, 1.0f);
    effect109dGroupSortCandidatesByDistance_Metropolis(axis, group->points[group->count], &group->members[1], group->count - 1);

    actor = group->members[0]->actor;
    if (actor->tag == 1337)
        return;

    for (i = 0; i < group->count; ++i) {
        /* Retail rereads the first sorted candidate on each iteration. */
        actor = group->members[1]->actor;
        if (actor->tag == 1337) {
            actor->tag = 0;
            break;
        }
    }

    actor = group->members[0]->actor;
    actor->tag = 1337;
    effect109dGroupCollectPathNodes_Metropolis(group->members[0], 1);
}
