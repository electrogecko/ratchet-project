// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    float pos[4];
} Moby;

typedef struct {
    char pad[720];
    Moby *body;
} Vehicle;

typedef struct {
    char pad[9508];
    Moby *body;
    Vehicle *vehicle;
    char gap[28];
    int team;
} Player;

typedef struct {
    char pad[556];
    int team;
    char gap[32];
    float range;
    char rest[8];
    float airRange;
} Node;

extern Player *D_002494A0[8];
extern int playerIsActiveOrRecentlyUpdated_Metropolis(Player *);
extern int mobyIsHovershipOwnerOClass107e_Metropolis(Moby *);
extern float vecDistanceSquared_Metropolis(const float *, const float *);
extern int vaCollLineFix_Metropolis(const float *, const float *, int, Moby *, int);

Moby *nodeOrTurretFindPlayerVehicleTarget_Metropolis(void *unused, Node *node, const float *origin)
{
    float range, airRange, best;
    Moby *result;
    int i;
    Vector point;

    if (node->team == -2)
        return 0;

    result = 0;
    range = node->range * node->range;
    airRange = node->airRange * node->airRange;
    best = airRange < range ? range : airRange;

    for (i = 0; i < 8; ++i) {
        Moby *moby;
        float distance, limit;
        int air;

        if (!D_002494A0[i] || D_002494A0[i]->team == node->team ||
            !playerIsActiveOrRecentlyUpdated_Metropolis(D_002494A0[i]))
            continue;
        air = 0;
        moby = D_002494A0[i]->body;
        if (D_002494A0[i]->vehicle) {
            moby = D_002494A0[i]->vehicle->body;
            air = mobyIsHovershipOwnerOClass107e_Metropolis(moby);
        }

        point[0] = moby->pos[0] * (1.0f / 1024);
        point[1] = moby->pos[1] * (1.0f / 1024);
        point[2] = moby->pos[2] * (1.0f / 1024);
        point[3] = 0;
        distance = vecDistanceSquared_Metropolis(origin, point);
        limit = air ? airRange : range;
        if (distance < best && distance < limit &&
            !vaCollLineFix_Metropolis(origin, point, 18, moby, 0)) {
            best = distance;
            result = moby;
        }
    }
    return result;
}
