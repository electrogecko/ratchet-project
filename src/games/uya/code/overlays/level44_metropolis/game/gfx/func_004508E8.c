// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vaSetupEffectTex_Metropolis(unsigned char *quad, int id, int mode, unsigned long alpha);
extern void vecCross_Metropolis(float *out, const float *left, const float *right);
extern const float D_00249FC0[4];

/* Build a camera-facing strip with scaled end width and scrolling U. */
void func_004508E8(const float *start, const float *end, int texture, int mode, unsigned int tint0, unsigned int tint1,
        unsigned int tint2, unsigned int tint3, float w, float r, float u)
{
    /* Keep the widths, UV offset and tints live across the vector calls. */
    register float width __asm__("$f21") = w;
    register float ratio __asm__("$f22") = r;
    register float scroll __asm__("$f23") = u;
    float from[4] __attribute__((aligned(16)));
    float to[4] __attribute__((aligned(16)));
    Quad quad __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float camera[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    unsigned int high;
    register unsigned c3 __asm__("$20") = tint3;
    register unsigned c0 __asm__("$21") = tint0;
    register unsigned c1 __asm__("$22") = tint1;
    register unsigned c2 __asm__("$23") = tint2;

    register UyaQuadword eye __asm__("vf2");
    register UyaQuadword center __asm__("vf1");

    *(UyaQuadword *)from = *(const UyaQuadword *)start;
    *(UyaQuadword *)to = *(const UyaQuadword *)end;
    vaSetupEffectTex_Metropolis((unsigned char *)&quad, texture, mode, 128);
    {
        register UyaQuadword first __asm__("vf2") = loadVector(from);
        register UyaQuadword second __asm__("vf1") = loadVector(to);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(second) : "j"(first));
        *(UyaQuadword *)direction = second;
    }

    __asm__ ("lui %0,%%hi(%1)" : "=r"(high) : "i"(D_00249FC0));
    __asm__ ("lqc2 %0,%%lo(%1)(%2)" : "=j"(eye) : "i"(D_00249FC0), "r"(high));
    center = loadVector(from);
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(eye) : "j"(center));
    *(UyaQuadword *)camera = eye;
    vecNormalizeToLength_Metropolis(camera, camera, 1.0f);

    vecCross_Metropolis(normal, direction, camera);
    vecNormalizeToLength_Metropolis(normal, normal, width);
    storeLoadedSumXYZ(quad.pos[0], normal, from);
    vecNormalizeToLength_Metropolis(normal, normal, -width);
    storeLoadedSumXYZ(quad.pos[1], normal, from);

    vecCross_Metropolis(normal, direction, camera);
    ratio = width * ratio;
    vecNormalizeToLength_Metropolis(normal, normal, ratio);
    {
        register UyaQuadword endpoint __asm__("vf2");
        register UyaQuadword side __asm__("vf1");
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3" : "=j"(endpoint), "=j"(side)
                 : "m"(*(UyaQuadword *)to), "m"(*(UyaQuadword *)normal) : "memory");
        /* Separate the paired loads from the add while the FPU negates the width. */
        __asm__ ("" : "+j"(side));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(side) : "j"(endpoint));
        storeVector(quad.pos[2], side);
    }
    vecNormalizeToLength_Metropolis(normal, normal, -ratio);
    storeLoadedSumXYZ(quad.pos[3], normal, to);

    quad.pos[0][3] = quad.pos[1][3] = quad.pos[2][3] = quad.pos[3][3] = 1;
    quad.uv[0][0] = scroll + 0.0f;
    quad.uv[0][1] = 0;
    quad.uv[1][0] = scroll + 0.0f;
    quad.uv[1][1] = 1;
    quad.uv[2][0] = scroll + 1.0f;
    quad.uv[2][1] = 0;
    quad.uv[3][0] = scroll + 1.0f;
    quad.uv[3][1] = 1;
    quad.color[0] = c0;
    quad.color[1] = c1;
    quad.color[2] = c2;
    quad.color[3] = c3;
    vaFastDrawQuadReal_Metropolis(&quad, 0, 0);
}
