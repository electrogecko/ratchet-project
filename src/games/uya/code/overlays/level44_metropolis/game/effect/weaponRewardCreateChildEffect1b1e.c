// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern void mobySpawnInitFromSource_Metropolis(u8 *, u8 *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern u8 *mobyGetPVarStateObject_Metropolis(u8 *);

u8 *weaponRewardCreateChildEffect1b1e_Metropolis(u8 *source, float *pos, float *dir, int arg0, int arg1, u8 *target,
        int kind, float scale, float start, float end)
{
    float axis[4] __attribute__((aligned(16)));
    register float savedScale __asm__("$f22") = scale;
    register float savedEnd __asm__("$f20") = end;
    u8 *obj = vaMobyCreateFunc_Metropolis(0x1b1e, 128);

    if (obj) {
        u8 *p = *(u8 **)(obj + 104);
        float *x = (float *)(obj + 192);
        float *y = (float *)(obj + 208);
        float *z = (float *)(obj + 224);

        mobySpawnInitFromSource_Metropolis(obj, source);
        *(UyaQuadword *)(obj + 16) = *(UyaQuadword *)pos;
        *(UyaQuadword *)axis = *(UyaQuadword *)dir;
        vecNormalizeToLength_Metropolis(axis, axis, 1.0f);
        *(UyaQuadword *)(obj + 192) = *(UyaQuadword *)axis;
        vecCross_Metropolis(y, x, z);
        vecCross_Metropolis(z, y, x);

        *(UyaQuadword *)p = *(UyaQuadword *)dir;
        *(u16 *)(p + 16) = kind;
        *(u8 **)(p + 20) = source;
        *(int *)(p + 24) = arg0;
        *(int *)(p + 28) = arg1;
        *(float *)(p + 32) = savedScale;
        *(float *)(p + 40) = start;
        *(float *)(p + 44) = savedEnd;
        *(u16 *)(p + 18) = 0;

        if (target) {
            u8 *state = mobyGetPVarStateObject_Metropolis(target);
            *(u16 *)(obj + 52) |= 256;
            if (state) {
                *(u16 *)(state + 30) |= 128;
                if (state[11])
                    *(u8 **)(p + 36) = 0;
                else
                    *(u8 **)(p + 36) = target;
            }
        }

        *(float *)(obj + 44) = *(float *)(*(u8 **)(obj + 36) + 36) * 0.5f;
    }
    return obj;
}
