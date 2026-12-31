// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB5D0

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;
extern float D_001DB5D0;
extern int D_002412AC;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern float randomFloatRange_Metropolis(float, float);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

u8 *mineShotCreateFromVehicleWeapon_Metropolis(int owner, u8 *player, UyaQuadword *pos, UyaQuadword *velocity, int alt, int flags)
{
    u8 *obj = vaMobyCreateFunc_Metropolis(0x1099, 128);

    if (obj) {
        u8 *p = *(u8 **)(obj + 104);
        obj[48] = 255;
        *(short *)(obj + 50) = 127;
        *(int *)(obj + 184) = owner;
        *(float *)(obj + 44) *= 0.5f;
        obj[49] = 1;
        obj[32] = 0;
        *(short *)(p + 54) = 0;

        if (alt) {
            *(float *)(obj + 44) = *(float *)(*(u8 **)(obj + 36) + 36) * D_001DB5D0;
            *(UyaQuadword *)p = *velocity;
            p[81] = 1;
            *(int *)(p + 116) = flags;
        }

        *(u16 *)(p + 124) = *(u16 *)(player + 9540);
        *(int *)(obj + 144) = *(int *)player;
        *(u16 *)(obj + 52) |= 0x10;
        *(int *)(obj + 120) = 0;
        *(UyaQuadword *)(obj + 16) = *pos;
        *(float *)(p + 56) = randomFloatRange_Metropolis(0.017453294f, 0.052359883f);
        {
            float spin = randomFloatRange_Metropolis(0.017453294f, 0.052359883f);
            int tick = D_002412AC;

            *(float *)(p + 60) = spin;
            *(float *)(p + 108) = *(float *)(p + 112) = *(float *)(p + 96) = *(float *)(p + 100) = 0.0f;
            *(int *)(p + 92) = tick;
            *(int *)(p + 104) = -1;
        }

        *(int *)(obj + 152) = 0;
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }
    return obj;
}
