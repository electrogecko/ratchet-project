// shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas

#include "metropolis_quadword.h"

extern void matrixFromEuler3x3_Metropolis(float *matrix, const float *angles);
extern void aimPoseUpdateFromDirectionVectors_Metropolis(float *pose, float *a, float *b);
extern void vecFromSphericalAngles_Metropolis(float radius, float azimuth, float elevation, float *out);

void aimPoseInitFromAnglesAndVector_Metropolis(float *pose, const float *direction, float yaw, float pitch)
{
    float v[3][4] __attribute__((aligned(16)));

    *(UyaQuadword *)v[0] = 0;
    pose[17] = 0;
    clearQuadword(pose + 40);
    pose[25] = 0;
    pose[32] = 0;
    pose[35] = 0;
    pose[44] = 0;
    v[0][1] = pitch;
    v[0][2] = yaw;
    pose[16] = yaw;
    pose[24] = pitch;
    matrixFromEuler3x3_Metropolis(pose, v[0]);

    {
        /* ProDG uses v1 for the first aligned direction load. */
        register UyaQuadword saved __asm__("$3") = *(const UyaQuadword *)direction;
        *(UyaQuadword *)(pose + 12) = saved;
    }
    *(UyaQuadword *)(pose + 80) = *(const UyaQuadword *)direction;
    *(UyaQuadword *)v[1] = *(UyaQuadword *)v[2] = *(const UyaQuadword *)direction;
    aimPoseUpdateFromDirectionVectors_Metropolis(pose, v[1], v[2]);

    if (pose[24] > pose[45])
        pose[24] = pose[45];
    else if (pose[24] < pose[46])
        pose[24] = pose[46];
    vecFromSphericalAngles_Metropolis(1.0f, pose[16], -pose[24], pose + 60);
}
