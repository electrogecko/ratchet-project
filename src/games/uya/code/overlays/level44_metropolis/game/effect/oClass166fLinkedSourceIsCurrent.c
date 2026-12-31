// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DCD4C

typedef struct {
    char pad[44];
    int group;
    char gap[112];
    int source;
    char gap1[20];
    int index;
} State;

typedef struct {
    char pad[104];
    State *state;
    char gap[148];
} Moby;

extern Moby *D_001DCD4C;
extern struct { char pad[168]; int sources[0]; } *D_0034F4EC[];

int oClass166fLinkedSourceIsCurrent_Metropolis(Moby *obj)
{
    State *p = obj->state;
    Moby *linked;

    if (p->index == -1)
        return 1;
    if (p->source == -1)
        return 1;
    linked = &D_001DCD4C[p->index];
    return D_0034F4EC[0]->sources[linked->state->group] == p->source;
}
