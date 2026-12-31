#include "metropolis_quadword.h"

typedef unsigned long u64;

typedef struct {
    short palette, image;
} Frame;

typedef struct {
    int source;
    unsigned short address;
    unsigned char w, h;
} Texture;

extern Frame *D_00248380;
extern Texture *D_00248384;
extern int *D_00249150;
extern int D_00240490, D_00240494;
extern u64 vaGetFrameTex_Metropolis(int);
extern UyaQuadword D_002445F0[];

typedef float Vector[4] __attribute__((aligned(16)));
extern float vaFastSinf_Metropolis(float);
extern float vaFastCosf_Metropolis(float);

/* The paired VU0 loads depend on the preceding axis or corner store.
 * Keep their operand order explicit for the two available vector registers. */
static inline void topCenter(float *out, float *center, float *vertical, float *horizontal)
{
    register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
    __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)vertical), "m"(horizontal[1]));
    __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)center), "m"(horizontal[1]));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(lhs));
}

static inline void subtractHalfWidth(float *out, float *horizontal)
{
    register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
    __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)horizontal), "m"(out[0]));
    __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)out), "m"(out[0]));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(lhs));
}

static inline void repeatTopCenter(float *out, float *center, float *vertical, float *previous)
{
    register UyaQuadword rhs __asm__("vf1"), lhs __asm__("vf2");
    __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)vertical), "m"(previous[0]));
    __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)center), "j"(rhs));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(lhs));
}

static inline void addHalfWidth(float *out, float *horizontal)
{
    register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
    __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)horizontal), "m"(out[0]));
    __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)out));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(lhs));
}

static inline void bottomCenter(float *out, float *center, float *vertical)
{
    register UyaQuadword rhs __asm__("vf1"), lhs __asm__("vf2");
    __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)vertical));
    __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)center), "j"(rhs));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(lhs));
}

static inline void subtractOffsetFromCorner(float *out, float *horizontal)
{
    register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
    __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)horizontal));
    __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)out));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(lhs));
}

static inline void addOffsetToCorner(float *out, float *horizontal)
{
    register UyaQuadword rhs __asm__("vf1"), lhs __asm__("vf2");
    __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)out));
    __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)horizontal));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(rhs) : "j"(lhs));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(rhs));
}

void hudTextureDrawFrameQuadRotatedColoredCorners_Metropolis(int frame,
    float x, float y, float width, float height, float angle, int *colors)
{
    Vector vertical, horizontal, center, corners[4];
    Frame *f = (Frame *)(frame * 4 + (unsigned)D_00248380);
    Texture *image = &D_00248384[f->image];
    int w = 1 << image->w;
    int h = 1 << image->h;
    u64 *p;

    center[0] = x;
    center[1] = y;
    vertical[0] = height * vaFastSinf_Metropolis(angle);
    vertical[1] = height * vaFastCosf_Metropolis(angle);
    horizontal[0] = -width * vaFastCosf_Metropolis(angle);
    horizontal[1] = width * vaFastSinf_Metropolis(angle);

    /* Build in reverse order. Only XY enters the fixed-point screen coordinates. */
    topCenter(corners[3], center, vertical, horizontal);
    subtractHalfWidth(corners[3], horizontal);
    repeatTopCenter(corners[2], center, vertical, corners[3]);
    addHalfWidth(corners[2], horizontal);
    bottomCenter(corners[1], center, vertical);
    subtractOffsetFromCorner(corners[1], horizontal);
    bottomCenter(corners[0], center, vertical);
    addOffsetToCorner(corners[0], horizontal);

    D_00249150[0] = 0x10000008;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000008;
    D_00249150 += 4;
    {
        UyaQuadword tag;
        __asm__ ("lq %0,%1" : "=r"(tag) : "m"(D_002445F0[0]), "m"(D_00249150));
        *(UyaQuadword *)D_00249150 = tag;
    }
    D_00249150 += 4;

    p = (u64 *)D_00249150;
    p[0] = vaGetFrameTex_Metropolis(frame);
    p[1] = 348;
    p[2] = colors[0];
    p[3] = 0;
    p[4] = (((int)corners[0][0] << 4) + D_00240490 - 8) |
        ((u64)(((int)corners[0][1] << 4) + D_00240494 - 8) << 16) | 0xfffff000000000UL;
    p[5] = colors[1];
    p[6] = w << 4;
    p[7] = (((int)corners[1][0] << 4) + D_00240490 - 8) |
        ((u64)(((int)corners[1][1] << 4) + D_00240494 - 8) << 16) | 0xfffff000000000UL;
    p[8] = colors[2];
    p[9] = h << 20;
    p[10] = (((int)corners[2][0] << 4) + D_00240490 - 8) |
        ((u64)(((int)corners[2][1] << 4) + D_00240494 - 8) << 16) | 0xfffff000000000UL;
    p[11] = colors[3];
    p[12] = (h << 20) + (w << 4);
    p[13] = (((int)corners[3][0] << 4) + D_00240490 - 8) |
        ((u64)(((int)corners[3][1] << 4) + D_00240494 - 8) << 16) | 0xfffff000000000UL;

    D_00249150 += 28;
}
