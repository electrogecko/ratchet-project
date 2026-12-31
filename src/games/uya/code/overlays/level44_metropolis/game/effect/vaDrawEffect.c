// shelf-compile-profile: g8_opt_stack_vu0_effectcorners_ps2eeas

#include "metropolis_vector.h"

typedef unsigned long u64;

/* Keep the delta and source loads ordered on VU0. */
static inline UyaQuadword drawLoad(const float *src)
{
    UyaQuadword value;
    __asm__ volatile ("lqc2 %0,%1" : "=j"(value) : "m"(*(const UyaQuadword *)src));
    return value;
}

static inline void drawAdd(float *out, const float *src, const float *offset)
{
    UyaQuadword delta = drawLoad(offset);
    UyaQuadword result = drawLoad(src);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(delta));
    storeVector(out, result);
}

static inline void drawSub(float *out, const float *src, const float *offset)
{
    UyaQuadword delta = drawLoad(offset);
    UyaQuadword result = drawLoad(src);
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(result) : "j"(delta));
    storeVector(out, result);
}

typedef float Vector[4] __attribute__((aligned(16)));
extern unsigned *D_00249150;
extern int D_00240490;
extern int D_00240494;
extern float vaFastSinf_Metropolis(float);
extern float vaFastCosf_Metropolis(float);
extern void vecScale_Metropolis(float *, float *, float);

static inline u64 pack(float *point, int depth)
{
    return (u64)((int)(point[0] * 16.f) + D_00240490 - 8) |
           ((u64)((int)(point[1] * 16.f) + D_00240494 - 8) << 16) |
           ((u64)depth << 32);
}

void vaDrawEffect_Metropolis(int w, int h, u64 texture, int depth, u64 color, unsigned char flipX, unsigned char flipY,
        float x, float y, float width, float height, float angle, float pivotX, float pivotY)
{
    Vector vertical;
    Vector horizontal;
    Vector center;
    Vector tmp;
    Vector p[4];
    u64 *gif;
    int u0, u1, v0, v1;

    if (flipX) {
        u0 = w << 4;
        u1 = 16;
    } else {
        u0 = 16;
        u1 = w << 4;
    }
    if (flipY) {
        v0 = h << 20;
        v1 = 1 << 20;
    } else {
        v0 = 1 << 20;
        v1 = h << 20;
    }

    center[0] = x;
    center[1] = y;
    vertical[0] = height * vaFastSinf_Metropolis(angle);
    vertical[1] = height * vaFastCosf_Metropolis(angle);
    horizontal[0] = width * vaFastCosf_Metropolis(angle);
    horizontal[1] = -width * vaFastSinf_Metropolis(angle);
    vecScale_Metropolis(tmp, vertical, 1.f - pivotY);
    drawAdd(p[0], center, tmp);
    vecScale_Metropolis(tmp, horizontal, 1.f - pivotX);
    drawSub(p[0], p[0], tmp);
    vecScale_Metropolis(tmp, vertical, 1.f - pivotY);
    drawAdd(p[1], center, tmp);
    vecScale_Metropolis(tmp, horizontal, pivotX);
    drawAdd(p[1], p[1], tmp);
    vecScale_Metropolis(tmp, vertical, pivotY);
    drawSub(p[2], center, tmp);
    vecScale_Metropolis(tmp, horizontal, 1.f - pivotX);
    drawSub(p[2], p[2], tmp);
    vecScale_Metropolis(tmp, vertical, pivotY);
    drawSub(p[3], center, tmp);
    vecScale_Metropolis(tmp, horizontal, pivotX);
    drawAdd(p[3], p[3], tmp);

    /* DMA header followed by the GIF tag and four UV/XYZ pairs. */
    D_00249150[0] = 0x10000007;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000007;
    D_00249150 += 4;
    gif = (u64 *)D_00249150;
    gif[0] = 0xb400000000008001UL;
    gif[1] = 0x53535353106UL;
    gif[2] = texture;
    gif[3] = 340;
    gif[4] = color;
    gif[5] = u0 | v0;
    gif[6] = pack(p[0], depth);
    gif[7] = u1 | v0;
    gif[8] = pack(p[1], depth);
    gif[9] = u0 | v1;
    gif[10] = pack(p[2], depth);
    gif[11] = u1 | v1;
    gif[12] = pack(p[3], depth);
    gif[13] = 0;
    D_00249150 += 28;
}
