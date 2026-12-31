// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

struct PlayerMoveSpaceMeasLen;
struct PlayerMoveSpaceSetZ;
struct PlayerMoveSpaceLen;

extern float playerMeasureMovementSpaceVectorLength_Metropolis(struct PlayerMoveSpaceMeasLen *, float *);
extern void playerSetMovementSpaceZ_Metropolis(struct PlayerMoveSpaceSetZ *, float *, float *, float);
extern void playerSetMovementSpaceVectorLength_Metropolis(struct PlayerMoveSpaceLen *, float *, float *, float);

void playerApplyTaper_Metropolis(unsigned char *player, float taper)
{
    float *motion = (float *)(player + 0x190);
    float *position = (float *)(player + 0x120);
    float length = playerMeasureMovementSpaceVectorLength_Metropolis((void *)player, motion);

    if (length > 0.001f) {
        playerSetMovementSpaceZ_Metropolis((void *)player, motion, motion, 0.0f);
        {
            register float value __asm__("$f12") = length - taper;

            if (value < 0.0f)
                value = 0.0f;
            playerSetMovementSpaceVectorLength_Metropolis((void *)player, motion, motion, value);
        }
        storeSumXYZ(position, position, motion);
    } else {
        clearQuadword(motion);
    }
}
