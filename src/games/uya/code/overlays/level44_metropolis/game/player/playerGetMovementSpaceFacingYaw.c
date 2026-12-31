// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pad[11], angles, pad1[23], normal;
} Player;

extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void matrixFromEuler4x4_Metropolis(float *, const float *);
extern void vecTransformByMatrix4_Metropolis(float *, const float *, const float *);
extern float vaFastArcTan_Metropolis(float, float);

float playerGetMovementSpaceFacingYaw_Metropolis(Player *player)
{
    float matrix[16] __attribute__((aligned(16)));
    Vector forward, yaw, pitch, normal;

    forward[0] = vaFastCosf_Metropolis(0.0f);
    forward[1] = vaFastSinf_Metropolis(0.0f);
    forward[2] = 0.0f;
    matrixFromEuler4x4_Metropolis(matrix, player->angles);
    vecTransformByMatrix4_Metropolis(forward, forward, matrix);

    if (player->normal[0] != 0.0f || player->normal[1] != 0.0f) {
        *(UyaQuadword *)normal = *(UyaQuadword *)player->normal;
        clearQuadword(yaw);
        clearQuadword(pitch);
        yaw[2] = -vaFastArcTan_Metropolis(player->normal[0], player->normal[1]);
        matrixFromEuler4x4_Metropolis(matrix, yaw);
        vecTransformByMatrix4_Metropolis(forward, forward, matrix);
        vecTransformByMatrix4_Metropolis(normal, normal, matrix);
        pitch[1] = -vaFastArcTan_Metropolis(normal[2], normal[0]);
        matrixFromEuler4x4_Metropolis(matrix, pitch);
        vecTransformByMatrix4_Metropolis(forward, forward, matrix);
        yaw[2] = -yaw[2];
        matrixFromEuler4x4_Metropolis(matrix, yaw);
        vecTransformByMatrix4_Metropolis(forward, forward, matrix);
    }

    return vaFastArcTan_Metropolis(forward[0], forward[1]);
}
