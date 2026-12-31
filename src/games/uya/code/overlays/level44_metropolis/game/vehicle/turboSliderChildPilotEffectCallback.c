// shelf-compile-profile: g8_opt_stack_indexfloat_ps2eeas_g0

#include "metropolis_pilot_effect.h"

void turboSliderChildPilotEffectCallback_Metropolis(unsigned char *child)
{
    unsigned char *state = *(unsigned char **)(child + 104);
    unsigned char *player = *(unsigned char **)(*(unsigned char **)(state + 1744) + 728);
    int camera;

    if (player && player[6676]) {
        playerPlaySound_Metropolis(18, *(void **)(player + 9524));
        PILOT_EFFECT(player[9417], 24, 0.3f, 0.1f, 0.01f);
    }

    player = *(unsigned char **)(*(unsigned char **)(state + 1744) + 732);
    camera = -1;
    if (player && player[6676]) {
        playerPlaySound_Metropolis(18, *(void **)(player + 9524));
        camera = player[9417];
    }
    if (camera >= 0)
        PILOT_EFFECT(camera, 24, 0.3f, 0.1f, 0.01f);
}
