// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int pathProjectPointToIndexedPolyline_Metropolis(int path, const float *point,
                                                           float *position, float distance);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

int mobyAttitudeConstrainToIndexedPolyline_Metropolis(unsigned char *moby, unsigned char *state)
{
    float point[4] __attribute__((aligned(16)));
    int path = *(int *)(state + 0x3C);
    float *direction;

    if (path == -1 || (*(unsigned int *)(state + 0x9C) & 1))
        return 0;

    /* Projection overwrites the moby position. Keep the original point for the delta. */
    *(UyaQuadword *)point = *(const UyaQuadword *)(moby + 0x10);
    if (!pathProjectPointToIndexedPolyline_Metropolis(path, point, (float *)(moby + 0x10), *(float *)state))
        return 0;

    direction = (float *)(state + 0x60);
    {
        register UyaQuadword pos __asm__("vf2") = loadVector((float *)(moby + 0x10));
        register UyaQuadword delta __asm__("vf1") = loadVector(point);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(pos));
        *(UyaQuadword *)direction = delta;
    }
    {
        register float *out __asm__("$4") = direction;
        register const float *src __asm__("$5") = out;
        /* Set up both in-place arguments before reading the normalization length. */
        __asm__ ("" : : "r"(out), "r"(src) : "memory");
        vecNormalizeToLength_Metropolis(out, src, *(float *)state);
    }
    *(unsigned int *)(state + 0x94) |= 0x10;
    return 1;
}
