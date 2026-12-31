// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef struct {
    unsigned char bytes[0x2B8];
    float value2B8;
    unsigned char reserved[12];
    float value2C8;
    unsigned char tail[0x194];
} Camera;

extern Camera D_24A040[];
extern void cameraSetContextMode1AndClearFlag_Metropolis(int player);
extern void matrixFromEuler4x4_Metropolis(float *matrix, const float *angles);
extern void matrixCopy3x3_Metropolis(void *out, const float *matrix);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

void cameraSetPlayerModeRequest_Metropolis(int player, int mode)
{
    unsigned char *cam = D_24A040[player].bytes;
    unsigned char *state = *(unsigned char **)(cam + 0x50);
    float up[4] __attribute__((aligned(16)));
    float back[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));

    cameraSetContextMode1AndClearFlag_Metropolis(player);
    switch (mode) {
    case 0:
        matrixFromEuler4x4_Metropolis(matrix, (float *)(cam + 0x1A0));
        matrixCopy3x3_Metropolis(state, matrix);
        vecNormalizeToLength_Metropolis(back, matrix, -1.0f);
        vecNormalizeToLength_Metropolis(up, matrix + 8, 1.2f);
        addLoadedOffset((float *)(state + 0x30), (float *)(cam + 0x190), up);
        addLoadedOffset((float *)(state + 0x30), (float *)(state + 0x30), back);
        *(short *)(*(unsigned char **)(cam + 0x50) + 0x8A) = 1;
        break;
    case 1:
        *(short *)(state + 0x7E) = 3;
        break;
    case 2: {
        Camera *target = &D_24A040[player];

        cam[0x2A3] = 0;
        *(short *)(state + 0x7E) = 2;
        target->value2C8 = 0.018f;
        target->value2B8 = 0.018f;
        break;
    }
    case 3:
        *(short *)(state + 0x7E) = 4;
        break;
    case 4: {
        Camera *target = &D_24A040[player];

        cam[0x2A3] = 0;
        *(short *)(state + 0x7E) = 5;
        target->value2C8 = 0.018f;
        target->value2B8 = 0.018f;
        break;
    }
    }
}
