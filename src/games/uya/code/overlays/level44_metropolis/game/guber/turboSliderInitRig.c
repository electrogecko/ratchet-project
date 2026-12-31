// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001DB374 D_001DB370

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

extern int D_0024145C;
extern float D_001DB374, D_001DB370;
extern float D_00249810[4], D_00246D38[4], D_00246D28[4];
extern void turboSliderUpdateSideManipulatorGroup_Metropolis(u8 *, int);
extern void turboSliderUpdateFrontManipulatorGroup_Metropolis(u8 *, int);
extern void quatFromEulerXYZ_Metropolis(float *, const float *);

void turboSliderInitRig_Metropolis(u8 *moby)
{
    u8 *state = *(u8 **)(moby + 104);
    register u8 *rig __asm__("$3") = *(u8 **)(state + 1744);
    register u8 *config __asm__("$2");
    float value;
    int i;
    Vector angle;

    clearQuadword(rig + 624);
    {
        int level = D_0024145C;
        *(int *)(rig + 784) = 0;
        if (level == 18)
        value = D_001DB374;
        else if (level == 20)
        value = 200.0f;
        else
        value = D_001DB370;
    }
    *(float *)(rig + 776) = value;
    *(float *)(rig + 780) = value;

    __asm__ volatile ("" : : : "memory");
    config = *(u8 **)(state + 1824);
    {
        float initial = *(float *)(config + 128);
        *(int *)(state + 1784) = 0;
        *(float *)(state + 1792) = initial;
        clearQuadword(state + 1568);
        clearQuadword(state + 1696);
        *(int *)(state + 1796) = 0;
        clearQuadword(state + 1584);
        *(int *)(state + 1800) = 0;
        clearQuadword(state + 1600);
        *(short *)(state + 1816) = 0;
        clearQuadword(state + 1616);
        *(short *)(state + 1818) = 0;
        *(int *)(state + 1756) = 0;
        *(int *)(state + 1748) = 0;
        *(float *)(state + 1752) = *(float *)(config + 112);
        *(float *)(state + 1828) = -999.0f;
        *(int *)(state + 1836) = -1;
        state[1812] = 0;
        state[1811] = 0;
        *(int *)(state + 1956) = 0;
        *(int *)(state + 1960) = 0;
        *(short *)(state + 1808) = 0;
        *(int *)(state + 1776) = 0;
        *(int *)(state + 1780) = 0;
        *(int *)(state + 1868) = 0;
        *(int *)(state + 1872) = 0;
        *(int *)(state + 1804) = 0;
        *(short *)(state + 1820) = 0;
        *(short *)(state + 1822) = 0;
        *(int *)(state + 1832) = 0;
        *(int *)(state + 1840) = 0;
        *(int *)(state + 1768) = 0;
        *(int *)(state + 1760) = 0;
    }

    {
        register float *first __asm__("$2") = (float *)(state + 1712);
        float *out = D_00249810;
        register float *base __asm__("$7") = D_00246D38;
        register float *offset __asm__("$6") = D_00246D28;
        register float *second __asm__("$4") = (float *)(state + 1728);

        /* Keep the two table reads interleaved with the pointer updates. */
        for (i = 0; i < 4; ++i) {
            *first++ = 0;
            *second = -1.0f;
            {
                float value = *base;
                float delta;
                __asm__ ("" : "+r"(second) : "f"(value));
                second++;
                __asm__ ("" : "+r"(offset) : "r"(second));
                delta = *offset;
                __asm__ ("" : "+r"(base) : "f"(delta));
                base++;
                __asm__ ("" : "+f"(delta) : "r"(base));
                delta = __builtin_fabsf(delta);
                __asm__ ("" : "+r"(offset) : "f"(delta));
                offset++;
                *out++ = value + delta;
            }
        }
    }

    turboSliderUpdateSideManipulatorGroup_Metropolis(state, 0);
    turboSliderUpdateSideManipulatorGroup_Metropolis(state, 1);
    turboSliderUpdateFrontManipulatorGroup_Metropolis(state, 2);
    turboSliderUpdateFrontManipulatorGroup_Metropolis(state, 3);

    clearQuadword(angle);
    angle[0] = *(float *)(state + 1776);
    angle[1] = *(float *)(state + 1868);
    quatFromEulerXYZ_Metropolis((float *)(state + 688), angle);
    clearQuadword(angle);
    angle[0] = *(float *)(state + 1776);
    angle[1] = -*(float *)(state + 1868);
    quatFromEulerXYZ_Metropolis((float *)(state + 944), angle);
}
