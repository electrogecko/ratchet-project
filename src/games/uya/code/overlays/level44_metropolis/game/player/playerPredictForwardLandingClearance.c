// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pad[10], position;
    float pad1[2], yaw;
    char pad2[132];
    Vector motion;
    char pad3[84];
    float speed;
    char pad4[76];
    float radius;
    char pad5[6158];
    unsigned char space;
    char pad6[2845];
    void *moby;
} Player;

extern float D_0025BA00[];
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAbsDelta_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern int vaCollLineFix_Metropolis(float *, float *, int, void *, int);

int playerPredictForwardLandingClearance_Metropolis(Player *player)
{
    Vector start, end;
    float delta;

    if (player->space == 2 || player->speed < player->radius / 20.0f)
        return 0;
    if (angleAbsDelta_Metropolis(vaFastArcTan_Metropolis(player->motion[0], player->motion[1]), player->yaw) > 0.52359879f)
        return 0;

    *(UyaQuadword *)start = *(UyaQuadword *)player->position;
    start[0] += vaFastCosf_Metropolis(player->yaw) * (player->radius * 0.75f);
    start[1] += vaFastSinf_Metropolis(player->yaw) * (player->radius * 0.75f);
    /* Copy the original height before raising the ray origin. */
    *(UyaQuadword *)end = *(UyaQuadword *)start;
    start[2] += 0.47f;
    end[2] -= 1.0f;
    if (vaCollLineFix_Metropolis(start, end, 2, player->moby, 0)) {
        delta = D_0025BA00[10] - player->position[2];
        if (delta < 0.37f && delta > -1.0f)
            return 1;
    }
    return 0;
}
