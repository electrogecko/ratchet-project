// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef unsigned char u8;
typedef struct {
    char pad[160];
    float pos[4];
    char pad1[6500];
    u8 local, pad2[2740], view, pad3[126];
    int team;
} Player;

extern Player *D_002494A0[8];
extern struct { int pad[128], threats, targets, support; } D_0034F2E0;
extern float vecDistanceSquared_Metropolis(float *, float *);

void playerAccumulateNearbyPlayerRelationCounters_Metropolis(Player *player)
{
    int i, friends = 0, danger = 0;

    for (i = 0; i < 8; ++i) {
        Player *other = D_002494A0[i];
        float dist;

        if (!other || other == player)
            continue;
        dist = vecDistanceSquared_Metropolis(player->pos, other->pos);
        if (D_002494A0[i]->team != player->team) {
            if (other->local && !other->view && dist < 5.0625f) {
                ++D_0034F2E0.targets;
            } else if (player->local && !player->view && dist < 2.25f) {
                ++D_0034F2E0.threats;
                danger = 1;
            }
        } else if (dist < 6.25f) {
            ++friends;
        }
    }

    if (danger && friends > 0)
        ++D_0034F2E0.support;
}
