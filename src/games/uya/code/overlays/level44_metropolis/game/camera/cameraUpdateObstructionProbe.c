// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5A18

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 D_0024A040[][1120];
extern int D_001D5A18;
extern UyaQuadword D_0025BA20;
extern int vaCollHotspot_Metropolis(void);
extern float mobyProjectGroundAlignedVector_Metropolis(void *, int);
extern int vaCollLineFix_Metropolis(float *, float *, int, int, int);

void cameraUpdateObstructionProbe_Metropolis(int player)
{
    UyaQuadword origin;
    register unsigned high __asm__("$17");
    register UyaQuadword *hit __asm__("$19");
    unsigned offset = player * 1120;
    u8 *base = D_0024A040[0];
    u8 *slot = base + offset;
    float top[4] __attribute__((aligned(16)));
    float bottom[4] __attribute__((aligned(16)));
    int i;
    float extent;
    register float height __asm__("$f0");
    register int savedOffset __asm__("$18");
    register u8 *savedBase __asm__("$20");

    if (*(short *)(*(u8 **)(slot + 80) + 134) == 6 || D_001D5A18) {
        *(int *)(slot + 1104) = 0;
        return;
    }

    /* Keep the collision point address available across successive probes. */
    origin = *(UyaQuadword *)slot;
    __asm__ ("lui %0,%%hi(%1)" : "=r"(high) : "i"(&D_0025BA20));
    extent = 0.75f;
    __asm__ volatile ("addiu %0,%1,%%lo(%2)" : "=r"(hit)
        : "r"(high), "i"(&D_0025BA20), "f"(extent));

    i = 0;
    *(UyaQuadword *)bottom = origin;
    *(UyaQuadword *)top = origin;
    __asm__ ("" : "+r"(base), "+r"(offset) : "m"(*(UyaQuadword *)top));
    savedBase = base;
    savedOffset = offset;
    bottom[2] -= extent;
    height = top[2] + extent;

    for (; ; i++) {
        top[2] = height;
        if (i >= 6)
            break;
        if (!vaCollLineFix_Metropolis(top, bottom, 18, 0, 0))
            break;
        if (!vaCollHotspot_Metropolis()) {
            register void *point __asm__("$4");
            float z;

            __asm__ ("addiu %0,%1,%%lo(%2)" : "=r"(point) : "r"(high), "i"(&D_0025BA20));
            z = mobyProjectGroundAlignedVector_Metropolis(point, 0);
            {
                register u8 *other __asm__("$3") = (u8 *)(savedOffset + (unsigned)savedBase);
                __asm__ ("" : "+r"(other));
                if (*(float *)(other + 8) < z + 0.04f)
                    *(int *)(other + 1104) = 1;
                else
                    *(int *)(other + 1104) = 0;
                return;
            }
        }

        *(UyaQuadword *)top = *hit;
        height = top[2] - 0.01f;
    }
}
