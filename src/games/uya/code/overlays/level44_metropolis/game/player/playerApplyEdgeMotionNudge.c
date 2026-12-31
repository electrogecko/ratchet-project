// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pad[18], motion;
    char pad1[24];
    float speed;
    char pad2[116];
    Vector contact;
    char pad3[70];
    unsigned char valid;
    char pad4[149];
    float distance;
    char pad5[46];
    short grounded;
} Player;

extern float vecLength3_Metropolis(float *);
extern float vaFastArcTan_Metropolis(float, float);
extern void func_13D528(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);

void playerApplyEdgeMotionNudge_Metropolis(Player *player)
{
    Vector horizontal;
    float angle, length;

    if (player->grounded && player->distance < 0.15f && player->speed > 0.0f &&
        player->valid && player->contact[2] > 0.0f) {
        angle = vaFastArcTan_Metropolis(player->contact[2], vecLength3_Metropolis(player->contact));
        if (angle >= 0.87266463f) {
            *(UyaQuadword *)horizontal = *(UyaQuadword *)player->contact;
            horizontal[2] = 0.0f;
            func_13D528(horizontal, horizontal);

            length = -player->motion[0] * horizontal[0] - player->motion[1] * horizontal[1];
            if (length > 0.0f) {
                vecScale_Metropolis(horizontal, horizontal, length);
                addOffset(player->motion, player->motion, horizontal);
                player->motion[2] -= 0.030000001f;
            }
        }
    }
}
