// shelf-compile-profile: g8_opt_stack_noczd_eeas_loop6_single_shifted_g1
// shelf-hoist-only: D_001D9928

#include "metropolis_quadword.h"
#include "metropolis_effect_quad.h"

typedef float Vector[4] __attribute__((aligned(16)));

extern int D_002412A8, D_002412AC;
extern unsigned D_001D9928[2];
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float angleWrapPi_Metropolis(float);
extern void matrixFromEuler4x4_Metropolis(Vector *, float *);
extern void matrixMultiply4x4_Metropolis(Vector *, Vector *, Vector *);
extern unsigned long vaGetEffectTex_Metropolis(int);
extern void vecScale_Metropolis(float *, float *, float);

void gfxDrawWorldSpaceLineEffect_Metropolis(float *origin, float *dir,
                                             unsigned *colors, int alternate, float size)
{
    Quad q __attribute__((aligned(16)));
    Vector matrix[4], spin[4], angle, roll;
    float radius, phase;
    int i, j;

    if (D_002412A8 == 2)
        return;

    for (i = 0; i < 2; ++i) {
        int odd;
        register int parity __asm__("$2");

        radius = dir[0] * dir[0] + dir[2] * dir[2];
        __asm__ ("sqrt.s %0,%1" : "=f"(radius) : "f"(radius));
        angle[0] = angleAddWrapPi_Metropolis(-vaFastArcTan_Metropolis(radius, dir[1]), 1.57079637f);
        angle[1] = vaFastArcTan_Metropolis(dir[2], dir[0]);
        angle[2] = 0.f;
        angle[3] = 0.f;

        roll[0] = 0.f;
        phase = angleWrapPi_Metropolis((D_002412AC % 180) * 6.28318548f / 180.f);
        /* Keep parity live across both matrix calls and color fills. */
        __asm__ ("" : "+r"(i) : "f"(phase));
        parity = i & 1;
        odd = parity;
        if ((unsigned char)parity)
            phase = -phase;
        roll[1] = phase;
        roll[2] = 0.f;
        roll[3] = 0.f;

        matrixFromEuler4x4_Metropolis(spin, roll);
        matrixFromEuler4x4_Metropolis(matrix, angle);
        matrixMultiply4x4_Metropolis(matrix, matrix, spin);
        *(UyaQuadword *)matrix[3] = *(UyaQuadword *)origin;

        if (!colors) {
            for (j = 3; j >= 0; --j)
                q.color[j] = D_001D9928[i];
        } else {
            for (j = 0; j < 4; ++j)
                q.color[j] = colors[i];
        }

        {
            int texture, even;
            if (alternate) {
                even = 88;
                texture = 87;
                if (!odd)
                    texture = even;
            } else {
                even = 17;
                texture = 18;
                if (!odd)
                    texture = even;
            }
            q.texture = vaGetEffectTex_Metropolis(texture);
        }
        __asm__ ("" : : "m"(q.texture));
        q.state = 0xff9000000260UL;
        q.blend = 0x8000000044UL;
        q.flags = 0;

        q.pos[0][0] = -1.f;
        q.pos[0][1] = 0.f;
        q.pos[0][2] = 1.f;
        q.pos[0][3] = 1.f;
        q.pos[1][0] = 1.f;
        q.pos[1][1] = 0.f;
        q.pos[1][2] = 1.f;
        q.pos[1][3] = 1.f;
        q.pos[2][0] = -1.f;
        q.pos[2][1] = 0.f;
        q.pos[2][2] = -1.f;
        q.pos[2][3] = 1.f;
        q.pos[3][0] = 1.f;
        q.pos[3][1] = 0.f;
        q.pos[3][2] = -1.f;
        q.pos[3][3] = 1.f;

        vecScale_Metropolis(q.pos[0], q.pos[0], size);
        vecScale_Metropolis(q.pos[1], q.pos[1], size);
        vecScale_Metropolis(q.pos[2], q.pos[2], size);
        vecScale_Metropolis(q.pos[3], q.pos[3], size);

        q.uv[0][0] = 0.f;
        q.uv[0][1] = 1.f;
        q.uv[1][0] = 1.f;
        q.uv[1][1] = 1.f;
        q.uv[2][0] = 0.f;
        q.uv[2][1] = 0.f;
        q.uv[3][0] = 1.f;
        q.uv[3][1] = 0.f;

        vaFastDrawQuadReal_Metropolis(&q, matrix, 1);
    }
}
