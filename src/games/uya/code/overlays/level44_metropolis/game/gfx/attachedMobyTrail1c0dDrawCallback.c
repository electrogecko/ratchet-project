// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_effect_quad.h"

extern int randomIntMod_Metropolis(int limit);
extern void vaSetupEffectTex_Metropolis(unsigned char *quad, int texture, int mode, unsigned long alpha);
extern void matrixFromEuler3x3_Metropolis(void *matrix, const float *angles);
extern void attachedMobyTrail1c0dResolveCorner_Metropolis(const float *base, const void *matrix,
    float *out, float x, float y, float z);

void attachedMobyTrail1c0dDrawCallback_Metropolis(unsigned char *moby)
{
    Quad q __attribute__((aligned(16)));
    float matrix[3][4] __attribute__((aligned(16)));
    unsigned char *state = *(unsigned char **)(moby + 104);
    int i;

    for (i = 0; i < state[978] && i < 10; i++) {
        unsigned color;
        int odd = i % 2;

        q.uv[0][0] = 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = 0.0f;
        q.uv[1][1] = 1.0f;
        q.uv[2][0] = 1.0f;
        q.uv[2][1] = 0.0f;
        q.uv[3][0] = 1.0f;
        q.uv[3][1] = 1.0f;

        switch (state[976]) {
        case 1:
            color = *(unsigned *)(state + 1004);
            break;
        case 2:
            color = odd ? 0x7f00e7b9 : 0x7f297e38;
            break;
        case 3:
            /* Advance the RNG even though this mode uses a fixed tint. */
            randomIntMod_Metropolis(2);
            color = 0x7f54f6d9;
            break;
        default:
            color = 0x7f808080;
            break;
        }
        color &= 0xffffff;
        color += ((unsigned)state[85 + i * 96] << 24);
        q.color[0] = q.color[1] = q.color[2] = q.color[3] = color;

        vaSetupEffectTex_Metropolis((unsigned char *)&q, odd ? *(short *)(state + 964) : *(short *)(state + 966), 0, 128);
        matrixFromEuler3x3_Metropolis(matrix, (float *)(state + i * 96 + 64));
        attachedMobyTrail1c0dResolveCorner_Metropolis((const float *)(state + i * 96), matrix, q.pos[0],
            0.0f, *(float *)(state + 984), -*(float *)(state + 988));
        attachedMobyTrail1c0dResolveCorner_Metropolis((const float *)(state + i * 96), matrix, q.pos[1],
            0.0f, *(float *)(state + 984), *(float *)(state + 988));
        attachedMobyTrail1c0dResolveCorner_Metropolis((const float *)(state + i * 96), matrix, q.pos[2],
            0.0f, -*(float *)(state + 984), -*(float *)(state + 988));
        attachedMobyTrail1c0dResolveCorner_Metropolis((const float *)(state + i * 96), matrix, q.pos[3],
            0.0f, -*(float *)(state + 984), *(float *)(state + 988));
        vaFastDrawQuadReal_Metropolis(&q, 0, 0);
    }
}
