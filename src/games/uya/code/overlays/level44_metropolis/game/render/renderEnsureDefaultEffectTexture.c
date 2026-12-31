// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g64
// shelf-hoist-only: D_001D6E40

#include "metropolis_quadword.h"

typedef unsigned long u64;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector points[4];
    unsigned colors[4];
    float uv[4][2];
    u64 mode, texture, blend, flags;
} Quad;
typedef struct {
    Vector normal;
    Vector nextPosition;
} Entry;
extern int D_002480E0;
extern Vector D_001D6E40[4];
extern Entry D_0025B090[];
extern u64 vaGetEffectTex_Metropolis(int);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void vaFastDrawQuadReal_Metropolis(void *, int, int);

void renderEnsureDefaultEffectTexture_Metropolis(void)
{
    Quad q;
    Vector n;
    int i, j, k;

    if (!D_002480E0)
        return;

    q.texture = vaGetEffectTex_Metropolis(0);
    q.blend = 0xff9000000260UL;
    q.mode = 5;
    q.flags = 0x8000000044UL;

    for (k = 0; k < 4; k++) {
        q.uv[k][0] = D_001D6E40[k][2];
        q.uv[k][1] = D_001D6E40[k][3];
        q.colors[k] = 0x40808080;
    }

    for (i = 0; i < D_002480E0; i++) {
        float *pos;
        float size;
        *(UyaQuadword *)n = *(UyaQuadword *)D_0025B090[i].normal;
        vecNormalizeToLength_Metropolis(n, n, 1.0f);
        /* The symbol points at the normal. Position and scale are
         * stored in the preceding quadword of each record. */
        pos = (float *)((char *)&D_0025B090[i] - 16);
        size = pos[3];

        for (j = 0; j < 4; j++) {
            float x = D_001D6E40[j][0], y = D_001D6E40[j][1];
            float dot = x * n[0] + y * n[1];
            float *p = q.points[j];
            *(UyaQuadword *)p = *(UyaQuadword *)pos;
            p[0] += (x - n[0] * dot) * size;
            p[1] += (y - n[1] * dot) * size;
            p[2] -= n[2] * dot * size;
        }
        vaFastDrawQuadReal_Metropolis(&q, 0, 0);
    }
}
