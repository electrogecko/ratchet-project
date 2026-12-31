// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);
extern unsigned long vaGetEffectTex_Metropolis(int);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void matrixMultiply3x3_Metropolis(void *out, const void *left, const void *right);
extern void matrixFromEuler3x3_Metropolis(void *out, const float *angles);
extern float D_002433F0[4][4];

void holoshieldGetEffectTexture_Metropolis(const unsigned char *moby, const float *pos, int texture, int overlay,
        unsigned int color, int mode, float size, float zoom, float zoom2, float angle, float spin, float distance)
{
    Quad quad __attribute__((aligned(16)));
    float matrix[4][4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float rotation[3][4] __attribute__((aligned(16)));
    int i, j;

    quad.texture = vaGetEffectTex_Metropolis(texture);
    quad.state = 0xff9000000260UL;
    quad.flags = 5;
    quad.blend = 0x800000006aUL;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color;
    quad.uv[0][0] = 0;
    quad.uv[0][1] = 0;
    quad.uv[1][0] = 0;
    quad.uv[1][1] = 1;
    quad.uv[2][0] = 1;
    quad.uv[2][1] = 0;
    quad.uv[3][0] = 1;
    quad.uv[3][1] = 1;

    *(UyaQuadword *)matrix[3] = *(const UyaQuadword *)pos;
    *(UyaQuadword *)matrix[0] = *(const UyaQuadword *)(moby + 192);
    *(UyaQuadword *)matrix[1] = *(const UyaQuadword *)(moby + 208);
    *(UyaQuadword *)matrix[2] = *(const UyaQuadword *)(moby + 224);

    if (angle != 0.0f) {
        *(UyaQuadword *)offset = 0;
        offset[0] = angle;
        matrixFromEuler3x3_Metropolis(rotation, offset);
        matrixMultiply3x3_Metropolis(matrix, matrix, rotation);
    }

    for (j = 0; j < 4; ++j) {
        float scale = 1.f / zoom;
        float u = quad.uv[j][0] - .5f;
        float v = quad.uv[j][1] - .5f;
        quad.uv[j][0] = u * scale + .5f;
        quad.uv[j][1] = v * scale + .5f;
    }

    vecScale_Metropolis(offset, matrix[0], distance);
    addLoadedOffset(matrix[3], matrix[3], offset);

    for (i = 0; i < 4; i++) {
        vecScale_Metropolis(quad.pos[i], D_002433F0[i], size);
        vecTransformByMatrix4_Metropolis(quad.pos[i], quad.pos[i], matrix);
    }
    vaVU0_addGSRegister_Metropolis(71, 0x51001);
    vaFastDrawQuadReal_Metropolis(&quad, 0, 0);

    quad.texture = vaGetEffectTex_Metropolis(overlay);
    __asm__ ("" : "+r"(mode));
    if (mode)
        quad.blend = 0x8000000054UL;
    else
        quad.blend = 0x8000000058UL;
    quad.uv[0][0] = 0;
    quad.uv[0][1] = 0;
    quad.uv[1][0] = 0;
    quad.uv[1][1] = 1;
    quad.uv[2][0] = 1;
    quad.uv[2][1] = 0;
    quad.uv[3][0] = 1;
    quad.uv[3][1] = 1;

    for (i = 0; i < 4; ++i) {
        float scale, u, v;
        register float radians __asm__("$f12") = spin;

        u = quad.uv[i][0];
        v = quad.uv[i][1];
        /* The overlay recomputes its reciprocal for every vertex. */
        __asm__ volatile ("div.s %0,%1,%2" : "=f"(scale)
                          : "f"(1.f), "f"(zoom2), "f"(v), "f"(radians));
        u -= .5f;
        v -= .5f;
        __asm__ ("" : "+f"(radians) : "f"(u));
        quad.uv[i][0] = (u * vaFastCosf_Metropolis(radians)
                         - v * vaFastSinf_Metropolis(spin)) * scale + .5f;
        quad.uv[i][1] = (v * vaFastCosf_Metropolis(spin)
                         + u * vaFastSinf_Metropolis(spin)) * scale + .5f;
    }
    vaFastDrawQuadReal_Metropolis(&quad, 0, 0);
    vaVU0_addGSRegister_Metropolis(71, 0x5360b);
}
