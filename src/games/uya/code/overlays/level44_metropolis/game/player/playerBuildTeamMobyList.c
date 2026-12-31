// shelf-compile-profile: g32_opt_stack_eeas_loop6_g32

typedef struct Moby Moby;
typedef struct {
    char pad[624];
    Moby *child;
} Link;
struct Moby {
    char pad[104];
    Link *link;
    char pad1[62];
    short oClass;
};
typedef struct {
    char pad[720];
    Moby *moby;
} Vehicle;

typedef struct {
    char pad[9508];
    Moby *moby;
    Vehicle *vehicle;
    char pad1[28];
    int team;
} Player;

typedef struct {
    char pad[24];
    int team;
    Moby *moby;
    char pad1[17];
    unsigned char active;
    char pad2[18];
} Entry;

extern Player *D_002494A0[8];
extern Entry D_00337360[];
extern Moby *D_002F76C0[];

Moby **func_0050B230(Player *player)
{
    int team = player->team;
    int n = 0, i, j;

    for (i = 0; i < 8; ++i) {
        Player *other = D_002494A0[i];

        if (other && other->team == team) {
            if (other->vehicle)
                D_002F76C0[n++] = other->vehicle->moby;
            else
                D_002F76C0[n++] = other->moby;
        }
    }

    for (j = 0; j < 50; ++j) {
        if (D_00337360[j].active == 1 && D_00337360[j].team == team && D_00337360[j].moby) {
            Moby *moby = D_00337360[j].moby;
            D_002F76C0[n++] = moby;
            if (moby->oClass == 0x109f && moby->link && moby->link->child &&
                moby->link->child->oClass == 0x109e)
                D_002F76C0[n++] = moby->link->child;
        }
    }

    D_002F76C0[n++] = player->moby;
    if (player->vehicle) {
        D_002F76C0[n++] = player->vehicle->moby;
        D_002F76C0[n] = 0;
    } else {
        D_002F76C0[n] = 0;
    }

    return D_002F76C0;
}
