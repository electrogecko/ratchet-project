// shelf-compile-profile: g8_opt_stack_vu0_nosplit_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecRotateAroundAxis_Metropolis(float *out, const float *src, const float *axis, float angle);
extern float g_orbitVectors[4][4];

void weaponPickup1af3BuildPartAnchorPosition_Metropolis(const unsigned char *moby, float *out, int index)
{
    float offset[4] __attribute__((aligned(16)));
    const unsigned char *state = *(const unsigned char *const *)(moby + 0x68);
    const unsigned char *part;

    register unsigned displacement __asm__("$2") = (unsigned)index << 4;
    register float (*table)[4] __asm__("$5") = g_orbitVectors;

    /* The orbit table and the part table share an index but have different strides. */
    __asm__ ("" : "+r"(table), "+r"(displacement));
    table = (float (*)[4])(displacement + (unsigned)table);
    __asm__ ("" : "+r"(table));
    vecRotateAroundAxis_Metropolis(offset, *table,
                                   (const float *)(state + 0x20), *(const float *)(state + 0x2C));

    {
        register unsigned slot __asm__("$16") = (unsigned)index << 2;
        part = *(const unsigned char *const *)((unsigned)state + slot + 0x30);
    }
    if (part && moby[0x20] == 2)
        vecNormalizeToLength_Metropolis(offset, offset, *(const float *)(part + 0x28));

    {
        UyaQuadword pos = loadVector((const float *)(state + 0x10));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(*(UyaQuadword *)offset));
        storeVector(out, pos);
    }
    out[2] += *(const float *)state;
}
