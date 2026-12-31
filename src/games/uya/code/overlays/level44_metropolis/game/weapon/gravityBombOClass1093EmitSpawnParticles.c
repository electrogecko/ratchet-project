// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DBA80 D_001DBA84 D_001DBA88

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad[9120];
    Vector pos;
} Player;

extern float D_001DBA80, D_001DBA84, D_001DBA88;
extern float vaFastArcTan_Metropolis(float, float);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern u8 *vaPartType2cSpawnFadeScaleLifetime_Metropolis(const UyaQuadword *, const float *, int, int, int, int, float, float, float, float, float);

void gravityBombOClass1093EmitSpawnParticles_Metropolis(float *origin, Player *player)
{
    Vector delta, probe, velocity, pos;
    float distance, angle;
    int count = 15;
    int i;

    storeLoadedDifferenceXYZ(delta, player->pos, origin);
    angle = vaFastArcTan_Metropolis(delta[0], delta[1]);
    *(UyaQuadword *)probe = *(UyaQuadword *)origin;
    probe[3] = 0.5f;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(probe, &distance, D_001DBA88) > 0) {
        if (distance < D_001DBA80 * D_001DBA80)
            count = 15;
        else if (distance < D_001DBA84 * D_001DBA84)
            count = 10;
        else
            count = 5;
    } else {
        count = 0;
    }

    for (i = 0; i < count; ++i) {
        float speed = randomFloatRange_Metropolis(0.5f, 1.0f);
        int step = (int)randomSignedFloatRange_Metropolis(1.0f, 2.0f);
        float pitch, yaw, size;
        float factor;

        /* Preserve the extra random draw before the two angles. */
        randomFloatRange_Metropolis(0.05f, 0.2f);
        factor = 210000.0f;
        pitch = randomFloatRange_Metropolis(0.0f, 1.39626336f);
        yaw = angleAddWrapPi_Metropolis(angle, randomSignedFloatRange_Metropolis(0.0f, 1.39626336f));
        vecFromSphericalAngles_Metropolis(velocity, speed * (1.0f / 60.0f), yaw, pitch);

        pos[0] = origin[0] + randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        pos[1] = origin[1] + randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        pos[2] = origin[2] + randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        size = randomFloatRange_Metropolis(0.05f, 0.2f);
        size *= factor;
        vaPartType2cSpawnFadeScaleLifetime_Metropolis((UyaQuadword *)pos, velocity,
            30, 127, 0x7f7f7f, step, size, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
