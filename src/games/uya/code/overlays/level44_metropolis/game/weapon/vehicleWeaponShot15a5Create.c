// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern float randomFloatRange_Metropolis(float, float);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, u8 *);

u8 *vehicleWeaponShot15a5Create_Metropolis(int owner, UyaQuadword *position, UyaQuadword *direction, int mode, int flags,
       float yaw, float pitch, float speed, float scale)
{
    u8 *obj = vaMobyCreateFunc_Metropolis(5541, 128);
    u8 *p;

    if (!obj)
        return 0;

    obj[48] = 255;
    *(short *)(obj + 50) = 255;
    obj[49] = 1;
    obj[32] = 0;
    *(float *)(obj + 248) = yaw;
    *(float *)(obj + 244) = pitch;
    *(float *)(obj + 44) = *(float *)(*(u8 **)(obj + 36) + 36) * 0.25f;

    p = *(u8 **)(obj + 104);
    *(int *)(p + 48) = owner;
    *(int *)(p + 100) = flags;
    *(UyaQuadword *)(obj + 16) = *position;
    *(UyaQuadword *)(p + 32) = *position;
    *(UyaQuadword *)(p + 16) = *direction;

    *(float *)(p + 80) = randomFloatRange_Metropolis(-0.00644666655f, 0.00644666655f);
    *(float *)(p + 84) = randomFloatRange_Metropolis(-0.01604f, 0.01604f);
    *(float *)(p + 56) = speed;
    *(float *)(p + 92) = scale;
    *(float *)(p + 60) = 0.0f;
    *(float *)(p + 64) = 0.0f;
    *(float *)(p + 68) = 0.0f;
    *(float *)(p + 72) = randomFloatRange_Metropolis(-0.785398f, 0.785398f);
    *(float *)(p + 76) = randomFloatRange_Metropolis(-0.785398f, 0.785398f);
    *(int *)(p + 96) = mode;
    *(int *)(p + 52) = 250;
    mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    vaSoundMobyPlayFunc_Metropolis(0, 0, obj);
    return obj;
}
