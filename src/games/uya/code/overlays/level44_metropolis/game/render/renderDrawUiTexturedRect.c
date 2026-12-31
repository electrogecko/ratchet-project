// shelf-compile-profile: g8_quadframe_vu0_quadentry_ps2eeas

#include "metropolis_quadword.h"

extern unsigned *D_00249150;
extern UyaQuadword D_002445C0;
extern int D_00240490, D_00240494;

static inline unsigned long vertex(int x, int y)
{
    return (unsigned long)((x * 16) + D_00240490 - 8) |
           ((unsigned long)((y * 16) + D_00240494 - 8) << 16) |
           0xfffff000000000UL;
}

typedef float Vector[4] __attribute__((aligned(16)));
extern float vaFastSinf_Metropolis(float);
extern float vaFastCosf_Metropolis(float);

void renderDrawUiTexturedRect_Metropolis(int x, int y, int w, int height, int u, int v, int du, int dv,
        unsigned long color, unsigned long texture, float angle)
{
    Vector vertical, horizontal, center, a, b, c, d;
    int halfW = w >> 1, halfH = height >> 1;
    register int startU __asm__("$18") = u;
    int u0 = startU << 4, u1 = (startU + du) << 4;
    int endV = v + dv;
    unsigned long *packet;

    center[0] = x + halfW;
    center[1] = y + halfH;
    vertical[0] = halfH * vaFastSinf_Metropolis(angle);
    vertical[1] = halfH * vaFastCosf_Metropolis(angle);
    horizontal[0] = -halfW * vaFastCosf_Metropolis(angle);
    horizontal[1] = halfW * vaFastSinf_Metropolis(angle);

    {
        register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %1,%1,%0"
                 : "=&j"(rhs), "=&j"(lhs)
                 : "m"(*(UyaQuadword *)vertical), "m"(*(UyaQuadword *)center), "m"(horizontal[1]));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)d) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvsub.xyz %1,%1,%0"
                 : "=&j"(rhs), "=&j"(lhs)
                 : "m"(*(UyaQuadword *)horizontal), "m"(*(UyaQuadword *)d));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)d) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)vertical), "m"(d[0]));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)center), "j"(rhs));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)c) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf1"), lhs __asm__("vf2");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)horizontal));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)c), "j"(rhs));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)c) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)vertical));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)center), "j"(rhs));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)b) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf1"), lhs __asm__("vf2");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)horizontal));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)b), "j"(rhs));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)b) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf2"), lhs __asm__("vf1");
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)vertical));
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)center), "j"(rhs));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)a) : "j"(lhs));
    }

    {
        register UyaQuadword rhs __asm__("vf1"), lhs __asm__("vf2");
        __asm__ ("lqc2 %0,%1" : "=j"(lhs) : "m"(*(UyaQuadword *)a));
        __asm__ ("lqc2 %0,%1" : "=j"(rhs) : "m"(*(UyaQuadword *)horizontal), "j"(lhs));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(lhs) : "j"(rhs));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)a) : "j"(lhs));
    }

    /* Emit the DMA header followed by the textured triangle strip. */
    D_00249150[0] = 0x10000007;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000007;
    D_00249150 += 4;
    *(UyaQuadword *)D_00249150 = ({
        register UyaQuadword *tag __asm__("$6") = &D_002445C0;
        *tag;
    });
    D_00249150 += 4;
    packet = (unsigned long *)D_00249150;
    packet[0] = texture;
    packet[2] = color;
    packet[1] = 340;
    packet[3] = (v << 20) + u0;
    packet[4] = vertex(a[0], a[1]);
    packet[5] = (v << 20) + u1;
    packet[6] = vertex(b[0], b[1]);
    packet[7] = (endV << 20) + u0;
    {
        unsigned long xy = vertex(c[0], c[1]);
        packet[9] = (endV << 20) + u1;
        packet[8] = xy;
    }
    {
        unsigned long xy = vertex(d[0], d[1]);
        packet[11] = 0;
        packet[10] = xy;
    }
    D_00249150 += 24;
    __asm__("" : : : "memory");
}
