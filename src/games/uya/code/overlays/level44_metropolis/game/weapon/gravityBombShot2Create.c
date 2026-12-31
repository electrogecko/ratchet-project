// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaMobyCreateFunc_Metropolis(int oClass, int bytes);
extern void matrixFromEuler3x3_Metropolis(float *matrix, const float *angles);
extern void matrixInitIdentity3x3_Metropolis(float *matrix);
extern void vecCross_Metropolis(float *dst, const float *a, const float *b);
extern void matrixBuildRotation3x3FromVector_Metropolis(const float *rotation, float *matrix);
extern void matrixMultiply3x3_Metropolis(void *out, const void *left, const void *right);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecDot3_Metropolis(const float *a, const float *b);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);

unsigned char *gravityBombShot2Create_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity, int arg,
    unsigned char *owner, const float *direction)
{
    float rotation[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    float temp[12] __attribute__((aligned(16)));
    unsigned char *moby = vaMobyCreateFunc_Metropolis(0x108F, 128);

    if (moby) {
        unsigned char *state;
        float *matrix;
        float *forward;
        float angle;
        int full = 255;

        moby[0x20] = 0;
        *(unsigned short *)(moby + 0x34) |= 0x100;
        *(short *)(moby + 0x32) = full;
        moby[0x30] = full;
        state = *(unsigned char **)(moby + 0x68);
        *(UyaQuadword *)(moby + 0x10) = *position;
        *(UyaQuadword *)state = *velocity;
        *(UyaQuadword *)(state + 64) = *(const UyaQuadword *)direction;
        *(int *)(state + 44) = arg;
        *(void **)(state + 48) = owner;

        /* Retail reads the owner word before checking for a missing owner. */
        *(int *)(moby + 144) = *(int *)owner;
        if (owner) {
            *(void **)(moby + 184) = *(void **)(owner + 9508);
            matrixFromEuler3x3_Metropolis((float *)(moby + 192),
                                          (float *)(*(unsigned char **)(owner + 9508) + 240));
        } else {
            *(void **)(moby + 184) = 0;
            matrixInitIdentity3x3_Metropolis((float *)(moby + 192));
        }
        vecNormalizeToLength_Metropolis(normal, direction, -1.0f);
        forward = (float *)(moby + 224);
        vecCross_Metropolis(axis, forward, normal);
        angle = vecDot3_Metropolis(forward, normal) * 0.5f;
        vecScale_Metropolis(rotation, axis, vaFastSinf_Metropolis(angle));
        rotation[3] = vaFastCosf_Metropolis(angle);
        matrixBuildRotation3x3FromVector_Metropolis(rotation, temp);
        matrix = (float *)(moby + 192);
        matrixMultiply3x3_Metropolis(matrix, temp, matrix);
    }
    return moby;
}
