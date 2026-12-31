// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[32];
    void *target;
    char gap[28];
    void *player;
    char tail[16];
    int event;
} State;

typedef struct Moby {
    char pad[104];
    State *state;
    char gap[76];
    struct Moby *parent;
} Moby;

typedef struct Target {
    char pad[20];
    Moby *(**methods)(struct Target *);
} Target;

typedef struct {
    char pad[44];
    unsigned uid;
    float params[3], pos[3];
} Event;

extern void mobyGetJointWorldPosition_Metropolis(Moby *, int, float *);
extern Target *vaGuberGetObjectByUID_Metropolis(unsigned);
extern Moby *miniRocketTubeShotCreate_Metropolis(float, float, Moby *, const float *, Moby *, const float *, void *, int);
extern int modeAllowsNetworkedGameplaySystems_Metropolis(void);
extern int vehicleWeaponNetEventCreateForPlayer_Metropolis(void *, int, Moby *, void *, const float *);

static inline void unpack(float *out, const float *src)
{
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    out[3] = 0.0f;
}

void miniRocketTubeCreateShotFromEvent_Metropolis(Moby *moby, Event *event)
{
    Vector start, pos, params;
    State *state = moby->state;
    Moby *target = 0;
    int index;
    int id;
    Moby *shot;

    mobyGetJointWorldPosition_Metropolis(moby, 0, start);
    unpack(pos, event->pos);
    unpack(params, event->params);

    index = -1;
    if (event->uid != 0xffffffff) {
        Target *object = vaGuberGetObjectByUID_Metropolis(event->uid);
        if (object)
            target = object->methods[4](object);
        index = (int)params[1];
    }

    {
        register float z __asm__("$f12") = params[2];
        float x = params[0];
        register void *owner __asm__("$8") = state->player;

        shot = miniRocketTubeShotCreate_Metropolis(z, x, moby, start, target, pos, owner, index);
    }

    id = -1;
    if (modeAllowsNetworkedGameplaySystems_Metropolis())
        id = vehicleWeaponNetEventCreateForPlayer_Metropolis(state->player, 4, shot, state->target, 0);

    if (shot) {
        shot->parent = moby;
        shot->state->event = id;
    }
}
