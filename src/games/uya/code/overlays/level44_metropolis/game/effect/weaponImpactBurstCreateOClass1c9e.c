// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern void vecNormalizeToLength_Metropolis(void *, void *, float);
extern void mobySetStateAndRememberPrevious_Metropolis(void *, int, int);

u8 *weaponImpactBurstCreateOClass1c9e_Metropolis(UyaQuadword *position, int owner, u8 kind, u8 mode,
    short low, short high, void *direction, float size, float speed, float scale, float time)
{
    u8 *obj = vaMobyCreateFunc_Metropolis(0x1c9e, 192);
    u8 *p;
    register void *dir __asm__("$18") = direction;

    if (!obj)
        return 0;

    obj[48] = 255;
    *(short *)(obj + 50) = 255;
    obj[32] = 0;
    p = *(u8 **)(obj + 104);
    *(UyaQuadword *)(obj + 16) = *position;
    *(float *)(p + 160) = size;
    *(float *)(p + 164) = speed;
    *(int *)(p + 180) = owner;
    *(float *)(p + 184) = scale;
    p[188] = kind;
    p[189] = mode;
    *(float *)(p + 168) = time;

    if (dir) {
        vecNormalizeToLength_Metropolis(p, dir, 1.0f);
        p[190] = 1;
        *(short *)(p + 172) = 100;
        p[189] = 0;
        *(short *)(p + 174) = 105;
    } else {
        *(short *)(p + 174) = high;
        clearQuadword(p);
        *(short *)(p + 172) = low;
        p[190] = 0;
    }

    mobySetStateAndRememberPrevious_Metropolis(obj, 0, -1);
    return obj;
}
