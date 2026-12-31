// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#include "metropolis_quadword.h"

extern void matrixFromEuler4x4_Metropolis(float *matrix, const float *angles);
extern void matrixCopy3x3_Metropolis(float *dest, const float *src);

void cameraResetScriptedModeToFollow_Metropolis(unsigned char *camera)
{
    float matrix[16] __attribute__((aligned(16)));
    unsigned char *state;
    unsigned char *follow;
    unsigned char *tracking;

    *(int *)(*(unsigned char **)(camera + 0x70) + 0xC0) = 4;
    state = *(unsigned char **)(camera + 0x70);
    follow = state + 0x30;
    *(short *)(follow + 0x2C) = 1;
    *(float *)(follow + 0x24) = 0.3f;
    *(float *)(follow + 0x28) = 1.0f;
    *(float *)(follow + 0x20) = 0.05f;
    clearQuadword(state + 0x30);

    tracking = *(unsigned char **)(camera + 0x70);
    clearQuadword(tracking);
    *(float *)(tracking + 0x18) = 1.0f;
    *(float *)(tracking + 0x10) = 0.3f;
    *(short *)(tracking + 0x1C) = 1;
    *(float *)(tracking + 0x14) = 0.3f;

    matrixFromEuler4x4_Metropolis(matrix, (float *)(camera + 0x40));
    matrixCopy3x3_Metropolis((float *)camera, matrix);
    *(short *)(camera + 0x7E) = 0;
}
