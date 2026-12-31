// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int limit);
extern unsigned char *D_00293024[];

unsigned char *vaPartType13SpawnRotatingAlphaDecay_Metropolis(const float *position, const float *center)
{
    unsigned char *part = vaAllocPart_Metropolis(0x13);
    unsigned color;

    if (part) {
        color = 0x78404000 | (randomIntMod_Metropolis(6) * 6 + 64);
        part[9] = 0x22;
        part[3] = 0x48;
        part[1] = 3;
        *(unsigned *)(part + 4) = color;
        *(unsigned *)(part + 0xC) = color;
        part[2] = D_00293024[0][0];
        *(UyaQuadword *)(part + 0x10) = *(const UyaQuadword *)position;
        *(UyaQuadword *)(part + 0x30) = *(const UyaQuadword *)center;

        /* Keep both rounded subtractions and the intermediate particle store. */
        {
            UyaQuadword delta;
            UyaQuadword origin;
            UyaQuadword offset;

            __asm__ ("lqc2 %1,%3\n\tlqc2 %0,%2"
                     : "=j"(delta), "=j"(origin)
                     : "m"(*(const UyaQuadword *)position), "m"(*(const UyaQuadword *)(part + 48)));

            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(origin));
            __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(part + 32)) : "j"(delta) : "memory");

            offset = loadVector((float *)(part + 32));
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(offset) : "j"(loadVector((float *)(part + 48))));
            __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(part + 32)) : "j"(offset) : "memory");
        }

        *(float *)(part + 0x3C) = 6.0f;
        *(float *)(part + 0x1C) = 0.09f;
        *(float *)(part + 0x2C) = 0.5f;
    }
    return part;
}
