/* shelf-compile-profile: opt_stack_nosplit_ps2eeas */

#include "uya_overlay_types.h"
extern void playerRefreshIdealThrustFromPad_Metropolis(unsigned char *p, int arg, float scale);
extern float g_playerWalkThrustBase;
#define P_IDEAL_THRUST 0x0FB0
#define P_THRUST_MUL   0x2468

void playerRefreshIdealThrustForWalk_Metropolis(unsigned char *p)
{
    playerRefreshIdealThrustFromPad_Metropolis(p, 0, 1.0f);

    if (!(0.0f < *(float *)(p + P_IDEAL_THRUST))) {
        return;
    }
    *(float *)(p + P_IDEAL_THRUST) =
        g_playerWalkThrustBase * (1.0f / 60.0f) * *(float *)(p + P_THRUST_MUL);
}
