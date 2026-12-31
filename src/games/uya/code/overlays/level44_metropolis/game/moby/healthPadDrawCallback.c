// shelf-compile-profile: g32_opt_stack_vu0_padcursors_ps2eeas_g32
// shelf-hoist-only: D_001DC450 D_001DC454 D_001DC458 D_001DC45C D_001DC460 D_001DC468 D_001DC470 D_001DC490 D_001DC498

#include "metropolis_pad_draw.h"

extern int D_001DC450, D_001DC454, D_001DC458, D_001DC45C, D_001DC460;
extern unsigned int D_001DC468[2];
extern float D_001DC470[4][2], D_00247D04[4][2];
extern float D_001DC490, D_001DC498, D_00248058;
extern void matrixCopy3x3To4x4_Metropolis(void *, void *);
extern unsigned long vaGetEffectTex_Metropolis(int);
extern unsigned int vaColorLerpFunc_Metropolis(unsigned int, unsigned int, float);
extern void matrixFromEuler3x3_Metropolis(void *, float *);
extern void renderDrawEffectTexTransformedStrip_Metropolis(Quad *, int, void *, int, void *);

void healthPadDrawCallback_Metropolis(Moby *moby)
{
    Quad q[4] __attribute__((aligned(16)));
    Vector matrix[4], step[3], angles;
    float *height = moby->height;
    float fade, radius, z;
    Quad *quad;
    int i, j;

    matrixCopy3x3To4x4_Metropolis(matrix, moby->matrix);
    *(UyaQuadword *)matrix[3] = *(UyaQuadword *)moby->pos;
    for (i = 0; i < 4; i++) {
        quad = &q[i];
        quad->texture = vaGetEffectTex_Metropolis(D_001DC460);
        quad->state = 0xff9000000260UL;
        quad->flags = 0;
        quad->blend = (long)D_001DC450 | (long)D_001DC454 << 2 |
            (long)D_001DC458 << 4 | (long)D_001DC45C << 6 | 0x8000000000UL;
    }

    radius = 0.15f;
    fade = (0.85f - *height) * 2.f;
    if (fade > 1.f)
        fade = 1.f;
    else if (fade < 0.f)
        fade = 0.f;

    z = *height;
    if (z < 1.15f) {
        float size = 1.15f - z;
        float amount;

        if (size < 0.f)
            size = 0.f;
        amount = (0.2f - z) / 0.2f;
        if (amount < 0.f)
            amount = 0.f;
        D_00248058 = amount;
        radius = size + 0.15f;
    }

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            q[i].uv[j][0] = D_001DC470[j][0];
            q[i].uv[j][1] = D_00247D04[j][0];
            q[i].color[j] = D_001DC468[i ? 1 : 0];
            q[i].color[j] = vaColorLerpFunc_Metropolis(
                q[i].color[j] & 0xffffff, q[i].color[j], fade);

            __asm__ ("sqc2 $vf0,%0" : "=m"(*(UyaQuadword *)q[i].pos[j]));
            q[i].pos[j][0] = *height + (i ? 0.01f : 0.f);
            if (j & 1) {
                switch (i) {
                case 0:
                    q[0].pos[j][2] += D_001DC490 + radius;
                    break;
                case 1:
                    ((Point *)q[1].pos)[j].z += D_001DC490 + D_001DC498;
                    break;
                case 2:
                    ((Point *)q[2].pos)[j].z += D_001DC490 - radius * 0.8f + D_001DC498;
                    break;
                case 3:
                    ((Point *)q[3].pos)[j].z += D_001DC490 + radius * 0.8f + D_001DC498;
                    break;
                }
            } else {
                switch (i) {
                case 0:
                    q[0].pos[j][2] += D_001DC490 - radius;
                    break;
                case 1:
                    ((Point *)q[1].pos)[j].z += D_001DC490 - D_001DC498;
                    break;
                case 2:
                    ((Point *)q[2].pos)[j].z += D_001DC490 - radius * 0.8f - D_001DC498;
                    break;
                case 3:
                    ((Point *)q[3].pos)[j].z += D_001DC490 + radius * 0.8f - D_001DC498;
                    break;
                }
            }
        }
    }

    *(UyaQuadword *)angles = 0;
    angles[2] = 0.19634955f;
    matrixFromEuler3x3_Metropolis(step, angles);
    renderDrawEffectTexTransformedStrip_Metropolis(q, 4, step, 32, matrix);
}
