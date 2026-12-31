// shelf-compile-profile: g8_opt_stack_vu0_quadexit_ps2eeas

#include "metropolis_quadword.h"

typedef unsigned long u64;
typedef float Vector[4] __attribute__((aligned(16)));
extern int *D_00249150;
extern int D_00240490, D_00240494, D_0024836C;
extern float vaFastSinf_Metropolis(float);
extern float vaFastCosf_Metropolis(float);

void hudTextureDrawFrameQuadRotated_Metropolis(float x, float y, float width, float height, float angle, int w, int h,
        u64 texture)
{
    Vector vertical, horizontal, center, corners[4];
    u64 *p;
    register u64 layout __asm__("$8");

    center[0] = x;
    center[1] = y;
    vertical[0] = height * vaFastSinf_Metropolis(angle);
    vertical[1] = height * vaFastCosf_Metropolis(angle);
    horizontal[0] = -width * vaFastCosf_Metropolis(angle);
    horizontal[1] = width * vaFastSinf_Metropolis(angle);

    {
        register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)vertical), "m"(horizontal[1]));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)center), "m"(horizontal[1]));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)corners[0]) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)horizontal), "m"(corners[0][0]));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)corners[0]), "m"(corners[0][0]));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)corners[0]) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)vertical), "m"(corners[0][0]));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)center));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)corners[1]) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)horizontal), "m"(corners[1][0]));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)corners[1]));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)corners[1]) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf1"), lhs __asm__("vf2");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)vertical));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)center), "j"(rhs));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)corners[2]) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)horizontal));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)corners[2]));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)corners[2]) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf1"), lhs __asm__("vf2");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)vertical));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)center), "j"(rhs));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)corners[3]) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf1"), lhs __asm__("vf2");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)corners[3]));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)horizontal));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(rhs) : "j"(lhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)corners[3]) : "j"(rhs));
    }

    /* Emit the DMA header followed by the textured triangle strip. */
    D_00249150[0] = 0x10000007;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000007;
    D_00249150 += 4;
    p = (u64 *)D_00249150;
    p[0] = 0xb400000000008001UL;
    layout = 0x53535353106UL;
    p[1] = layout;
    p[2] = texture;
    p[3] = 340;
    p[4] = 0x807f7f7fUL;
    p[5] = w << 4;
    p[6] = ((int)corners[0][0] + D_00240490 - 8) |
        ((u64)((int)corners[0][1] + D_00240494 - 8) << 16) | ((u64)D_0024836C << 32);
    p[7] = (h << 20) + (w << 4);
    p[8] = ((int)corners[1][0] + D_00240490 - 8) |
        ((u64)((int)corners[1][1] + D_00240494 - 8) << 16) | ((u64)D_0024836C << 32);
    p[9] = 0;
    p[10] = ((int)corners[2][0] + D_00240490 - 8) |
        ((u64)((int)corners[2][1] + D_00240494 - 8) << 16) | ((u64)D_0024836C << 32);
    p[11] = h << 20;
    p[12] = ((int)corners[3][0] + D_00240490 - 8) |
        ((u64)((int)corners[3][1] + D_00240494 - 8) << 16) | ((u64)D_0024836C << 32);
    p[13] = 0;
    D_00249150 += 28;
}
