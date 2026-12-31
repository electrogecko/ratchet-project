// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern void vaVU0_addGSRegister_Metropolis(unsigned reg, unsigned long value);
extern void renderDrawSolidRect_Metropolis(int x0, int x1, int y0, int y1, unsigned long color);
extern void n60StormShotDrawEffectTexPass_Metropolis(float *position, int id, float size,
    float alpha, float x, float y, float z, int mode);
extern void effectMotionGetMovementAxisVector_Metropolis(void *unused, float *axis, int positive);
extern void vaSetupEffectTex_Metropolis(unsigned char *quad, int id, int mode, unsigned long alpha);
extern short D_00228700[];
extern int D_00241298;
extern float D_0024A040[][280];

void n60StormShotDrawVisuals_Metropolis(unsigned char *moby)
{
    unsigned char *state = *(unsigned char **)(moby + 104);

    if (*(short *)(state + 26) && *(short *)(state + 18) - *(short *)(state + 16) < 2 && *(short *)(state + 20)) {
        vaVU0_addGSRegister_Metropolis(66, 72);
        renderDrawSolidRect_Metropolis(0, D_00228700[169], 0, D_00228700[168], (int)0x80808080);
    }

    if (*(short *)(state + 24)) {
        int age = *(short *)(state + 18) - *(short *)(state + 16);
        if (age < 10) {
            float t = age / 10.0f;
            float size = *(float *)state + (*(float *)(state + 4) - *(float *)state) * t;
            n60StormShotDrawEffectTexPass_Metropolis((float *)(moby + 16), 59, size, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((unsigned short)(*(short *)(state + 16) - 46) < 4) {
            float t = (*(short *)(state + 16) - 45) / 10.0f;
            float size = *(float *)state + (*(float *)(state + 4) - *(float *)state) * t;
            n60StormShotDrawEffectTexPass_Metropolis((float *)(moby + 16), 59, size, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }

    if (*(short *)(state + 30) && *(short *)(state + 20)) {
        Quad q __attribute__((aligned(16)));
        float up[4] __attribute__((aligned(16)));
        float direction[4] __attribute__((aligned(16)));
        float offset[4] __attribute__((aligned(16)));
        float center[4] __attribute__((aligned(16)));
        float right[4] __attribute__((aligned(16)));
        float vertical[4] __attribute__((aligned(16)));
        float row[4] __attribute__((aligned(16)));
        unsigned tint;
        float alpha;

        /* Retail leaves up untouched when D_00242B3C is nonzero. */
        effectMotionGetMovementAxisVector_Metropolis(moby + 16, up, 1);
        alpha = *(short *)(state + 20) * *(float *)(state + 8);
        vaSetupEffectTex_Metropolis((unsigned char *)&q, 11, 4, 128);
        tint = ((unsigned)(int)(alpha * 255.0f) << 24) | 0xffffff;
        q.color[0] = q.color[1] = q.color[2] = q.color[3] = tint;
        q.uv[0][0] = 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = 0.0f;
        q.uv[1][1] = 1.0f;
        q.uv[2][0] = 1.0f;
        q.uv[2][1] = 0.0f;
        q.uv[3][0] = 1.0f;
        q.uv[3][1] = 1.0f;

        storeLoadedDifferenceXYZ(direction, (float *)(moby + 16), D_0024A040[D_00241298]);
        vecNormalizeToLength_Metropolis(offset, direction, 0.1f);
        storeLoadedSumXYZ(center, D_0024A040[D_00241298], offset);
        vecCross_Metropolis(right, direction, up);
        vecNormalizeToLength_Metropolis(right, right, 0.075f);
        vecCross_Metropolis(vertical, right, direction);
        vecNormalizeToLength_Metropolis(vertical, vertical, 0.075f);

        /* Top row, followed by the two horizontal offsets. */
        {
            register UyaQuadword axis __asm__("vf2") = loadVector(vertical);
            register UyaQuadword point __asm__("vf1") = loadVector(center);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(axis));
            storeParticleVector(row, point);
        }
        {
            register UyaQuadword axis __asm__("vf1") = loadVector(right);
            register UyaQuadword point __asm__("vf2") = loadVector(row);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(axis));
            storeParticleVector(q.pos[0], point);
        }
        {
            register UyaQuadword axis __asm__("vf2") = loadVector(right);
            register UyaQuadword point __asm__("vf1") = loadVector(row);
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(point) : "j"(axis));
            storeParticleVector(q.pos[1], point);
        }

        /* Bottom row uses the opposite vertical offset. */
        {
            register UyaQuadword axis __asm__("vf1") = loadVector(vertical);
            register UyaQuadword point __asm__("vf2") = loadVector(center);
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(point) : "j"(axis));
            storeParticleVector(row, point);
        }
        {
            register UyaQuadword axis __asm__("vf2") = loadVector(right);
            register UyaQuadword point __asm__("vf1") = loadVector(row);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(axis));
            storeParticleVector(q.pos[2], point);
        }
        {
            register UyaQuadword point __asm__("vf2") = loadVector(row);
            register UyaQuadword axis __asm__("vf1") = loadVector(right);
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(point) : "j"(axis));
            storeParticleVector(q.pos[3], point);
        }
        vaFastDrawQuadReal_Metropolis(&q, 0, 0);
    }
}
