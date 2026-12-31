// shelf-compile-profile: g8_quadframe_fpu2_eeas_loop6_g0

#include "metropolis_quadword.h"

extern unsigned char *vaMobyCreateFunc_Metropolis(int oClass, int bytes);
extern void mobyGetColorRgb_Metropolis(unsigned char *moby, unsigned *r, unsigned *g, unsigned *b);

unsigned char *effect1a91SpawnOClass1c5eChild_Metropolis(
    unsigned char *parent, const UyaQuadword *first, const UyaQuadword *second,
    const UyaQuadword *third, const UyaQuadword *fourth, int unused, int duration)
{
    unsigned char *child = vaMobyCreateFunc_Metropolis(0x1C5E, 0x80);
    unsigned char *state;
    unsigned rgb[3];

    if (child) {
        *(unsigned char **)(child + 0xB8) = parent;
        child[0x30] = 0xFF;
        state = *(unsigned char **)(child + 0x68);
        *(UyaQuadword *)(child + 0x10) = *(UyaQuadword *)(parent + 0x10);
        *(unsigned char **)(state + 0x48) = parent;
        *(UyaQuadword *)state = *first;
        *(UyaQuadword *)(state + 0x20) = *third;
        *(UyaQuadword *)(state + 0x10) = *second;
        *(UyaQuadword *)(state + 0x30) = *fourth;
        *(unsigned char **)(state + 0x40) = parent;
        *(float *)(state + 0x5C) = 1.0f / duration;
        mobyGetColorRgb_Metropolis(parent, rgb, rgb + 1, rgb + 2);
        *(unsigned *)(state + 0x54) =
            0x80000000u + (rgb[2] << 16) + (rgb[1] << 8) + rgb[0];
    }
    return child;
}
