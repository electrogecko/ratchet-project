// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DC1C0 D_001DC1C4 D_001DC1C8 D_001DC1CC D_001DC1D0

#include "metropolis_vector.h"
#include "metropolis_effect_quad.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { float x, y, z; } Vertex;
typedef unsigned char u8;

extern Vertex D_003962A0[];
extern int D_001DC1C0, D_00241298;
extern float D_001DC1C4, D_001DC1C8, D_001DC1CC;
extern unsigned D_001DC1D0;
extern float D_0024A040[][280];
extern Vector D_0039A6F0[], D_0039C220[];
extern float D_0039B910[][2];
extern short D_0039C820[][4];
extern unsigned long vaGetEffectTex_Metropolis(int);
extern void vaVU0_addGSRegister_Metropolis(unsigned, unsigned long);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void vecScale_Metropolis(float *, const float *, float);
extern void vecCross_Metropolis(float *, const float *, const float *);
extern void vaDrawStripInit_Metropolis(void);
extern void vecTransformByMatrix4_Metropolis(float *, const float *, const void *);
extern void vaFastDrawStrip_Metropolis(int, Vertex *, unsigned *, float (*)[2], int);

void shieldEffectDrawShellVisuals_Metropolis(u8 *moby)
{
    Quad q;
    Vector matrix[4], diff, up, point;
    unsigned colors[290];
    u8 *p = *(u8 **)(moby + 104);
    Vertex *out = D_003962A0;
    unsigned *color;
    Vector *v;
    float inner, outer;
    register int remaining __asm__("$19") = 289;
    int i, j;
    unsigned *first;

    q.texture = vaGetEffectTex_Metropolis(D_001DC1C0);
    q.state = 0xff9000000260UL;
    q.blend = 0x8000000044UL;
    q.flags = 0;
    vaVU0_addGSRegister_Metropolis(71, 0x53001);

    *(UyaQuadword *)matrix[3] = *(UyaQuadword *)(p + 48);
    matrix[3][3] = 1.f;
    storeLoadedDifferenceXYZ(diff, D_0024A040[D_00241298], matrix[3]);
    vecNormalizeToLength_Metropolis(matrix[0], diff, 1.f);
    vecScale_Metropolis(up, (float *)(*(u8 **)(p + 64) + 592), -1.f);
    vecCross_Metropolis(matrix[1], matrix[0], up);
    vecNormalizeToLength_Metropolis(matrix[1], matrix[1], 1.f);
    vecCross_Metropolis(matrix[2], matrix[1], matrix[0]);
    vecScale_Metropolis(matrix[0], matrix[0], D_001DC1C4);
    vecScale_Metropolis(matrix[1], matrix[1], D_001DC1C4);
    vecScale_Metropolis(matrix[2], matrix[2], D_001DC1C4);

    q.color[0] = q.color[1] = q.color[2] = q.color[3] =
        D_001DC1D0 | *(unsigned *)(p + 8);
    vaVU0_addGSRegister_Metropolis(6, vaGetEffectTex_Metropolis(D_001DC1C0));
    vaVU0_addGSRegister_Metropolis(66, 0x8000000044UL);
    vaVU0_addGSRegister_Metropolis(8, 0);
    vaVU0_addGSRegister_Metropolis(20, 0xff9000000260UL);
    vaVU0_addGSRegister_Metropolis(74, 0);
    vaDrawStripInit_Metropolis();

    /* The strips overlap by two vertices at the first seam and one at the second. */
    first = colors;
    color = first;
    v = D_0039A6F0;
    do {
        vecTransformByMatrix4_Metropolis(point, *v++, matrix);
        {
            register float x __asm__("$f0") = point[0];
            register float y __asm__("$f1") = point[1];
            register float z __asm__("$f2") = point[2];

            out->x = x;
            out->y = y;
            out->z = z;
        }
        *color++ = q.color[0];
        out++;
    } while (--remaining >= 0);

    vaFastDrawStrip_Metropolis(148, D_003962A0, first, D_0039B910, 1);
    vaFastDrawStrip_Metropolis(109, D_003962A0 + 146, colors + 146, D_0039B910 + 146, 1);
    vaFastDrawStrip_Metropolis(36, D_003962A0 + 254, colors + 254, D_0039B910 + 254, 1);

    q.texture = vaGetEffectTex_Metropolis(11);
    q.blend = 0x8000000048UL;
    inner = D_001DC1C8;
    outer = inner * D_001DC1CC;
    q.color[0] = q.color[1] = *(unsigned *)(p + 8) | 0x40000000;
    q.color[2] = q.color[3] = 0;

    for (i = 0; i < 32; i++) {
        for (j = 0; j < 4; j++) {
            int index = D_0039C820[i][j];

            if (j >= 2)
                vecScale_Metropolis(q.pos[j], D_0039C220[index], outer);
            else
                vecScale_Metropolis(q.pos[j], D_0039C220[index], inner);
        }

        q.uv[0][0] = .5f;
        q.uv[0][1] = .5f;
        q.uv[1][0] = .5f;
        q.uv[1][1] = .5f;
        q.uv[2][0] = .5f;
        q.uv[2][1] = 1.f;
        q.uv[3][0] = .5f;
        q.uv[3][1] = 1.f;
        vaFastDrawQuadReal_Metropolis(&q, matrix, 0);
    }
}
